#include "pipewire/pipewire_service.h"
#include "tests/test_isolation.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <pipewire/pipewire.h>
#include <spa/param/props.h>
#include <spa/param/route.h>
#include <spa/pod/builder.h>
#include <spa/pod/parser.h>
#include <string>
#include <string_view>
#include <vector>

// Supply the camera backend here instead of linking the archive's V4L2 implementation.
// Route changes must not attach watches to /dev or inspect real camera users.
V4l2CameraWatch::V4l2CameraWatch() = default;
bool V4l2CameraWatch::drain() { return false; }
std::vector<std::string> v4l2CameraApps(
    const std::filesystem::path&,
    const std::filesystem::path&,
    const std::filesystem::path&
) {
  return {};
}
bool v4l2CameraSameApp(std::string_view, std::string_view) { return false; }

namespace {

  constexpr std::uint32_t kDeviceId = 7;
  constexpr std::uint32_t kInputId = 42;
  constexpr std::uint32_t kOutputId = 43;
  constexpr std::uint32_t kOtherInputId = 44;

  struct NodeProxy {
    spa_interface interface;
    std::vector<bool> muteWrites;
    int routeEnumerations = 0;

    NodeProxy() {
      static const pw_node_methods methods = {
          .version = PW_VERSION_NODE_METHODS,
          .enum_params =
              [](void* object,
                 int,
                 std::uint32_t id,
                 std::uint32_t,
                 std::uint32_t,
                 const spa_pod*) {
                if (id == SPA_PARAM_Route) {
                  ++static_cast<NodeProxy*>(object)->routeEnumerations;
                }
                return 0;
              },
          .set_param =
              [](void* object, std::uint32_t id, std::uint32_t, const spa_pod* param) {
                if (id == SPA_PARAM_Props) {
                  bool muted = false;
                  if (spa_pod_parse_object(
                          param,
                          SPA_TYPE_OBJECT_Props,
                          nullptr,
                          SPA_PROP_mute,
                          SPA_POD_Bool(&muted)
                      )
                      >= 0) {
                    static_cast<NodeProxy*>(object)->muteWrites.push_back(muted);
                  }
                }
                return 0;
              },
      };
      interface = SPA_INTERFACE_INIT(PW_TYPE_INTERFACE_Node, PW_VERSION_NODE, &methods, this);
    }

    pw_node* handle() { return reinterpret_cast<pw_node*>(&interface); }
  };

  struct DeviceProxy {
    spa_interface interface;
    int routeEnumerations = 0;

    DeviceProxy() {
      static const pw_device_methods methods = {
          .version = PW_VERSION_DEVICE_METHODS,
          .enum_params = [](void* object,
                            int,
                            std::uint32_t id,
                            std::uint32_t,
                            std::uint32_t,
                            const spa_pod*) {
            if (id == SPA_PARAM_Route) {
              ++static_cast<DeviceProxy*>(object)->routeEnumerations;
            }
            return 0;
          },
      };
      interface = SPA_INTERFACE_INIT(PW_TYPE_INTERFACE_Device, PW_VERSION_DEVICE, &methods, this);
    }

    pw_device* handle() { return reinterpret_cast<pw_device*>(&interface); }
  };

  // Only the input and its card need writable proxies. Other nodes still
  // participate in route selection through their registry properties.
  struct Remote {
    // The wrapped C connection function has no caller data.
    static inline Remote* active = nullptr;
    NodeProxy input;
    DeviceProxy card;
    spa_interface registry;
    spa_interface core;

    Remote(const Remote&) = delete;
    Remote& operator=(const Remote&) = delete;
    ~Remote() { active = nullptr; }

    Remote() {
      TEST_CHECK(active == nullptr);
      active = this;
      static const pw_registry_methods registryMethods{
          .version = PW_VERSION_REGISTRY_METHODS,
          .bind =
              [](void* object, std::uint32_t id, const char*, std::uint32_t, std::size_t) -> void* {
            auto& remote = *static_cast<Remote*>(object);
            if (id == kInputId) {
              return remote.input.handle();
            }
            if (id == kDeviceId) {
              return remote.card.handle();
            }
            return nullptr;
          },
      };
      static const pw_core_methods coreMethods{
          .version = PW_VERSION_CORE_METHODS,
          .sync = [](void*, std::uint32_t, int) { return 1; },
          .get_registry =
              [](void* object, std::uint32_t, std::size_t) {
                return reinterpret_cast<pw_registry*>(&static_cast<Remote*>(object)->registry);
              },
      };
      registry = SPA_INTERFACE_INIT(
          PW_TYPE_INTERFACE_Registry,
          PW_VERSION_REGISTRY,
          &registryMethods,
          this
      );
      core = SPA_INTERFACE_INIT(PW_TYPE_INTERFACE_Core, PW_VERSION_CORE, &coreMethods, this);
    }
  };

  class Fixture {
  public:
    Remote remote;
    PipeWireService service;

    Fixture() {
      TEST_CHECK(service.coreHandle() == reinterpret_cast<pw_core*>(&remote.core));
      service.onRegistryGlobal(kDeviceId, PW_TYPE_INTERFACE_Device, PW_VERSION_DEVICE, nullptr);
      addNode(kInputId, "test-input", "Audio/Source", "1");
      addNode(kOutputId, "test-output", "Audio/Sink", "0");
      addNode(kOtherInputId, "test-other-input", "Audio/Source", "2");
      const spa_dict_item items[] = {
          {"default.audio.source", "test-input"},
          {"default.audio.sink", "test-output"}
      };
      const spa_dict defaults = SPA_DICT_INIT_ARRAY(items);
      service.parseDefaultNodes(&defaults);
    }

    void deviceInfo(std::optional<std::uint32_t> routeFlags) {
      spa_param_info route{.id = SPA_PARAM_Route, .flags = routeFlags.value_or(0)};
      pw_device_info info{};
      info.change_mask = PW_DEVICE_CHANGE_MASK_PARAMS;
      info.params = routeFlags ? &route : nullptr;
      info.n_params = routeFlags ? 1U : 0U;
      service.onDeviceInfo(kDeviceId, &info);
    }

    void nodeInfo(std::optional<std::uint32_t> routeFlags) {
      spa_param_info route{.id = SPA_PARAM_Route, .flags = routeFlags.value_or(0)};
      pw_node_info info{};
      info.change_mask = PW_NODE_CHANGE_MASK_PARAMS;
      info.params = routeFlags ? &route : nullptr;
      info.n_params = routeFlags ? 1U : 0U;
      service.onNodeInfo(kInputId, &info);
    }

    void route(bool device, std::uint32_t slot, const PipeWireService::DeviceRouteData& data) {
      std::array<std::uint8_t, 128> propsBuffer{};
      spa_pod_builder propsBuilder = SPA_POD_BUILDER_INIT(propsBuffer.data(), propsBuffer.size());
      const auto* props = static_cast<spa_pod*>(spa_pod_builder_add_object(
          &propsBuilder,
          SPA_TYPE_OBJECT_Props,
          SPA_PARAM_Props,
          SPA_PROP_mute,
          SPA_POD_Bool(data.muted)
      ));
      std::array<std::uint8_t, 512> buffer{};
      spa_pod_builder builder = SPA_POD_BUILDER_INIT(buffer.data(), buffer.size());
      const auto* pod = static_cast<spa_pod*>(spa_pod_builder_add_object(
          &builder,
          SPA_TYPE_OBJECT_ParamRoute,
          SPA_PARAM_Route,
          SPA_PARAM_ROUTE_index,
          SPA_POD_Int(data.index),
          SPA_PARAM_ROUTE_device,
          SPA_POD_Int(data.device),
          SPA_PARAM_ROUTE_direction,
          SPA_POD_Id(data.direction),
          SPA_PARAM_ROUTE_priority,
          SPA_POD_Int(data.priority),
          SPA_PARAM_ROUTE_available,
          SPA_POD_Id(data.available),
          SPA_PARAM_ROUTE_props,
          SPA_POD_Pod(props)
      ));
      if (device) {
        service.onDeviceParam(kDeviceId, SPA_PARAM_Route, slot, slot + 1, pod);
      } else {
        service.onNodeParam(kInputId, SPA_PARAM_Route, slot, slot + 1, pod);
      }
    }

    bool inputMuted() const {
      TEST_CHECK(service.defaultSource() != nullptr);
      return service.defaultSource()->muted;
    }

    bool otherInputMuted() const {
      const auto& sources = service.state().sources;
      const auto source = std::ranges::find(sources, kOtherInputId, &AudioNode::id);
      TEST_CHECK(source != sources.end());
      return source->muted;
    }

  private:
    void addNode(std::uint32_t id, const char* name, const char* mediaClass, const char* profile) {
      const auto cardId = std::to_string(kDeviceId);
      const spa_dict_item items[] = {
          {PW_KEY_NODE_NAME, name},
          {PW_KEY_MEDIA_CLASS, mediaClass},
          {PW_KEY_DEVICE_ID, cardId.c_str()},
          {"card.profile.device", profile}
      };
      const spa_dict props = SPA_DICT_INIT_ARRAY(items);
      service.onRegistryGlobal(id, PW_TYPE_INTERFACE_Node, PW_VERSION_NODE, &props);
    }
  };

  const PipeWireService::DeviceRouteData
      kOutputRoute{.index = 100, .device = 0, .direction = SPA_DIRECTION_OUTPUT, .muted = true};
  const PipeWireService::DeviceRouteData kOldInputRoute{
      .index = 101,
      .device = 1,
      .direction = SPA_DIRECTION_INPUT,
      .priority = 1000,
      .muted = true
  };
  const PipeWireService::DeviceRouteData kOtherInputRoute{
      .index = 102,
      .device = 2,
      .direction = SPA_DIRECTION_INPUT,
      .priority = 2000,
      .muted = true
  };
  const PipeWireService::DeviceRouteData kNewInputRoute{
      .index = 103,
      .device = 1,
      .direction = SPA_DIRECTION_INPUT,
      .priority = 10,
      .muted = false
  };

  void verifyDeviceRoutes() {
    Fixture fixture;
    fixture.deviceInfo(SPA_PARAM_INFO_READ);
    fixture.route(true, 4, kOutputRoute);
    fixture.route(true, 7, kOldInputRoute);
    fixture.route(true, 9, kOtherInputRoute);
    TEST_CHECK(fixture.inputMuted());

    fixture.deviceInfo(SPA_PARAM_INFO_READ);
    fixture.route(true, 4, kOutputRoute);
    fixture.route(true, 7, kNewInputRoute);
    fixture.route(true, 9, kOtherInputRoute);
    fixture.service.onMixerVolumeChanged(kInputId, 1.0F, false);
    TEST_CHECK(!fixture.inputMuted());
    TEST_CHECK(fixture.service.defaultSink() != nullptr && fixture.service.defaultSink()->muted);
    TEST_CHECK(fixture.otherInputMuted());
    TEST_CHECK(fixture.remote.card.routeEnumerations == 2);

    fixture.service.setMicMuted(!fixture.inputMuted());
    fixture.service.setMicMuted(!fixture.inputMuted());
    TEST_CHECK(fixture.remote.input.muteWrites == std::vector<bool>({true, false}));
    TEST_CHECK(!fixture.inputMuted());

    fixture.route(true, 7, kOldInputRoute);
    TEST_CHECK(fixture.inputMuted());
    fixture.deviceInfo(SPA_PARAM_INFO_READ);
    TEST_CHECK(!fixture.inputMuted());

    fixture.route(true, 7, kOldInputRoute);
    fixture.deviceInfo(0);
    TEST_CHECK(!fixture.inputMuted());

    fixture.route(true, 7, kOldInputRoute);
    fixture.deviceInfo(std::nullopt);
    TEST_CHECK(!fixture.inputMuted());
  }

  void verifyNodeRoutes() {
    Fixture fixture;
    fixture.nodeInfo(SPA_PARAM_INFO_READ);
    fixture.route(false, 7, kOldInputRoute);
    TEST_CHECK(fixture.inputMuted());

    fixture.nodeInfo(SPA_PARAM_INFO_READ);
    fixture.route(false, 7, kNewInputRoute);
    fixture.service.onMixerVolumeChanged(kInputId, 1.0F, false);
    TEST_CHECK(!fixture.inputMuted());
    TEST_CHECK(fixture.remote.input.routeEnumerations == 2);

    fixture.route(false, 7, kOldInputRoute);
    fixture.nodeInfo(SPA_PARAM_INFO_READ);
    TEST_CHECK(!fixture.inputMuted());

    fixture.route(false, 7, kOldInputRoute);
    fixture.nodeInfo(0);
    TEST_CHECK(!fixture.inputMuted());

    fixture.route(false, 7, kOldInputRoute);
    fixture.nodeInfo(std::nullopt);
    TEST_CHECK(!fixture.inputMuted());
  }

} // namespace

// These handles are SPA interfaces owned by Remote, never daemon connections.
extern "C" pw_core* __wrap_pw_context_connect(pw_context*, pw_properties*, std::size_t) {
  return Remote::active ? reinterpret_cast<pw_core*>(&Remote::active->core) : nullptr;
}
extern "C" int __wrap_pw_core_disconnect(pw_core*) { return 0; }
extern "C" void __wrap_pw_proxy_destroy(pw_proxy*) {}

int main() {
  return nythera::test::runTest([] {
    const nythera::test::ScopedTestEnv env({.prefix = "nythera-route-cache", .setXdgDirs = true});
    const nythera::test::ScopedEnvVar runtime("PIPEWIRE_RUNTIME_DIR", env.runtime().string());
    const nythera::test::ScopedEnvVar remote(
        "PIPEWIRE_REMOTE",
        (env.runtime() / "absent").string()
    );
    verifyDeviceRoutes();
    verifyNodeRoutes();
  });
}

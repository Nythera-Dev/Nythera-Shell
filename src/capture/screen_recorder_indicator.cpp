#include "capture/screen_recorder_indicator.h"

#include "capture/screen_recorder_options.h"
#include "core/log.h"
#include "render/scene/node.h"
#include "shell/wayland/layer_surface.h"
#include "ui/builders.h"
#include "ui/controls/box.h"
#include "ui/palette.h"
#include "wayland/wayland_connection.h"

#include <algorithm>
#include <cmath>
#include <tuple>

namespace capture {
  namespace {
    constexpr Logger kLog("screen-recorder");
  }

  struct ScreenRecorderIndicator::Instance {
    LogicalRect hole;
    std::unique_ptr<Node> scene;
    std::unique_ptr<LayerSurface> surface;
  };

  ScreenRecorderIndicator::ScreenRecorderIndicator() = default;
  ScreenRecorderIndicator::~ScreenRecorderIndicator() = default;

  void
  ScreenRecorderIndicator::initialize(WaylandConnection& wayland, RenderContext& renderContext) {
    m_wayland = &wayland;
    m_renderContext = &renderContext;
  }

  void ScreenRecorderIndicator::setRegion(std::optional<LogicalRect> region, double uiScale) {
    const auto bounds = [](const LogicalRect& rect) {
      return std::tie(rect.x, rect.y, rect.width, rect.height);
    };
    uiScale = std::max(uiScale, 0.01);
    if ((!region && !m_region)
        || (region && m_region && uiScale == m_uiScale && bounds(*region) == bounds(*m_region))) {
      return;
    }
    m_region = region;
    m_uiScale = uiScale;
    onOutputChange();
  }

  void ScreenRecorderIndicator::onOutputChange() {
    m_instances.clear();
    if (!m_region || m_wayland == nullptr || m_renderContext == nullptr) {
      return;
    }
    for (const auto& output : m_wayland->outputs()) {
      if (!output.done || output.output == nullptr || !output.hasUsableGeometry()) {
        continue;
      }
      const auto width = output.effectiveLogicalWidth();
      const auto height = output.effectiveLogicalHeight();
      const auto hole = recorder::indicatorHole(
          *m_region,
          {output.logicalX, output.logicalY, width, height},
          m_uiScale
      );
      if (!hole) {
        continue;
      }

      auto instance = std::make_unique<Instance>();
      instance->hole = *hole;
      instance->surface = std::make_unique<LayerSurface>(
          *m_wayland,
          LayerSurfaceConfig{
              .nameSpace = "nythera-screen-recorder",
              .layer = LayerShellLayer::Overlay,
              .anchor = LayerShellAnchor::Top
                  | LayerShellAnchor::Bottom
                  | LayerShellAnchor::Left
                  | LayerShellAnchor::Right,
              .exclusiveZone = -1,
              .keyboard = LayerShellKeyboard::None,
              .defaultWidth = static_cast<std::uint32_t>(width),
              .defaultHeight = static_cast<std::uint32_t>(height),
          }
      );
      auto* inst = instance.get();
      instance->surface->setConfigureCallback([inst](std::uint32_t, std::uint32_t) {
        inst->surface->requestLayout();
      });
      instance->surface->setPrepareFrameCallback([this, inst](bool, bool needsLayout) {
        if (needsLayout || !inst->scene) {
          draw(*inst);
        }
      });
      instance->surface->setRenderContext(m_renderContext);
      if (!instance->surface->initialize(output.output)) {
        kLog.warn("failed to create region indicator on {}", output.connectorName);
        continue;
      }
      instance->surface->setClickThrough(true);
      instance->surface->setInputRegion({});
      m_instances.push_back(std::move(instance));
    }
  }

  void ScreenRecorderIndicator::draw(Instance& instance) {
    const auto width = static_cast<float>(instance.surface->width());
    const auto height = static_cast<float>(instance.surface->height());
    const auto left =
        static_cast<float>(std::floor(static_cast<double>(instance.hole.x) * m_uiScale));
    const auto top =
        static_cast<float>(std::floor(static_cast<double>(instance.hole.y) * m_uiScale));
    const float right = std::min(
        width,
        static_cast<float>(
            std::ceil(static_cast<double>(instance.hole.x + instance.hole.width) * m_uiScale)
        )
    );
    const float bottom = std::min(
        height,
        static_cast<float>(
            std::ceil(static_cast<double>(instance.hole.y + instance.hole.height) * m_uiScale)
        )
    );
    const auto border = static_cast<float>(std::round(2.0 * m_uiScale));
    const float outerLeft = std::max(0.0F, left - border);
    const float outerTop = std::max(0.0F, top - border);
    const float outerRight = std::min(width, right + border);
    const float outerBottom = std::min(height, bottom + border);

    auto scene = ui::node({});
    scene->setSize(width, height);
    const auto box = [&](float x0, float y0, float x1, float y1, const ColorSpec& color) {
      if (x1 <= x0 || y1 <= y0) {
        return;
      }
      auto rect = ui::box({});
      rect->setFill(color);
      rect->setPosition(x0, y0);
      rect->setSize(x1 - x0, y1 - y0);
      scene->addChild(std::move(rect));
    };
    const auto dim = fixedColorSpec(rgba(0.0F, 0.0F, 0.0F, 0.4F));
    const auto ring = colorSpecFromRole(ColorRole::Primary);
    box(0.0F, 0.0F, width, outerTop, dim);
    box(0.0F, outerBottom, width, height, dim);
    box(0.0F, outerTop, outerLeft, outerBottom, dim);
    box(outerRight, outerTop, width, outerBottom, dim);
    box(outerLeft, outerTop, outerRight, top, ring);
    box(outerLeft, bottom, outerRight, outerBottom, ring);
    box(outerLeft, top, left, bottom, ring);
    box(right, top, outerRight, bottom, ring);
    instance.surface->setSceneRoot(scene.get());
    instance.scene = std::move(scene);
  }
} // namespace capture

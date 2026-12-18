#include "capture/screen_recorder_panel.h"

#include "capture/screen_recorder_service.h"
#include "config/config_service.h"
#include "config/schema/ranges.h"
#include "core/deferred_call.h"
#include "i18n/i18n.h"
#include "shell/panel/panel_manager.h"
#include "ui/builders.h"
#include "ui/controls/button.h"
#include "ui/controls/flex.h"
#include "ui/controls/label.h"
#include "ui/controls/select.h"
#include "ui/controls/standard_toggle.h"
#include "ui/controls/stepper.h"
#include "ui/style.h"

#include <algorithm>
#include <utility>

namespace {
  template <typename T, std::size_t N>
  std::vector<std::string> optionLabels(const EnumOption<T> (&options)[N]) {
    std::vector<std::string> labels;
    labels.reserve(N);
    for (const auto& option : options) {
      labels.push_back(i18n::tr(option.labelKey));
    }
    return labels;
  }

  template <typename T, std::size_t N>
  std::size_t selectedIndex(const EnumOption<T> (&options)[N], T value) {
    const auto* match = std::ranges::find(options, value, &EnumOption<T>::value);
    return static_cast<std::size_t>(match - options);
  }
} // namespace

PanelPlacement ScreenRecorderPanel::panelPlacement() const noexcept {
  return m_config.config().shell.panel.screenRecorderPlacement;
}

void ScreenRecorderPanel::create() {
  const float scale = contentScale();
  auto layout =
      ui::column({.out = &m_layout, .align = FlexAlign::Stretch, .gap = scaled(Style::spaceSm)});
  const auto set = [&config = m_config](std::string name, ConfigOverrideValue value) {
    (void)
        config.setOverride({"shell", "screenshot", "recorder", std::move(name)}, std::move(value));
  };
  const auto addRow = [&](std::string text, std::unique_ptr<Node> control) {
    auto row = ui::row({.align = FlexAlign::Center, .gap = scaled(Style::spaceSm)});
    row->addChild(
        ui::label({
            .text = std::move(text),
            .fontSize = scaled(Style::fontSizeBody),
            .color = colorSpecFromRole(ColorRole::OnSurface),
            .flexGrow = 1.0F,
        })
    );
    row->addChild(std::move(control));
    layout->addChild(std::move(row));
  };
  addRow(
      i18n::tr("screen-recorder.video_source.label"),
      ui::select({
          .out = &m_mode,
          .options = optionLabels(kRecorderVideoSourceOptions),
          .fontSize = scaled(Style::fontSizeBody),
          .controlHeight = scaled(Style::controlHeightSm),
          .surfaceOpacity = panelCardOpacity(),
          .width = scaled(136.0F),
          .onSelectionChanged = [set](std::size_t index, std::string_view) {
            if (index < std::size(kRecorderVideoSourceOptions)) {
              set("video_source", std::string(kRecorderVideoSourceOptions[index].key));
            }
          },
      })
  );
  const auto& fpsRange = nythera::config::schema::kRecorderFrameRateRange;
  addRow(
      i18n::tr("screen-recorder.frame_rate.label"),
      ui::stepper({
          .out = &m_fps,
          .minValue = static_cast<int>(*fpsRange.min),
          .maxValue = static_cast<int>(*fpsRange.max),
          .scale = scale,
          .surfaceOpacity = panelCardOpacity(),
          .width = scaled(136.0F),
          .onValueCommitted = [set](int fps) { set("frame_rate", static_cast<std::int64_t>(fps)); },
      })
  );
  addRow(
      i18n::tr("screen-recorder.audio_source.label"),
      ui::select({
          .out = &m_audio,
          .options = optionLabels(kRecorderAudioSourceOptions),
          .fontSize = scaled(Style::fontSizeBody),
          .controlHeight = scaled(Style::controlHeightSm),
          .surfaceOpacity = panelCardOpacity(),
          .width = scaled(136.0F),
          .onSelectionChanged = [set](std::size_t index, std::string_view) {
            if (index < std::size(kRecorderAudioSourceOptions)) {
              set("audio_source", std::string(kRecorderAudioSourceOptions[index].key));
            }
          },
      })
  );
  const auto makeToggle = [&](StandardToggle*& out, std::string name) {
    auto toggle = std::make_unique<StandardToggle>(
        StandardToggleVariant::Horizontal, StandardToggleSize::Compact
    );
    out = toggle.get();
    toggle->setOnChange([set, name = std::move(name)](bool value) { set(name, value); });
    return toggle;
  };
  addRow(i18n::tr("screen-recorder.replay_enabled.label"), makeToggle(m_replay, "replay_enabled"));
  addRow(i18n::tr("screen-recorder.show_cursor.label"), makeToggle(m_cursor, "show_cursor"));
  auto actions = ui::row({.align = FlexAlign::Center, .gap = scaled(Style::spaceSm)});
  actions->addChild(
      ui::button({
          .out = &m_replayToggle,
          .minHeight = scaled(Style::controlHeightSm),
          .flexGrow = 1.0F,
          .onClick = [this] { m_recorder.execute(ScreenRecorderService::Command::ReplayToggle); },
      })
  );
  actions->addChild(
      ui::button({
          .out = &m_replaySave,
          .text = i18n::tr("screen-recorder.quick.save-replay"),
          .minHeight = scaled(Style::controlHeightSm),
          .onClick = [this] { m_recorder.execute(ScreenRecorderService::Command::ReplaySave); },
      })
  );
  actions->addChild(
      ui::button({
          .glyph = "settings",
          .tooltip = i18n::tr("screen-recorder.quick.open-settings"),
          .minHeight = scaled(Style::controlHeightSm),
          .onClick =
              [] {
                DeferredCall::callLater([] {
                  PanelManager::instance().openSettingsWindow("screenshot/screen-recorder");
                });
              },
          .configure = &Button::useForegroundHover,
      })
  );
  layout->addChild(std::move(actions));
  setRoot(std::move(layout));
}

float ScreenRecorderPanel::measureContentHeight(Renderer& renderer, float contentWidth) {
  m_layout->setSize(contentWidth, 0.0F);
  LayoutConstraints constraints;
  constraints.setExactWidth(contentWidth);
  return m_layout->measure(renderer, constraints).height;
}

void ScreenRecorderPanel::doLayout(Renderer& renderer, float width, float height) {
  doUpdate(renderer);
  m_layout->setSize(width, height);
  m_layout->layout(renderer);
}

void ScreenRecorderPanel::doUpdate(Renderer& /*renderer*/) {
  const auto& settings = m_recorder.settings();
  m_mode->setSelectedIndexSilently(
      selectedIndex(kRecorderVideoSourceOptions, settings.videoSource)
  );
  m_audio->setSelectedIndexSilently(
      selectedIndex(kRecorderAudioSourceOptions, settings.audioSource)
  );
  m_fps->setValue(settings.frameRate);
  m_replay->setCheckedImmediate(settings.replayEnabled);
  m_cursor->setCheckedImmediate(settings.showCursor);
  using capture::recorder::State;
  const State state = m_recorder.state();
  m_replayToggle->setText(
      i18n::tr(
          capture::recorder::isReplay(state) ? "screen-recorder.quick.stop-replay"
                                             : "screen-recorder.quick.start-replay"
      )
  );
  m_replayToggle->setEnabled(
      capture::recorder::replayToggleEnabled(state, m_recorder.available(), settings.replayEnabled)
  );
  m_replaySave->setEnabled(state == State::Replaying);
}

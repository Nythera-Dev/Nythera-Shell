#include "shell/bar/widgets/screen_recorder_widget.h"

#include "capture/screen_recorder_service.h"
#include "cursor-shape-v1-client-protocol.h"
#include "render/scene/input_area.h"
#include "ui/builders.h"
#include "ui/controls/box.h"
#include "ui/controls/flex.h"
#include "ui/controls/glyph.h"
#include "ui/controls/label.h"
#include "ui/style.h"

#include <chrono>
#include <cmath>
#include <linux/input-event-codes.h>
#include <numbers>

namespace {
  std::string_view glyphOr(const std::string& glyph, std::string_view fallback) {
    return glyph.empty() ? fallback : std::string_view(glyph);
  }
} // namespace

void ScreenRecorderWidget::create() {
  auto area = ui::inputArea({});
  area->setAcceptedButtons(InputArea::buttonMask({BTN_LEFT, BTN_RIGHT}));
  area->setCursorShape(WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_POINTER);
  area->setOnClick([this](const InputArea::PointerData& data) {
    if (data.button == BTN_RIGHT) {
      requestPanelToggle("screen-recorder");
    } else if (data.button == BTN_LEFT && m_recorder.available()) {
      m_recorder.execute(ScreenRecorderService::Command::Toggle);
    }
  });
  area->addChild(ui::glyph({.out = &m_glyph, .glyph = "video"}));
  auto status = ui::row(
      {.out = &m_status, .align = FlexAlign::Center, .gap = Style::spaceXs * contentScale()}
  );
  const float size = 6.0F * contentScale();
  status->addChild(
      ui::box({
          .out = &m_dot,
          .fill = colorSpecFromRole(ColorRole::Error),
          .radius = size / 2.0F,
          .width = size,
          .height = size,
      })
  );
  status->addChild(
      ui::label({
          .out = &m_elapsed,
          .fontSize = Style::fontSizeCaption * fontScale(),
          .color = widgetForegroundOr(colorSpecFromRole(ColorRole::OnSurface)),
          .maxLines = 0,
      })
  );
  area->addChild(std::move(status));
  setRoot(std::move(area));
}

bool ScreenRecorderWidget::wantsSecondTicks() const {
  return m_recorder.state() == ScreenRecorderService::State::Recording;
}

bool ScreenRecorderWidget::needsFrameTick() const { return wantsSecondTicks(); }

void ScreenRecorderWidget::onFrameTick(float /*deltaMs*/) {
  if (m_dot == nullptr || !m_status->visible()) {
    return;
  }
  constexpr float periodMs = 2200.0F;
  const auto elapsed =
      std::chrono::duration_cast<std::chrono::milliseconds>(m_recorder.recordingElapsed());
  const float phase = static_cast<float>(elapsed.count() % 2200) / periodMs;
  m_dot->setOpacity(0.65F + 0.35F * std::cos(2.0F * std::numbers::pi_v<float> * phase));
  requestRedraw();
}

void ScreenRecorderWidget::doLayout(Renderer& renderer, float width, float height) {
  using State = ScreenRecorderService::State;
  const auto& config = m_recorder.settings();
  const auto state = m_recorder.state();
  std::string_view glyph = glyphOr(config.glyphIdle, "video");
  auto color = widgetIconColorOr(colorSpecFromRole(ColorRole::OnSurface));
  bool visible = true;
  if (!m_recorder.available()) {
    glyph = glyphOr(config.glyphUnavailable, "video-off");
    color = colorSpecFromRole(ColorRole::OnSurfaceVariant);
    visible = !config.hideInactive;
  } else {
    switch (state) {
    case State::Idle:
      visible = !config.hideInactive;
      break;
    case State::Pending:
    case State::ReplayPending:
      glyph = glyphOr(config.glyphPending, "video");
      color = colorSpecFromRole(ColorRole::Primary);
      break;
    case State::Recording:
      glyph = glyphOr(config.glyphRecording, "video");
      color = colorSpecFromRole(ColorRole::Error);
      break;
    case State::Replaying:
      glyph = glyphOr(config.glyphReplaying, "repeat");
      color = colorSpecFromRole(ColorRole::Secondary);
      break;
    }
  }
  m_glyph->setGlyph(glyph);
  m_glyph->setColor(color);
  m_glyph->setGlyphSize(Style::baseGlyphSize * contentScale());
  m_glyph->measure(renderer);
  root()->setVisible(visible);
  const bool recording = state == State::Recording;
  const bool vertical = height > width;
  m_status->setVisible(recording);
  m_status->setParticipatesInLayout(recording);
  if (recording) {
    m_status->setDirection(vertical ? FlexDirection::Vertical : FlexDirection::Horizontal);
    m_elapsed->setText(
        capture::recorder::elapsedLabel(
            std::chrono::duration_cast<std::chrono::seconds>(m_recorder.recordingElapsed()),
            vertical
        )
    );
    m_status->layout(renderer);
    requestFrameTick();
  }
  layoutGlyphValue({
      .glyph = m_glyph,
      .value = m_status,
      .vertical = vertical,
      .horizontalGap = Style::spaceSm * contentScale(),
      .verticalGap = Style::spaceXs * contentScale(),
  });
}

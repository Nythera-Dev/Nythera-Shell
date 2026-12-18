#pragma once

#include "shell/panel/panel.h"

class Button;
class ConfigService;
class Flex;
class ScreenRecorderService;
class Select;
class StandardToggle;
class Stepper;

class ScreenRecorderPanel final : public Panel {
public:
  ScreenRecorderPanel(ScreenRecorderService& recorder, ConfigService& config)
      : m_recorder(recorder), m_config(config) {}

  void create() override;
  float preferredWidth() const override { return 336.0F; }
  float preferredHeight() const override { return 324.0F; }
  bool fitsContentHeight() const noexcept override { return true; }
  float measureContentHeight(Renderer& renderer, float contentWidth) override;
  PanelPlacement panelPlacement() const noexcept override;
  bool panelOpenNearClick() const override { return true; }

private:
  void doLayout(Renderer& renderer, float width, float height) override;
  void doUpdate(Renderer& renderer) override;

  ScreenRecorderService& m_recorder;
  ConfigService& m_config;
  Flex* m_layout = nullptr;
  Select* m_mode = nullptr;
  Stepper* m_fps = nullptr;
  Select* m_audio = nullptr;
  StandardToggle* m_replay = nullptr;
  StandardToggle* m_cursor = nullptr;
  Button* m_replayToggle = nullptr;
  Button* m_replaySave = nullptr;
};

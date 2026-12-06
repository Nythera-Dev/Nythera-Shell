#pragma once

#include "shell/bar/widget.h"

class Box;
class Flex;
class Glyph;
class Label;
class ScreenRecorderService;

class ScreenRecorderWidget final : public Widget {
public:
  explicit ScreenRecorderWidget(ScreenRecorderService& recorder) : m_recorder(recorder) {}
  void create() override;
  void onFrameTick(float deltaMs) override;
  [[nodiscard]] bool needsFrameTick() const override;
  [[nodiscard]] bool wantsSecondTicks() const override;

private:
  void doLayout(Renderer& renderer, float width, float height) override;

  ScreenRecorderService& m_recorder;
  Glyph* m_glyph = nullptr;
  Flex* m_status = nullptr;
  Box* m_dot = nullptr;
  Label* m_elapsed = nullptr;
};

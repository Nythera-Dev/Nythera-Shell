#pragma once

#include "capture/screencopy_capture.h"

#include <memory>
#include <optional>
#include <vector>

class LayerSurface;
class Node;
class RenderContext;
class WaylandConnection;

namespace capture {
  class ScreenRecorderIndicator {
  public:
    ScreenRecorderIndicator();
    ~ScreenRecorderIndicator();

    void initialize(WaylandConnection& wayland, RenderContext& renderContext);
    void setRegion(std::optional<LogicalRect> region, double uiScale);
    void onOutputChange();

  private:
    struct Instance;
    void draw(Instance& instance);

    WaylandConnection* m_wayland = nullptr;
    RenderContext* m_renderContext = nullptr;
    std::optional<LogicalRect> m_region;
    double m_uiScale = 1.0;
    std::vector<std::unique_ptr<Instance>> m_instances;
  };
} // namespace capture

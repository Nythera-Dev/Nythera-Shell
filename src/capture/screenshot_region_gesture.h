#pragma once

#include <cstdint>
#include <optional>

namespace capture {

  // Hitbox size around a region's edges, in pixels.
  inline constexpr double kRegionHandleMargin = 15.0;

  enum class DragMode {
    None,
    NewSelection,
    TopEdge,
    BottomEdge,
    LeftEdge,
    RightEdge,
    TopLeftCorner,
    TopRightCorner,
    BottomLeftCorner,
    BottomRightCorner,
    Move
  };

  struct RegionPress {
    bool confirming = false;   // a region is awaiting confirmation
    bool modifierMode = false; // region_modifier is not "none"
    bool modifierHeld = false;
    bool rightButton = false;
    double x = 0.0;
    double y = 0.0;
    // Normalized bounds of the region awaiting confirmation.
    double x0 = 0.0;
    double y0 = 0.0;
    double x1 = 0.0;
    double y1 = 0.0;
    // Hitbox size around the region's edges.
    double margin = kRegionHandleMargin;
  };

  // Edge, corner, or interior of the region under the pointer; None outside it.
  DragMode
  hitTestSelection(double x, double y, double x0, double y0, double x1, double y1, double margin);

  // Gesture a button press starts; None ignores the press.
  DragMode regionPressGesture(const RegionPress& press);

  // Drag and deferred-completion state for region selection. Resetting increments `generation`
  // so stale queued completions cannot fire against a later drag after surface recreation.
  struct RegionSelectionDragState {
    bool dragging = false;
    bool selectionPending = false;
    std::uint32_t dragButton = 0;
    DragMode dragMode = DragMode::None;
    std::uint64_t generation = 0;

    [[nodiscard]] bool canStartPress() const noexcept { return !dragging && !selectionPending; }

    bool beginDrag(std::uint32_t button, DragMode mode) noexcept {
      if (!canStartPress()) {
        return false;
      }
      dragging = true;
      selectionPending = true;
      dragButton = button;
      dragMode = mode;
      return true;
    }

    [[nodiscard]] std::optional<std::uint64_t> releaseDrag(std::uint32_t button) noexcept {
      if (!dragging || button != dragButton) {
        return std::nullopt;
      }
      dragging = false;
      dragButton = 0;
      return generation;
    }

    [[nodiscard]] bool canCompleteDeferred(std::uint64_t token) const noexcept {
      return selectionPending && token == generation;
    }

    void reset() noexcept {
      dragging = false;
      selectionPending = false;
      dragButton = 0;
      dragMode = DragMode::None;
      ++generation;
    }
  };

  // Whether a key press confirms a region with the default outputs. Space stops confirming
  // while it is the move/resize modifier.
  bool isRegionConfirmKey(std::uint32_t sym, bool spaceModifier);

} // namespace capture

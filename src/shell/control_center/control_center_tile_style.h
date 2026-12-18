#pragma once

#include "ui/controls/button.h"
#include "ui/palette.h"
#include "ui/style.h"

namespace control_center {

  namespace detail {

    inline Button::ButtonStateColors tileState(ColorSpec bg, ColorSpec border, ColorSpec label) {
      return Button::ButtonStateColors{
          .bg = bg,
          .border = border,
          .label = label,
      };
    }

    inline Button::ButtonStateColors tileSelectedState() {
      return tileState(
          colorSpecFromRole(ColorRole::Primary),
          colorSpecFromRole(ColorRole::Primary),
          colorSpecFromRole(ColorRole::OnPrimary)
      );
    }

  } // namespace detail

  // Control Centre quick-setting tiles keep their dedicated surface/primary tile palettes
  // regardless of the global Style::embeddedControls() setting.
  inline Button::ButtonPalette inactiveQuickTilePalette() {
    constexpr float kDisabledAlpha = 0.55F;
    return Button::ButtonPalette{
        .borderWidth = Style::borderWidth,
        .normal = detail::tileState(
            colorSpecFromRole(ColorRole::SurfaceContainer),
            colorSpecFromRole(ColorRole::OutlineVariant),
            colorSpecFromRole(ColorRole::OnSurface)
        ),
        .hover = detail::tileState(
            colorSpecFromRole(ColorRole::Hover),
            clearColorSpec(),
            colorSpecFromRole(ColorRole::OnHover)
        ),
        .pressed = detail::tileState(
            colorSpecFromRole(ColorRole::Primary),
            colorSpecFromRole(ColorRole::Primary),
            colorSpecFromRole(ColorRole::OnPrimary)
        ),
        .disabled = detail::tileState(
            colorSpecFromRole(ColorRole::SurfaceContainer, kDisabledAlpha),
            colorSpecFromRole(ColorRole::OutlineVariant, Style::disabledOutlineAlpha),
            colorSpecFromRole(ColorRole::OnSurface, kDisabledAlpha)
        ),
        .selected = detail::tileSelectedState(),
    };
  }

  inline Button::ButtonPalette activeQuickTilePalette() {
    constexpr float kDisabledAlpha = 0.55F;
    return Button::ButtonPalette{
        .borderWidth = 0.0F,
        .normal = detail::tileState(
            colorSpecFromRole(ColorRole::Primary),
            clearColorSpec(),
            colorSpecFromRole(ColorRole::OnPrimary)
        ),
        .hover = detail::tileState(
            colorSpecFromRole(ColorRole::Hover),
            clearColorSpec(),
            colorSpecFromRole(ColorRole::OnHover)
        ),
        .pressed = detail::tileState(
            colorSpecFromRole(ColorRole::Primary),
            clearColorSpec(),
            colorSpecFromRole(ColorRole::OnPrimary)
        ),
        .disabled = detail::tileState(
            colorSpecFromRole(ColorRole::Primary, kDisabledAlpha),
            clearColorSpec(),
            colorSpecFromRole(ColorRole::OnPrimary)
        ),
        .selected = detail::tileSelectedState(),
    };
  }

  inline Button::ButtonPalette quickTilePalette(bool active) {
    return active ? activeQuickTilePalette() : inactiveQuickTilePalette();
  }

} // namespace control_center

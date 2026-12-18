#pragma once

#include "config/config_types.h"
#include "render/core/color.h"
#include "ui/controls/button.h"
#include "ui/style.h"

#include <optional>

namespace lockscreen {

  inline Button::ButtonStateColors lockscreenSelectedButtonState() {
    return {
        .bg = colorSpecFromRole(ColorRole::Primary),
        .border = colorSpecFromRole(ColorRole::Primary),
        .label = colorSpecFromRole(ColorRole::OnPrimary),
    };
  }

  // Pre-embedded Ghost palette with Primary foreground hover so Lock Screen
  // icon controls remain unaffected when Style::setEmbeddedControls(true).
  inline Button::ButtonPalette lockscreenGhostButtonPalette() {
    return {
        .borderWidth = 0.0F,
        .normal =
            {
                .bg = clearColorSpec(),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnSurface),
            },
        .hover =
            {
                .bg = clearColorSpec(),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::Primary),
            },
        .pressed =
            {
                .bg = colorSpecFromRole(ColorRole::SurfaceContainer),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnSurface),
            },
        .disabled =
            {
                .bg = clearColorSpec(),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnSurface, Style::disabledForegroundAlpha),
            },
        .selected = lockscreenSelectedButtonState(),
    };
  }

  // Pre-embedded Primary palette so Lock Screen primary actions keep their
  // existing fill, hover, and disabled states under embeddedControls.
  inline Button::ButtonPalette lockscreenPrimaryButtonPalette() {
    return {
        .borderWidth = 0.0F,
        .normal =
            {
                .bg = colorSpecFromRole(ColorRole::Primary),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnPrimary),
            },
        .hover =
            {
                .bg = colorSpecFromRole(ColorRole::Hover),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnHover),
            },
        .pressed =
            {
                .bg = colorSpecFromRole(ColorRole::Primary),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnPrimary),
            },
        .disabled =
            {
                .bg = colorSpecFromRole(ColorRole::Primary, Style::disabledForegroundAlpha),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnPrimary),
            },
        .selected = lockscreenSelectedButtonState(),
    };
  }

  // Pre-embedded Outline palette so Lock Screen session chips keep their
  // Surface fill and OutlineVariant border on the SurfaceContainer login panel.
  inline Button::ButtonPalette lockscreenOutlineButtonPalette() {
    return {
        .borderWidth = Style::borderWidth,
        .normal =
            {
                .bg = colorSpecFromRole(ColorRole::Surface),
                .border = colorSpecFromRole(ColorRole::OutlineVariant),
                .label = colorSpecFromRole(ColorRole::OnSurface),
            },
        .hover =
            {
                .bg = colorSpecFromRole(ColorRole::Hover),
                .border = clearColorSpec(),
                .label = colorSpecFromRole(ColorRole::OnHover),
            },
        .pressed =
            {
                .bg = colorSpecFromRole(ColorRole::Primary),
                .border = colorSpecFromRole(ColorRole::Primary),
                .label = colorSpecFromRole(ColorRole::OnPrimary),
            },
        .disabled =
            {
                .bg = colorSpecFromRole(ColorRole::Surface, Style::disabledForegroundAlpha),
                .border =
                    colorSpecFromRole(ColorRole::OutlineVariant, Style::disabledOutlineAlpha),
                .label = colorSpecFromRole(ColorRole::OnSurface, Style::disabledForegroundAlpha),
            },
        .selected = lockscreenSelectedButtonState(),
    };
  }

  inline std::optional<Button::ButtonPalette> lockscreenSessionButtonPalette(
      SessionActionButtonVariant variant
  ) {
    switch (variant) {
    case SessionActionButtonVariant::Default:
    case SessionActionButtonVariant::Ghost:
    case SessionActionButtonVariant::Outline:
      return lockscreenOutlineButtonPalette();
    case SessionActionButtonVariant::Primary:
      return lockscreenPrimaryButtonPalette();
    case SessionActionButtonVariant::Secondary:
    case SessionActionButtonVariant::Destructive:
      return std::nullopt;
    }
    return lockscreenOutlineButtonPalette();
  }

} // namespace lockscreen

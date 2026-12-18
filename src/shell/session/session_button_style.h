#pragma once

#include "config/config_types.h"
#include "render/core/color.h"
#include "ui/controls/button.h"
#include "ui/style.h"

namespace session_panel {

  inline Button::ButtonStateColors selectedButtonState() {
    return {
        .bg = colorSpecFromRole(ColorRole::Primary),
        .border = colorSpecFromRole(ColorRole::Primary),
        .label = colorSpecFromRole(ColorRole::OnPrimary),
    };
  }

  // Pre-embedded Default palette so Session Panel action tiles keep their
  // card fill, border, and pressed state when Style::setEmbeddedControls(true).
  inline Button::ButtonPalette defaultButtonPalette() {
    return {
        .borderWidth = Style::borderWidth,
        .normal =
            {
                .bg = colorSpecFromRole(ColorRole::SurfaceContainer),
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
                .bg =
                    colorSpecFromRole(ColorRole::SurfaceContainer, Style::disabledForegroundAlpha),
                .border =
                    colorSpecFromRole(ColorRole::OutlineVariant, Style::disabledOutlineAlpha),
                .label = colorSpecFromRole(ColorRole::OnSurface, Style::disabledForegroundAlpha),
            },
        .selected = selectedButtonState(),
    };
  }

  // Pre-embedded Primary palette for Session Panel primary action tiles.
  inline Button::ButtonPalette primaryButtonPalette() {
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
        .selected = selectedButtonState(),
    };
  }

  // Pre-embedded Outline palette for Session Panel outline action tiles.
  inline Button::ButtonPalette outlineButtonPalette() {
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
        .selected = selectedButtonState(),
    };
  }

  inline Button::ButtonPalette buttonPaletteFor(SessionActionButtonVariant variant) {
    switch (variant) {
    case SessionActionButtonVariant::Default:
      return defaultButtonPalette();
    case SessionActionButtonVariant::Primary:
      return primaryButtonPalette();
    case SessionActionButtonVariant::Secondary:
      return Button::defaultPalette(ButtonVariant::Secondary);
    case SessionActionButtonVariant::Destructive:
      return Button::defaultPalette(ButtonVariant::Destructive);
    case SessionActionButtonVariant::Outline:
      return outlineButtonPalette();
    case SessionActionButtonVariant::Ghost:
      return Button::defaultPalette(ButtonVariant::Ghost);
    }
    return defaultButtonPalette();
  }

} // namespace session_panel

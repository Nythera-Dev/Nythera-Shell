#pragma once

#include "ui/builders.h"
#include "ui/controls/button.h"
#include "ui/controls/flex.h"

#include <array>
#include <cctype>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace nythera::shell {

  inline constexpr float kNotificationActionGap = Style::spaceMd;

  struct NotificationActionPresentation {
    std::string glyph;
    bool destructive = false;
  };

  namespace detail {

    inline std::string normalizeActionToken(std::string_view text) {
      std::string out;
      out.reserve(text.size());
      bool lastDash = true;
      for (const unsigned char ch : text) {
        if (std::isspace(ch) != 0 || ch == '_' || ch == '-') {
          if (!lastDash) {
            out.push_back('-');
            lastDash = true;
          }
        } else {
          out.push_back(static_cast<char>(std::tolower(ch)));
          lastDash = false;
        }
      }
      if (!out.empty() && out.back() == '-') {
        out.pop_back();
      }
      return out;
    }

    inline bool isDestructiveActionToken(std::string_view token) {
      static constexpr std::array<std::string_view, 18> kDestructiveTokens{
          "cancel",
          "abort",
          "stop",
          "delete",
          "trash",
          "move-to-trash",
          "remove",
          "discard",
          "erase",
          "deny",
          "decline",
          "reject",
          "block",
          "revoke",
          "refuse",
          "disconnect",
          "unmount",
          "eject",
      };
      for (const auto candidate : kDestructiveTokens) {
        if (token == candidate) {
          return true;
        }
      }
      return false;
    }

    inline std::string glyphForActionToken(std::string_view token) {
      if (token.empty()) {
        return {};
      }
      struct Entry {
        std::string_view key;
        std::string_view glyph;
      };
      static constexpr std::array<Entry, 62> kTable{{
          {"reveal", "folder"},
          {"show-in-folder", "folder"},
          {"open-folder", "folder"},
          {"open-destination", "folder"},
          {"folder", "folder"},
          {"browse", "folder"},
          {"locate", "folder"},
          {"show-in-files", "folder"},
          {"reveal-in-folder", "folder"},
          {"open-containing-folder", "folder"},
          {"open", "external-link"},
          {"default", "external-link"},
          {"view", "external-link"},
          {"show", "external-link"},
          {"launch", "external-link"},
          {"inspect", "external-link"},
          {"open-file", "external-link"},
          {"open-url", "external-link"},
          {"inline-reply", "arrow-back-up"},
          {"reply", "arrow-back-up"},
          {"respond", "arrow-back-up"},
          {"undo", "arrow-back-up"},
          {"send", "send"},
          {"copy", "copy"},
          {"copy-link", "copy"},
          {"copy-text", "copy"},
          {"copy-code", "copy"},
          {"copy-to-clipboard", "copy"},
          {"clipboard", "copy"},
          {"cancel", "x"},
          {"abort", "x"},
          {"stop", "x"},
          {"dismiss", "x"},
          {"close", "x"},
          {"ignore", "x"},
          {"delete", "trash"},
          {"trash", "trash"},
          {"move-to-trash", "trash"},
          {"remove", "trash"},
          {"discard", "trash"},
          {"erase", "trash"},
          {"clear", "trash"},
          {"deny", "ban"},
          {"decline", "ban"},
          {"reject", "ban"},
          {"block", "ban"},
          {"revoke", "ban"},
          {"refuse", "ban"},
          {"disconnect", "plug-connected-x"},
          {"unmount", "plug-connected-x"},
          {"eject", "plug-connected-x"},
          {"pause", "player-pause"},
          {"suspend", "player-pause"},
          {"resume", "player-play"},
          {"play", "player-play"},
          {"continue", "player-play"},
          {"retry", "refresh"},
          {"try-again", "refresh"},
          {"reload", "refresh"},
          {"refresh", "refresh"},
          {"accept", "check"},
          {"allow", "check"},
      }};
      for (const auto& entry : kTable) {
        if (token == entry.key) {
          return std::string(entry.glyph);
        }
      }
      static constexpr std::array<Entry, 15> kExtraTable{{
          {"confirm", "check"},
          {"approve", "check"},
          {"ok", "check"},
          {"yes", "check"},
          {"mark-read", "check"},
          {"mark-as-read", "check"},
          {"download", "download"},
          {"install", "download"},
          {"update", "download"},
          {"save", "download"},
          {"archive", "archive"},
          {"share", "share"},
          {"mute", "bell-off"},
          {"silence", "bell-off"},
          {"snooze", "bell-off"},
      }};
      for (const auto& entry : kExtraTable) {
        if (token == entry.key) {
          return std::string(entry.glyph);
        }
      }
      static constexpr std::array<Entry, 6> kEditTable{{
          {"settings", "settings"},
          {"configure", "settings"},
          {"preferences", "settings"},
          {"options", "settings"},
          {"edit", "pencil"},
          {"annotate", "pencil"},
      }};
      for (const auto& entry : kEditTable) {
        if (token == entry.key) {
          return std::string(entry.glyph);
        }
      }
      return {};
    }

  } // namespace detail

  inline NotificationActionPresentation resolveNotificationActionPresentation(
      std::string_view actionKey,
      std::string_view label,
      const std::unordered_map<std::string, std::string>* explicitGlyphs = nullptr
  ) {
    const std::string normalizedKey = detail::normalizeActionToken(actionKey);
    const std::string normalizedLabel = detail::normalizeActionToken(label);
    const bool destructive = detail::isDestructiveActionToken(normalizedKey)
        || detail::isDestructiveActionToken(normalizedLabel);

    if (explicitGlyphs != nullptr) {
      if (const auto it = explicitGlyphs->find(std::string(actionKey));
          it != explicitGlyphs->end() && !it->second.empty()) {
        return {.glyph = it->second, .destructive = destructive};
      }
    }

    std::string glyph = detail::glyphForActionToken(normalizedKey);
    if (glyph.empty()) {
      glyph = detail::glyphForActionToken(normalizedLabel);
    }
    return {.glyph = std::move(glyph), .destructive = destructive};
  }

  inline std::unique_ptr<Button> makeNotificationControlButton(
      std::string label,
      std::string glyph,
      float scale,
      bool destructive = false
  ) {
    const auto normalRole = destructive ? ColorRole::Error : ColorRole::OnSurface;
    const auto activeRole = destructive ? ColorRole::Error : ColorRole::Primary;
    ui::ButtonProps props;
    if (!label.empty()) {
      props.text = std::move(label);
    }
    if (!glyph.empty()) {
      props.glyph = std::move(glyph);
      props.glyphSize = Style::fontSizeCaption * scale;
    }
    props.fontSize = Style::fontSizeCaption * scale;
    props.paddingV = 2.0F * scale;
    props.paddingH = 0.0F;
    props.radius = 0.0F;
    props.configure = [normalRole, activeRole, scale](Button& button) {
      button.setMinHeight(0.0F);
      button.setGap(Style::spaceXs * scale);
      button.setCustomPalette(
          Button::ButtonPalette{
              .borderWidth = 0.0F,
              .normal =
                  {
                      .bg = clearColorSpec(),
                      .border = clearColorSpec(),
                      .label = colorSpecFromRole(normalRole),
                  },
              .hover =
                  {
                      .bg = clearColorSpec(),
                      .border = clearColorSpec(),
                      .label = colorSpecFromRole(activeRole),
                  },
              .pressed =
                  {
                      .bg = clearColorSpec(),
                      .border = clearColorSpec(),
                      .label = colorSpecFromRole(activeRole),
                  },
              .disabled =
                  {
                      .bg = clearColorSpec(),
                      .border = clearColorSpec(),
                      .label = colorSpecFromRole(
                          normalRole,
                          0.55F /* palette-alpha-exception: Disabled borderless notification
                                   control label. */
                      ),
                  },
              .selected = std::nullopt,
          }
      );
    };
    return ui::button(std::move(props));
  }

  inline void populateNotificationActionRows(
      Renderer& renderer,
      Flex& container,
      std::vector<std::unique_ptr<Button>>& buttons,
      float maxRowWidth,
      float buttonGap,
      float rowGap
  ) {
    container.setDirection(FlexDirection::Vertical);
    container.setAlign(FlexAlign::Stretch);
    container.setJustify(FlexJustify::Start);
    container.setGap(rowGap);
    container.setFillWidth(true);
    container.setMinWidth(maxRowWidth);

    auto rows = wrapButtonsIntoRows(renderer, buttons, maxRowWidth, buttonGap);
    for (auto& rowButtons : rows) {
      auto row = std::make_unique<Flex>();
      row->setDirection(FlexDirection::Horizontal);
      row->setAlign(FlexAlign::Center);
      row->setJustify(FlexJustify::End);
      row->setGap(buttonGap);
      row->setFillWidth(true);
      for (auto& btn : rowButtons) {
        if (rowButtons.size() == 1) {
          btn->setMaxWidth(maxRowWidth);
        }
        row->addChild(std::move(btn));
      }
      container.addChild(std::move(row));
    }
  }

  inline std::unique_ptr<Button> makeJobControlButton(
      std::string label,
      std::string glyph,
      float scale,
      bool destructive = false
  ) {
    return makeNotificationControlButton(
        std::move(label),
        std::move(glyph),
        scale,
        destructive
    );
  }

} // namespace nythera::shell

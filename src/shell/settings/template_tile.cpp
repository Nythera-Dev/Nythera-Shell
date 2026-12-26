#include "shell/settings/template_tile.h"

#include "core/input/keybind_matcher.h"
#include "cursor-shape-v1-client-protocol.h"
#include "render/scene/input_area.h"
#include "theme/builtin_templates.h"
#include "ui/builders.h"
#include "ui/controls/button.h"
#include "ui/controls/checkbox.h"
#include "ui/controls/label.h"
#include "ui/palette.h"
#include "ui/style.h"
#include "ui/tooltip/tooltip_content.h"

#include <linux/input-event-codes.h>
#include <string>

namespace settings {

  constexpr float kCategoryLabelOpacity = 0.75F;

  TemplateTile::TemplateTile(float scale) : m_scale(scale) {
    setDirection(FlexDirection::Horizontal);
    setAlign(FlexAlign::Center);
    setGap(Style::spaceXs * scale);
    setPadding(Style::spaceXs * scale, Style::spaceSm * scale);
    setStyleRadius(Style::radiusMd, scale);

    // The checkbox only shows the state: the grid or the card's own input area handles the click.
    addChild(
        ui::checkbox({
            .out = &m_checkbox,
            .scale = scale,
            .configure = [](Checkbox& checkbox) {
              checkbox.setHitTestVisible(false);
              checkbox.setExcludeSubtreeFromTabOrder(true);
            },
        })
    );

    auto text = ui::column({.align = FlexAlign::Start, .flexGrow = 1.0F});
    text->addChild(
        ui::label({
            .out = &m_nameLabel,
            .fontSize = Style::fontSizeBody * scale,
            .fontWeight = FontWeight::Medium,
            .maxLines = 1,
            .ellipsize = TextEllipsize::End,
        })
    );
    text->addChild(
        ui::label({
            .out = &m_categoryLabel,
            .fontSize = Style::fontSizeCaption * scale,
            .maxLines = 1,
            .ellipsize = TextEllipsize::End,
            .visible = false,
        })
    );
    addChild(std::move(text));
    addChild(
        ui::button({
            .out = &m_readmeButton,
            .glyph = "external-link",
            .glyphSize = Style::fontSizeBody * scale,
            .controlHeight = Style::controlHeightSm * scale,
            .variant = ButtonVariant::Ghost,
            .width = Style::controlHeightSm * scale,
            .height = Style::controlHeightSm * scale,
            .visible = false,
            .participatesInLayout = false,
            .configure = [](Button& button) {
              button.setHitTestVisible(false);
              button.setTabStop(false);
            },
        })
    );
    setState(false, false, false);
  }

  std::unique_ptr<TemplateTile> TemplateTile::card(
      float scale,
      const nythera::theme::AvailableTemplate& entry,
      bool enabled,
      std::string_view readmeTooltip,
      std::function<void(bool enabled)> onToggle,
      std::function<void()> onOpenReadme
  ) {
    auto tile = std::make_unique<TemplateTile>(scale);
    TemplateTile* self = tile.get();
    self->m_enabled = enabled;
    self->setContent(entry.displayName, entry.category, !entry.documentationUrl.empty());

    const auto sync = [self] { self->syncStandaloneState(); };
    const auto toggle = [self, onToggle = std::move(onToggle)] {
      self->m_enabled = !self->m_enabled;
      self->syncStandaloneState();
      if (onToggle) {
        onToggle(self->m_enabled);
      }
    };

    auto area = std::make_unique<InputArea>();
    area->setCursorShape(WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_POINTER);
    area->setFocusable(true);
    area->setTabFocusKey("settings.templates." + entry.id);
    if (std::string tooltip = nythera::theme::formatTemplateTooltip(entry); !tooltip.empty()) {
      area->setTooltip(std::move(tooltip));
    }
    area->setOnEnter([sync](const InputArea::PointerData& /*data*/) { sync(); });
    area->setOnLeave(sync);
    area->setOnFocusGain(sync);
    area->setOnFocusLoss(sync);
    area->setOnClick([toggle](const InputArea::PointerData& data) {
      if (data.button == BTN_LEFT) {
        toggle();
      }
    });
    area->setOnKeyDown([toggle](const InputArea::KeyData& key) {
      if (key.pressed && KeybindMatcher::matches(KeybindAction::Validate, key.sym, key.modifiers)) {
        toggle();
      }
    });
    area->setParticipatesInLayout(false);
    area->setZIndex(1);
    self->m_inputArea = static_cast<InputArea*>(self->addChild(std::move(area)));

    Button& readme = *self->m_readmeButton;
    readme.setHitTestVisible(true);
    readme.setTabStop(true);
    readme.setZIndex(2);
    readme.setTooltip(readmeTooltip);
    readme.setOnClick(std::move(onOpenReadme));
    // Hovering the readme button keeps the card hovered.
    readme.setOnEnter(sync);
    readme.setOnLeave(sync);

    self->syncStandaloneState();
    return tile;
  }

  void TemplateTile::setContent(std::string_view name, std::string_view category, bool hasReadme) {
    m_nameLabel->setText(name);
    m_categoryLabel->setText(category);
    const bool hasCategory = !category.empty();
    m_categoryLabel->setVisible(hasCategory);
    m_categoryLabel->setParticipatesInLayout(hasCategory);
    m_readmeButton->setVisible(hasReadme);
    m_readmeButton->setParticipatesInLayout(hasReadme);
  }

  void TemplateTile::setState(bool enabled, bool focused, bool hovered) {
    // A click toggles the template, so the focus marks where Enter acts: the focus ring, with the
    // highlight fill unless the template is enabled (chosen).
    const ColorRole foreground = enabled
        ? ColorRole::OnPrimary
        : (hovered || focused ? ColorRole::OnHover : ColorRole::OnSurface);
    auto readmePalette = Button::defaultPalette(ButtonVariant::Ghost);
    readmePalette.normal.label = colorSpecFromRole(foreground);
    readmePalette.hover.bg = colorSpecFromRole(ColorRole::Surface);
    readmePalette.hover.label = colorSpecFromRole(ColorRole::OnSurface);
    m_readmeButton->setCustomPalette(readmePalette);

    m_checkbox->setChecked(enabled);
    m_checkbox->setCheckedColors(
        colorSpecFromRole(ColorRole::Surface),
        colorSpecFromRole(foreground),
        colorSpecFromRole(ColorRole::Primary)
    );

    const float borderWidth = Style::borderWidth * m_scale;
    if (enabled) {
      setFill(colorSpecFromRole(ColorRole::Primary));
      setBorder(
          focused ? colorSpecFromRole(ColorRole::Primary)
                  : colorSpecFromRole(
                        ColorRole::Primary,
                        0.9F /* palette-alpha-exception: The template tile uses a muted rim to
                                distinguish it from the primary action button. */
                    ),
          focused ? Style::focusRingWidth * m_scale : borderWidth
      );
      m_nameLabel->setColor(colorSpecFromRole(ColorRole::OnPrimary));
      m_categoryLabel->setColor(colorSpecFromRole(ColorRole::OnPrimary, kCategoryLabelOpacity));
    } else if (hovered || focused) {
      setFill(colorSpecFromRole(ColorRole::Hover));
      setBorder(
          colorSpecFromRole(focused ? ColorRole::Primary : ColorRole::Hover),
          focused ? Style::focusRingWidth * m_scale : borderWidth
      );
      m_nameLabel->setColor(colorSpecFromRole(ColorRole::OnHover));
      m_categoryLabel->setColor(colorSpecFromRole(ColorRole::OnHover, kCategoryLabelOpacity));
    } else {
      setFill(colorSpecFromRole(ColorRole::SurfaceContainerLow));
      setBorder(
          colorSpecFromRole(ColorRole::OutlineVariant, Style::disabledOutlineAlpha),
          borderWidth
      );
      m_nameLabel->setColor(colorSpecFromRole(ColorRole::OnSurface));
      m_categoryLabel->setColor(colorSpecFromRole(ColorRole::OnSurfaceVariant));
    }
  }

  void TemplateTile::syncStandaloneState() {
    const bool focused = m_inputArea->focused() && !m_inputArea->pressed();
    setState(m_enabled, focused, m_inputArea->hovered() || m_readmeButton->hovered());
  }

  void TemplateTile::doLayout(Renderer& renderer) {
    GridTile::doLayout(renderer);
    if (m_inputArea != nullptr) {
      m_inputArea->setPosition(0.0F, 0.0F);
      m_inputArea->setFrameSize(width(), height());
    }
  }

  void TemplateTile::setReadmeHovered(bool hovered) { m_readmeButton->setHoveredVisual(hovered); }

  bool TemplateTile::hitTestReadme(
      float cellWidth,
      float cellHeight,
      float scale,
      float localX,
      float localY
  ) {
    const auto insets = readmeTooltipAnchorInsets(cellWidth, cellHeight, scale);
    return localX >= insets.left
        && localX < cellWidth - insets.right
        && localY >= insets.top
        && localY < cellHeight - insets.bottom;
  }

  TooltipAnchorInsets
  TemplateTile::readmeTooltipAnchorInsets(float cellWidth, float cellHeight, float scale) {
    const float size = Style::controlHeightSm * scale;
    const float inset = Style::spaceSm * scale;
    const float left = Style::rtl() ? inset : cellWidth - inset - size;
    const float top = (cellHeight - size) * 0.5F;
    return TooltipAnchorInsets{
        .top = top,
        .right = cellWidth - left - size,
        .bottom = top,
        .left = left
    };
  }

} // namespace settings

#include "ui/dialog/DialogManager.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Event.hpp>
#include <functional>
#include <memory>
#include <string>

#include "core/Property.hpp"
#include "core/Tiles.hpp"
#include "ui/AssetsManager.hpp"
#include "ui/component/Color.hpp"
#include "ui/component/Constants.hpp"
#include "ui/component/Style.hpp"
#include "ui/component/Widgets.hpp"

namespace ui {

// ── Static helpers ──────────────────────────────────────────────────────────

float DialogManager::buttonWidth() {
  return (layout::dialog::modalWidth - 2.0f * layout::dialog::padding -
          layout::dialog::rowGap) /
         2.0f;
}

namespace {
sf::Color groupColor(core::ColorGroup group) {
  using CG = core::ColorGroup;
  switch (group) {
    case CG::BROWN:
      return board::property::brown;
    case CG::LIGHT_BLUE:
      return board::property::lightBlue;
    case CG::PINK:
      return board::property::pink;
    case CG::ORANGE:
      return board::property::orange;
    case CG::RED:
      return board::property::red;
    case CG::YELLOW:
      return board::property::yellow;
    case CG::GREEN:
      return board::property::green;
    case CG::DARK_BLUE:
      return board::property::darkBlue;
    case CG::GREY:
      return board::property::grey;
    case CG::PURPLE:
      return board::property::purple;
    case CG::LIGHT_GREEN:
      return board::property::lightGreen;
    case CG::LAVENDER:
      return board::property::lavender;
    case CG::WHITE:
      return board::property::white;
    case CG::BLACK:
      return board::property::black;
    default:
      return board::property::defaultColor;
  }
}
}  // namespace

sf::Color DialogManager::propertyBandColor(const core::Property& property) {
  if (property.getType() == core::PropertyTileType::STREET) {
    return groupColor(
        static_cast<const core::Street&>(property).getColorGroup());
  }
  return board::property::defaultColor;
}

std::string DialogManager::formatMoney(int amount) {
  return "M" + std::to_string(amount);
}

// ── Modal infrastructure ────────────────────────────────────────────────────

DialogManager::DialogManager(sf::RenderWindow& window)
    : window_(window),
      font_(AssetsManager::get().getFont(font::primaryFamily)) {}

void DialogManager::runModalLoop(Panel& overlay,
                                 const std::function<bool()>& isDone) {
  while (window_.isOpen() && !isDone()) {
    sf::Event event;
    while (window_.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window_.close();
        return;
      }
      overlay.handleEvent(event, window_);
    }
    overlay.update(window_);
    window_.clear(palette::white);
    overlay.render(window_);
    window_.display();
  }
}

std::unique_ptr<Panel> DialogManager::buildModalOverlay(
    sf::Vector2f dialogSize) {
  auto overlay = std::make_unique<Panel>(
      sf::Vector2f{0, 0}, sf::Vector2f{size::width, size::height},
      PanelStyle(palette::black20));

  const float x = (size::width - dialogSize.x) / 2.0f;
  const float y = (size::height - dialogSize.y) / 2.0f;
  auto dialog = std::make_unique<Panel>(
      sf::Vector2f{x, y}, dialogSize,
      PanelStyle(palette::white, palette::lightGrey, size::lineThickness));
  overlay->addChild("dialog", std::move(dialog));
  return overlay;
}

void DialogManager::addTitleBand(Panel& panel, const std::string& title,
                                 float width) {
  const LabelStyle labelStyle(
      typography::dialogTitle, palette::black, typography::titleStyle,
      HorizontalAlign::Center, VerticalAlign::Middle,
      {layout::dialog::padding, 0}, false, typography::logBody);

  const sf::Vector2f bandOrigin = panel.position();
  auto band = std::make_unique<Panel>(
      bandOrigin, sf::Vector2f{width, layout::dialog::titleHeight},
      PanelStyle(component::sideBar, palette::lightGrey, size::lineThickness));

  auto label = std::make_unique<Label>(
      title, font_, bandOrigin,
      sf::Vector2f{width, layout::dialog::titleHeight}, labelStyle);

  band->addChild(std::move(label));
  panel.addChild("title-band", std::move(band));
}

// ── Deed panel ──────────────────────────────────────────────────────────────

void DialogManager::buildDeedPanel(Panel& parent,
                                   const core::Property& property,
                                   sf::Vector2f origin, sf::Vector2f deedSize) {
  const sf::Color bandColor = propertyBandColor(property);

  const sf::Vector2f ao{parent.position().x + origin.x,
                        parent.position().y + origin.y};
  auto deed = std::make_unique<Panel>(
      ao, deedSize,
      PanelStyle(palette::white, palette::black, size::lineThickness));

  auto colorBand = std::make_unique<Panel>(
      ao, sf::Vector2f{deedSize.x, layout::dialog::deedBandHeight},
      PanelStyle(bandColor, palette::black, size::lineThickness));

  const LabelStyle bandLabelStyle(
      typography::dialogTitle, palette::black, typography::titleStyle,
      HorizontalAlign::Center, VerticalAlign::Middle,
      {layout::dialog::padding * 0.5f, 0}, true, typography::logBody);

  auto bandLabel = std::make_unique<Label>(
      property.getName(), font_, ao,
      sf::Vector2f{deedSize.x, layout::dialog::deedBandHeight}, bandLabelStyle);

  colorBand->addChild(std::move(bandLabel));
  deed->addChild("band", std::move(colorBand));

  const float rowHeight = layout::dialog::deedRowHeight;

  const LabelStyle bodyStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Left, VerticalAlign::Top,
      {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

  const LabelStyle bodyRightStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Right, VerticalAlign::Top,
      {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

  int rowIdx = 0;
  auto addRow = [&](const std::string& key, const std::string& value) {
    const float ry = ao.y + layout::dialog::deedBandHeight +
                     layout::dialog::padding * 0.5f +
                     static_cast<float>(rowIdx) * rowHeight;
    deed->addChild(std::make_unique<Label>(
        key, font_, sf::Vector2f{ao.x, ry},
        sf::Vector2f{deedSize.x * 0.6f, rowHeight}, bodyStyle));
    deed->addChild(std::make_unique<Label>(
        value, font_, sf::Vector2f{ao.x + deedSize.x * 0.6f, ry},
        sf::Vector2f{deedSize.x * 0.4f, rowHeight}, bodyRightStyle));
    ++rowIdx;
  };

  // Pemilik row first
  const std::string ownerName =
      property.getOwner() ? property.getOwner()->getName() : "BANK";
  addRow("Pemilik", ownerName);
  addRow("Harga", formatMoney(property.getPrice()));
  addRow("Gadai", formatMoney(property.getMortgageValue()));

  if (property.getType() == core::PropertyTileType::STREET) {
    const auto& street = static_cast<const core::Street&>(property);
    const int baseRent = static_cast<int>(property.calculateRent(0, 1, false));
    addRow("Sewa", formatMoney(baseRent));
    addRow("1 Rumah", formatMoney(street.calculateRent(0, 1, true)));
    addRow("2 Rumah", formatMoney(street.calculateRent(0, 1, true)));
    addRow("Rumah Biaya", formatMoney(street.getHouseCost()));
  }

  parent.addChild("deed", std::move(deed));
}

}  // namespace ui

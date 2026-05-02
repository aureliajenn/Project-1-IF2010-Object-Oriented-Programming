#include <SFML/Graphics/Color.hpp>
#include <memory>
#include <string>

#include "core/Property.hpp"
#include "core/player/Player.hpp"
#include "ui/component/Color.hpp"
#include "ui/component/Constants.hpp"
#include "ui/component/Style.hpp"
#include "ui/component/Widgets.hpp"
#include "ui/dialog/DialogManager.hpp"

namespace ui {

void DialogManager::showDeed(const core::Property& property) {
  bool done = false;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "SERTIFIKAT PROPERTI", layout::dialog::modalWidth);

  const sf::Vector2f deedOrigin{
      layout::dialog::padding,
      layout::dialog::titleHeight + layout::dialog::padding};
  const sf::Vector2f deedSize{
      layout::dialog::modalWidth - 2.0f * layout::dialog::padding,
      layout::dialog::modalHeight - layout::dialog::titleHeight -
          3.0f * layout::dialog::padding - layout::dialog::buttonHeight};
  buildDeedPanel(*dialog, property, deedOrigin, deedSize);

  const float buttonY = layout::dialog::modalHeight -
                        layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle closeStyle(
      palette::black, palette::darkGrey, palette::black,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "TUTUP", font_,
      sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{layout::dialog::modalWidth - 2.0f * layout::dialog::padding,
                   layout::dialog::buttonHeight},
      closeStyle, [&done]() { done = true; }));

  runModalLoop(*overlay, [&done]() { return done; });
}

void DialogManager::showOwnedProperties(const core::Player& player) {
  bool done = false;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "PROPERTI: " + player.getName(),
               layout::dialog::modalWidth);

  const auto& properties = player.getOwnedProperties();
  const LabelStyle rowStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Left, VerticalAlign::Middle,
      {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

  float y = layout::dialog::titleHeight + layout::dialog::padding * 0.5f;
  const float rowHeight = layout::dialog::buttonHeight * 0.65f;

  for (const core::Property* property : properties) {
    if (!property) continue;
    dialog->addChild(std::make_unique<Label>(
        property->getName() + "   " + formatMoney(property->getPrice()), font_,
        sf::Vector2f{d.x, d.y + y},
        sf::Vector2f{layout::dialog::modalWidth, rowHeight}, rowStyle));
    y += rowHeight + layout::dialog::rowGap * 0.5f;
  }

  if (properties.empty()) {
    dialog->addChild(std::make_unique<Label>(
        "Tidak ada properti.", font_,
        sf::Vector2f{
            d.x, d.y + layout::dialog::titleHeight + layout::dialog::padding},
        sf::Vector2f{layout::dialog::modalWidth, layout::dialog::buttonHeight},
        rowStyle));
  }

  const float buttonY = layout::dialog::modalHeight -
                        layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle closeStyle(
      palette::black, palette::darkGrey, palette::black,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "TUTUP", font_,
      sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{layout::dialog::modalWidth - 2.0f * layout::dialog::padding,
                   layout::dialog::buttonHeight},
      closeStyle, [&done]() { done = true; }));

  runModalLoop(*overlay, [&done]() { return done; });
}

void DialogManager::showBankruptcy(const core::Player& player) {
  bool done = false;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight * 0.45f});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const float modalHeight = layout::dialog::modalHeight * 0.45f;
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "BANGKRUT", layout::dialog::modalWidth);

  const LabelStyle messageStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Center, VerticalAlign::Middle,
      {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

  dialog->addChild(std::make_unique<Label>(
      player.getName() + " telah bangkrut!", font_,
      sf::Vector2f{d.x, d.y + layout::dialog::titleHeight +
                            layout::dialog::padding * 0.5f},
      sf::Vector2f{layout::dialog::modalWidth, layout::dialog::buttonHeight},
      messageStyle));

  const float buttonY =
      modalHeight - layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle okStyle(
      palette::black, palette::darkGrey, palette::black,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "OK", font_, sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{layout::dialog::modalWidth - 2.0f * layout::dialog::padding,
                   layout::dialog::buttonHeight},
      okStyle, [&done]() { done = true; }));

  runModalLoop(*overlay, [&done]() { return done; });
}

void DialogManager::showAuctionResult(const core::Player* winner, int amount) {
  bool done = false;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight * 0.45f});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const float modalHeight = layout::dialog::modalHeight * 0.45f;
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "HASIL LELANG", layout::dialog::modalWidth);

  const std::string message =
      winner ? winner->getName() + " menang dengan " + formatMoney(amount)
             : "Tidak ada pemenang.";

  const LabelStyle messageStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Center, VerticalAlign::Middle,
      {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

  dialog->addChild(std::make_unique<Label>(
      message, font_,
      sf::Vector2f{d.x, d.y + layout::dialog::titleHeight +
                            layout::dialog::padding * 0.5f},
      sf::Vector2f{layout::dialog::modalWidth, layout::dialog::buttonHeight},
      messageStyle));

  const float buttonY =
      modalHeight - layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle okStyle(
      palette::black, palette::darkGrey, palette::black,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "OK", font_, sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{layout::dialog::modalWidth - 2.0f * layout::dialog::padding,
                   layout::dialog::buttonHeight},
      okStyle, [&done]() { done = true; }));

  runModalLoop(*overlay, [&done]() { return done; });
}

bool DialogManager::showConfirmation(const std::string& message) {
  bool done = false;
  bool result = false;

  const float mh = layout::dialog::modalHeight * 0.45f;
  auto overlay = buildModalOverlay({layout::dialog::modalWidth, mh});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "KONFIRMASI", layout::dialog::modalWidth);

  const LabelStyle msgStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Center, VerticalAlign::Middle,
      {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

  const float labelH = mh - layout::dialog::titleHeight -
                       layout::dialog::buttonHeight -
                       3.0f * layout::dialog::padding;
  dialog->addChild(std::make_unique<Label>(
      message, font_,
      sf::Vector2f{d.x,
                   d.y + layout::dialog::titleHeight + layout::dialog::padding},
      sf::Vector2f{layout::dialog::modalWidth, labelH}, msgStyle));

  const float buttonY =
      mh - layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle yesStyle(
      component::button::confirm, accent::lightGreen, accent::darkGreen,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  const ButtonStyle noStyle(
      component::button::cancel, accent::pink, accent::darkRed,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "YA", font_, sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, yesStyle,
      [&done, &result]() {
        result = true;
        done = true;
      }));

  dialog->addChild(std::make_unique<Button>(
      "TIDAK", font_,
      sf::Vector2f{d.x + layout::dialog::padding + buttonWidth() +
                       layout::dialog::rowGap,
                   d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, noStyle,
      [&done]() { done = true; }));

  runModalLoop(*overlay, [&done]() { return done; });
  return result;
}

std::string DialogManager::promptSavePath(const std::string& defaultPath) {
  bool done = false;
  bool confirmed = false;
  std::string inputText = defaultPath;

  const float mh = layout::dialog::modalHeight * 0.38f;
  auto overlay = buildModalOverlay({layout::dialog::modalWidth, mh});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "SIMPAN KE", layout::dialog::modalWidth);

  const float inputY =
      layout::dialog::titleHeight + layout::dialog::padding * 0.6f;
  const float inputH = layout::dialog::buttonHeight;
  auto textInput = std::make_unique<TextInput>(
      sf::Vector2f{d.x + layout::dialog::padding, d.y + inputY},
      sf::Vector2f{layout::dialog::modalWidth - 2.0f * layout::dialog::padding,
                   inputH},
      font_, inputText);
  textInput->setOnChanged(
      [&inputText](const std::string& t) { inputText = t; });
  dialog->addChild("path-input", std::move(textInput));

  const float buttonY =
      mh - layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle okStyle(
      component::button::confirm, accent::lightGreen, accent::darkGreen,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  const ButtonStyle cancelStyle(
      component::button::cancel, accent::pink, accent::darkRed,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "SIMPAN", font_,
      sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, okStyle,
      [&done, &confirmed]() {
        confirmed = true;
        done = true;
      }));

  dialog->addChild(std::make_unique<Button>(
      "BATAL", font_,
      sf::Vector2f{d.x + layout::dialog::padding + buttonWidth() +
                       layout::dialog::rowGap,
                   d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, cancelStyle,
      [&done]() { done = true; }));

  runModalLoop(*overlay, [&done]() { return done; });
  return confirmed ? inputText : "";
}

}  // namespace ui

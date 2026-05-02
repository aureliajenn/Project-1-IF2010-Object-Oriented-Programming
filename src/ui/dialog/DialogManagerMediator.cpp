#include <SFML/Graphics/Color.hpp>
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "core/Property.hpp"
#include "core/card/Card.hpp"
#include "core/player/Player.hpp"
#include "ui/component/Color.hpp"
#include "ui/component/Constants.hpp"
#include "ui/component/Style.hpp"
#include "ui/component/Widgets.hpp"
#include "ui/dialog/DialogManager.hpp"

namespace ui {

core::Property* DialogManager::selectFestivalProperty(core::Player& player) {
  const auto& properties = player.getOwnedProperties();
  if (properties.empty()) return nullptr;

  core::Property* selected = nullptr;
  bool done = false;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "FESTIVAL: PILIH PROPERTI", layout::dialog::modalWidth);

  const LabelStyle infoStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Center, VerticalAlign::Top,
      {layout::dialog::padding * 0.5f, layout::dialog::padding * 0.3f}, false,
      typography::logBody);

  dialog->addChild(std::make_unique<Label>(
      "Pilih properti untuk mendapat bonus festival:", font_,
      sf::Vector2f{d.x, d.y + layout::dialog::titleHeight +
                            layout::dialog::padding * 0.4f},
      sf::Vector2f{layout::dialog::modalWidth,
                   layout::dialog::buttonHeight * 0.7f},
      infoStyle));

  const ButtonStyle propertyStyle(
      palette::darkGrey, palette::lightGrey, palette::darkGrey,
      component::button::disabled, palette::black, size::lineThickness,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {layout::dialog::padding * 0.3f, 0},
                 true, typography::logBody));

  const float startY = layout::dialog::titleHeight +
                       layout::dialog::buttonHeight * 0.7f +
                       layout::dialog::padding;
  const float fullButtonWidth =
      layout::dialog::modalWidth - 2.0f * layout::dialog::padding;

  for (size_t i = 0; i < properties.size() && i < 8; ++i) {
    core::Property* property = properties[i];
    if (!property) continue;

    const float y =
        startY + static_cast<float>(i) *
                     (layout::dialog::buttonHeight + layout::dialog::rowGap);

    dialog->addChild(std::make_unique<Button>(
        property->getName() + "  " + formatMoney(property->getPrice()), font_,
        sf::Vector2f{d.x + layout::dialog::padding, d.y + y},
        sf::Vector2f{fullButtonWidth, layout::dialog::buttonHeight},
        propertyStyle, [&selected, &done, property]() {
          selected = property;
          done = true;
        }));
  }

  const ButtonStyle cancelStyle(
      component::button::cancel, accent::pink, accent::darkRed,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  const float cancelY =
      startY + 8.0f * (layout::dialog::buttonHeight + layout::dialog::rowGap) +
      layout::dialog::padding;

  dialog->addChild(std::make_unique<Button>(
      "BATAL", font_,
      sf::Vector2f{d.x + layout::dialog::padding, d.y + cancelY},
      sf::Vector2f{fullButtonWidth, layout::dialog::buttonHeight}, cancelStyle,
      [&done]() { done = true; }));

  runModalLoop(*overlay, [&done]() { return done; });
  return selected;
}

bool DialogManager::offerProperty(core::Player& player,
                                  core::Property& property) {
  bool accept = false;
  bool done = false;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "TAWARAN PROPERTI", layout::dialog::modalWidth);

  const sf::Vector2f deedOrigin{
      layout::dialog::padding,
      layout::dialog::titleHeight + layout::dialog::padding};
  const sf::Vector2f deedSize{
      layout::dialog::deedWidth,
      layout::dialog::deedHeight - layout::dialog::titleHeight -
          2.0f * layout::dialog::padding - layout::dialog::buttonHeight -
          layout::dialog::rowGap};
  buildDeedPanel(*dialog, property, deedOrigin, deedSize);

  const LabelStyle infoStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Left, VerticalAlign::Top,
      {layout::dialog::padding * 0.4f, layout::dialog::padding * 0.3f}, false,
      typography::logBody);

  dialog->addChild(std::make_unique<Label>(
      player.getName() + "  " + formatMoney(player.getBalance()), font_,
      sf::Vector2f{d.x + layout::dialog::padding,
                   d.y + layout::dialog::titleHeight + deedSize.y +
                       2.0f * layout::dialog::padding},
      sf::Vector2f{layout::dialog::modalWidth - 2.0f * layout::dialog::padding,
                   layout::dialog::buttonHeight * 0.7f},
      infoStyle));

  const float buttonY = layout::dialog::modalHeight -
                        layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle buyStyle(
      component::button::confirm, accent::lightGreen, accent::darkGreen,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  const ButtonStyle auctionStyle(
      component::button::cancel, accent::pink, accent::darkRed,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "BELI", font_, sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, buyStyle,
      [&accept, &done]() {
        accept = true;
        done = true;
      }));

  dialog->addChild(std::make_unique<Button>(
      "LELANG", font_,
      sf::Vector2f{d.x + layout::dialog::padding + buttonWidth() +
                       layout::dialog::rowGap,
                   d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, auctionStyle,
      [&accept, &done]() {
        accept = false;
        done = true;
      }));

  runModalLoop(*overlay, [&done]() { return done; });
  return accept;
}

bool DialogManager::chooseTaxMethod(core::Player& player, int flatAmount,
                                    int percentageAmount) {
  bool usePercent = false;
  bool done = false;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight * 0.5f});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const float modalHeight = layout::dialog::modalHeight * 0.5f;
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "PILIH METODE PAJAK", layout::dialog::modalWidth);

  const LabelStyle infoStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Center, VerticalAlign::Middle,
      {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

  dialog->addChild(std::make_unique<Label>(
      player.getName() + " - pilih cara bayar pajak:", font_,
      sf::Vector2f{d.x, d.y + layout::dialog::titleHeight +
                            layout::dialog::padding * 0.5f},
      sf::Vector2f{layout::dialog::modalWidth,
                   layout::dialog::buttonHeight * 0.7f},
      infoStyle));

  const float buttonY =
      modalHeight - layout::dialog::buttonHeight - layout::dialog::padding;

  const ButtonStyle flatStyle(
      accent::darkBlue, accent::blue50, accent::darkBlue,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  const ButtonStyle percentStyle(
      accent::purple, accent::lavender, accent::purple,
      component::button::disabled, sf::Color::Transparent, 0,
      LabelStyle(typography::buttonPrimary, palette::white,
                 typography::buttonStyle, HorizontalAlign::Center,
                 VerticalAlign::Middle, {0, 0}, false, typography::logBody));

  dialog->addChild(std::make_unique<Button>(
      "TETAP " + formatMoney(flatAmount), font_,
      sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, flatStyle,
      [&usePercent, &done]() {
        usePercent = false;
        done = true;
      }));

  dialog->addChild(std::make_unique<Button>(
      "PERSEN " + formatMoney(percentageAmount), font_,
      sf::Vector2f{d.x + layout::dialog::padding + buttonWidth() +
                       layout::dialog::rowGap,
                   d.y + buttonY},
      sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, percentStyle,
      [&usePercent, &done]() {
        usePercent = true;
        done = true;
      }));

  runModalLoop(*overlay, [&done]() { return done; });
  return usePercent;
}

std::pair<core::Player*, int> DialogManager::runAuction(
    core::Property* property,
    const std::vector<core::Player*>& eligiblePlayers) {
  if (!property || eligiblePlayers.empty()) return {nullptr, 0};

  std::vector<core::Player*> remaining = eligiblePlayers;
  std::unordered_map<core::Player*, int> playerBids;
  for (auto* p : eligiblePlayers) playerBids[p] = 0;

  int currentBid = 0;
  core::Player* currentWinner = nullptr;
  bool done = false;
  size_t activeIndex = 0;
  std::string bidInput = "10";

  const int stepBid = 10;

  auto rebuild = [&]() -> std::unique_ptr<Panel> {
    const float mw = layout::dialog::auctionModalWidth;
    const float mh = layout::dialog::auctionModalHeight;
    auto overlay = buildModalOverlay({mw, mh});
    Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
    const sf::Vector2f d = dialog->position();

    addTitleBand(*dialog, "LELANG: " + property->getName(), mw);

    if (remaining.empty()) {
      done = true;
      return overlay;
    }

    core::Player* bidder = remaining[activeIndex % remaining.size()];

    // ── Player bid table ──────────────────────────────────────────────────
    const float tableY =
        layout::dialog::titleHeight + layout::dialog::padding * 0.3f;
    const float rowH = layout::dialog::auctionPlayerRowHeight;

    const LabelStyle rowStyle(
        typography::dialogBody, palette::black, typography::regular,
        HorizontalAlign::Left, VerticalAlign::Middle,
        {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);
    const LabelStyle rowRightStyle(
        typography::dialogBody, palette::black, typography::regular,
        HorizontalAlign::Right, VerticalAlign::Middle,
        {layout::dialog::padding * 0.4f, 0}, false, typography::logBody);

    for (size_t i = 0; i < eligiblePlayers.size(); ++i) {
      core::Player* p = eligiblePlayers[i];
      const float ry = tableY + static_cast<float>(i) * rowH;
      const bool isBidder = (p == bidder);
      const bool isWinner = (p == currentWinner);
      const bool passed =
          std::find(remaining.begin(), remaining.end(), p) == remaining.end();

      std::string nameStr = std::string(isBidder ? "> " : "  ") + p->getName() +
                            std::string(passed     ? " (lewat)"
                                        : isWinner ? " *"
                                                   : "");
      const std::string bidStr =
          playerBids.at(p) > 0 ? formatMoney(playerBids.at(p)) : "-";

      dialog->addChild(
          std::make_unique<Label>(nameStr, font_, sf::Vector2f{d.x, d.y + ry},
                                  sf::Vector2f{mw * 0.65f, rowH}, rowStyle));
      dialog->addChild(std::make_unique<Label>(
          bidStr, font_, sf::Vector2f{d.x + mw * 0.65f, d.y + ry},
          sf::Vector2f{mw * 0.35f - layout::dialog::padding * 0.5f, rowH},
          rowRightStyle));
    }

    const float tableHeight = rowH * static_cast<float>(eligiblePlayers.size());
    const float midY = tableY + tableHeight + layout::dialog::padding * 0.3f;

    // ── Current bidder label ──────────────────────────────────────────────
    const LabelStyle infoStyle(typography::dialogBody, palette::black,
                               typography::regular, HorizontalAlign::Center,
                               VerticalAlign::Middle, {0, 0}, false,
                               typography::logBody);

    dialog->addChild(
        std::make_unique<Label>("Giliran: " + bidder->getName() + "  (M" +
                                    std::to_string(bidder->getBalance()) + ")",
                                font_, sf::Vector2f{d.x, d.y + midY},
                                sf::Vector2f{mw, rowH}, infoStyle));

    // ── Bid TextInput + winner label ──────────────────────────────────────
    const float inputY = midY + rowH + layout::dialog::padding * 0.2f;
    const float inputH = layout::dialog::buttonHeight;
    const float inputW = mw * 0.55f - layout::dialog::padding;

    bidInput = std::to_string(std::max(stepBid, currentBid + stepBid));
    auto textInput = std::make_unique<TextInput>(
        sf::Vector2f{d.x + layout::dialog::padding, d.y + inputY},
        sf::Vector2f{inputW, inputH}, font_, bidInput);
    textInput->setFilter([](char c) { return c >= '0' && c <= '9'; });
    textInput->setOnChanged(
        [&bidInput](const std::string& t) { bidInput = t; });
    dialog->addChild("bid-input", std::move(textInput));

    const std::string winnerText = currentWinner
                                       ? "Unggul: " + currentWinner->getName() +
                                             " " + formatMoney(currentBid)
                                       : "Belum ada";
    const float winLabelX =
        layout::dialog::padding + inputW + layout::dialog::rowGap;
    dialog->addChild(std::make_unique<Label>(
        winnerText, font_, sf::Vector2f{d.x + winLabelX, d.y + inputY},
        sf::Vector2f{mw - winLabelX - layout::dialog::padding, inputH},
        infoStyle));

    // ── Buttons ───────────────────────────────────────────────────────────
    const float buttonY =
        mh - layout::dialog::buttonHeight - layout::dialog::padding;
    const bool isLastWithNoBid =
        remaining.size() == 1 && currentWinner == nullptr;

    const ButtonStyle raiseStyle(
        component::button::confirm, accent::lightGreen, accent::darkGreen,
        component::button::disabled, sf::Color::Transparent, 0,
        LabelStyle(typography::buttonPrimary, palette::white,
                   typography::buttonStyle, HorizontalAlign::Center,
                   VerticalAlign::Middle, {0, 0}, false, typography::logBody));
    const ButtonStyle passStyle(
        component::button::cancel, accent::pink, accent::darkRed,
        component::button::disabled, sf::Color::Transparent, 0,
        LabelStyle(typography::buttonPrimary, palette::white,
                   typography::buttonStyle, HorizontalAlign::Center,
                   VerticalAlign::Middle, {0, 0}, false, typography::logBody));

    auto raiseButton = std::make_unique<Button>(
        "TAWAR", font_,
        sf::Vector2f{d.x + layout::dialog::padding, d.y + buttonY},
        sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, raiseStyle,
        [&, bidder]() {
          int bid = 0;
          try {
            bid = std::stoi(bidInput);
          } catch (const std::exception&) {
          }
          if (bid > currentBid && bidder->canAfford(bid)) {
            playerBids[bidder] = bid;
            currentBid = bid;
            currentWinner = bidder;
            remaining.erase(
                std::remove(remaining.begin(), remaining.end(), bidder),
                remaining.end());
            remaining.push_back(bidder);  // bidder stays in rotation
            activeIndex %= remaining.size();
            // All others gone?
            if (remaining.size() == 1) done = true;
          }
        });
    raiseButton->setActive(bidder->canAfford(currentBid + 1));
    dialog->addChild(std::move(raiseButton));

    auto passButton = std::make_unique<Button>(
        "LEWATI", font_,
        sf::Vector2f{d.x + layout::dialog::padding + buttonWidth() +
                         layout::dialog::rowGap,
                     d.y + buttonY},
        sf::Vector2f{buttonWidth(), layout::dialog::buttonHeight}, passStyle,
        [&, bidder]() {
          remaining.erase(
              std::remove(remaining.begin(), remaining.end(), bidder),
              remaining.end());
          if (remaining.size() <= 1) {
            done = true;
          } else {
            activeIndex %= remaining.size();
          }
        });
    passButton->setActive(!isLastWithNoBid);
    dialog->addChild(std::move(passButton));

    return overlay;
  };

  while (!done) {
    if (!remaining.empty()) {
      core::Player* bidder = remaining[activeIndex % remaining.size()];
      if (!bidder->isHuman()) {
        const int comBid = currentBid + 50;
        if (bidder->canAfford(comBid)) {
          playerBids[bidder] = comBid;
          currentBid = comBid;
          currentWinner = bidder;
          remaining.erase(
              std::remove(remaining.begin(), remaining.end(), bidder),
              remaining.end());
          remaining.push_back(bidder);
          activeIndex %= remaining.size();
          if (remaining.size() == 1) done = true;
        } else {
          remaining.erase(
              std::remove(remaining.begin(), remaining.end(), bidder),
              remaining.end());
          if (remaining.size() <= 1) {
            done = true;
          } else {
            activeIndex %= remaining.size();
          }
        }
        continue;
      }
    }

    auto overlay = rebuild();
    if (done) break;

    const size_t indexBefore = activeIndex;
    const size_t remainingBefore = remaining.size();
    const int bidBefore = currentBid;

    runModalLoop(*overlay, [&] {
      return done || activeIndex != indexBefore ||
             remaining.size() != remainingBefore || currentBid != bidBefore;
    });
  }

  return {currentWinner, currentBid};
}
core::ActionCard* DialogManager::selectCardToDrop(core::Player& player) {
  core::ActionCard* selected = nullptr;
  bool done = false;

  const auto hand = player.getHeldCards();
  if (hand.empty()) return nullptr;

  auto overlay = buildModalOverlay(
      {layout::dialog::modalWidth, layout::dialog::modalHeight * 0.55f});
  Panel* dialog = static_cast<Panel*>(overlay->getChild("dialog"));
  const float modalHeight = layout::dialog::modalHeight * 0.55f;
  const sf::Vector2f d = dialog->position();

  addTitleBand(*dialog, "BUANG KARTU", layout::dialog::modalWidth);

  const LabelStyle infoStyle(
      typography::dialogBody, palette::black, typography::regular,
      HorizontalAlign::Center, VerticalAlign::Top,
      {layout::dialog::padding * 0.4f, layout::dialog::padding * 0.3f}, false,
      typography::logBody);

  dialog->addChild(std::make_unique<Label>(
      "Tangan penuh. Pilih kartu yang dibuang:", font_,
      sf::Vector2f{d.x, d.y + layout::dialog::titleHeight +
                            layout::dialog::padding * 0.3f},
      sf::Vector2f{layout::dialog::modalWidth,
                   layout::dialog::buttonHeight * 0.7f},
      infoStyle));

  const float slotWidth =
      (layout::dialog::modalWidth - 2.0f * layout::dialog::padding -
       static_cast<float>(hand.size() - 1) * layout::dialog::rowGap) /
      static_cast<float>(hand.size());
  const float slotY = layout::dialog::titleHeight +
                      layout::dialog::buttonHeight * 0.7f +
                      layout::dialog::padding;

  const ButtonStyle cardStyle(
      palette::darkGrey, palette::lightGrey, palette::darkGrey,
      component::button::disabled, palette::black, size::lineThickness,
      LabelStyle(
          typography::buttonSecondary, palette::white, typography::regular,
          HorizontalAlign::Center, VerticalAlign::Middle,
          {layout::dialog::padding * 0.3f, layout::dialog::padding * 0.2f},
          true, typography::logBody));

  for (size_t i = 0; i < hand.size(); ++i) {
    core::ActionCard* card = hand[i];
    const float x =
        layout::dialog::padding +
        static_cast<float>(i) * (slotWidth + layout::dialog::rowGap);

    dialog->addChild(std::make_unique<Button>(
        card->getDescription(), font_, sf::Vector2f{d.x + x, d.y + slotY},
        sf::Vector2f{slotWidth, modalHeight - slotY - layout::dialog::padding},
        cardStyle, [&selected, &done, card]() {
          selected = card;
          done = true;
        }));
  }

  runModalLoop(*overlay, [&done]() { return done; });
  return selected;
}

}  // namespace ui

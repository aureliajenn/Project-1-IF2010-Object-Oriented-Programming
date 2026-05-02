#pragma once

#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Vector2.hpp>
namespace ui::size {

const float multiplier = 120; /**< Choose 120 for FHD, 80 for HD */
const float width = 16 * multiplier;
const float height = 9 * multiplier;
const float sideWidth = 3.5f * multiplier;
const float defaultMargin = 0.25 * multiplier;

const float playerCardWidth = 3 * multiplier;
const float playerCardHeight = 2 * multiplier;
const float playerCardLogo = 0.75 * multiplier;

const float boardSize = height;
const float lineThickness = 0.025 * multiplier;

const float boardCardWidth = 1 * multiplier;
const float boardCardHeight = 1.5 * multiplier;
const float middleCircleRadius = 1 * multiplier;

const float buttonPanelWidth = 3 * multiplier;
const float buttonPanelHeight = 1.5 * multiplier;
const float textBoxHeight = 0.5 * multiplier;

}  // namespace ui::size

namespace ui::font {

inline constexpr const char* primaryFamily =
    "assets/fonts/ITCKabelStdMedium.ttf";
inline constexpr const char* secondaryFamily =
    "assets/fonts/Helvetica-Condensed.ttf";
}  // namespace ui::font

namespace ui::typography {

const float scale = size::multiplier / 80.0f;

const unsigned int title = static_cast<unsigned int>(24.0f * scale);
const unsigned int sectionTitle = static_cast<unsigned int>(18.0f * scale);
const unsigned int buttonPrimary = static_cast<unsigned int>(14.0f * scale);
const unsigned int buttonSecondary = static_cast<unsigned int>(12.0f * scale);
const unsigned int infoTitle = static_cast<unsigned int>(13.0f * scale);
const unsigned int infoBody = static_cast<unsigned int>(12.0f * scale);
const unsigned int logTitle = static_cast<unsigned int>(12.0f * scale);
const unsigned int logBody = static_cast<unsigned int>(11.0f * scale);

const unsigned int playerCardTitle = static_cast<unsigned int>(18.0f * scale);
const unsigned int playerCardBody = static_cast<unsigned int>(13.0f * scale);
const unsigned int boardInfo = static_cast<unsigned int>(12.0f * scale);
const unsigned int dialogTitle = static_cast<unsigned int>(22.0f * scale);
const unsigned int dialogBody = static_cast<unsigned int>(14.0f * scale);

const unsigned int tileTopText = static_cast<unsigned int>(12.0f * scale);
const unsigned int tileBottomText = static_cast<unsigned int>(10.0f * scale);
const unsigned int tileMinFont = static_cast<unsigned int>(2.0f * scale);

const sf::Uint32 titleStyle = sf::Text::Bold;
const sf::Uint32 sectionStyle = sf::Text::Bold;
const sf::Uint32 buttonStyle = sf::Text::Bold;
const sf::Uint32 infoTitleStyle = sf::Text::Bold;
const sf::Uint32 infoBodyStyle = sf::Text::Regular;
const sf::Uint32 logStyle = sf::Text::Regular;

const sf::Uint32 regular = sf::Text::Regular;

}  // namespace ui::typography

namespace ui::layout::actionPanel {

const float outerPadding = 0.1f * size::multiplier;
const float sectionGap = 0.08f * size::multiplier;
const float rowGap = 0.05f * size::multiplier;
const float innerPadding = 0.08f * size::multiplier;

const float titleHeight = 0.42f * size::multiplier;
const float topActionHeight = 0.34f * size::multiplier;
const float tileInfoHeight = 0.72f * size::multiplier;
const float tileActionHeight = 0.30f * size::multiplier;
const float currentPlayerPanelHeight = 0.72f * size::multiplier;
const float logHeaderHeight = 0.33f * size::multiplier;
const float logBodyHeight =
    4 * size::multiplier - currentPlayerPanelHeight - sectionGap;
const float gameOptionHeight = 0.36f * size::multiplier;

const float headerButtonWidth = 0.95f * size::multiplier;
const float borderThickness = 0.02f * size::multiplier;
const float textPaddingX = 0.10f * size::multiplier;
const float textPaddingY = 0.06f * size::multiplier;

}  // namespace ui::layout::actionPanel

namespace ui::layout::playerCard {

const float padding = 0.05f * size::playerCardWidth;
const float headerRatio = 0.45f;
const float propertyRatio = 0.55f;
const float dividerThickness = 0.015f * size::playerCardHeight;
const float avatarSize = 0.35f * size::playerCardHeight;
const float turnBoxWidthRatio = 0.28f;
const float propertyGap = 0.02f * size::playerCardHeight;
const float propertyIconHeight = 0.08f * size::playerCardHeight;
const float propertyIconHeightRatio = 0.35f;
const float propertyIconHeightRatioMax = 0.45f;
const int propertyColumns = 5;
const int maxPropertySlots = 10;

const float verticalSpacing = 0.8f * size::defaultMargin;

}  // namespace ui::layout::playerCard

namespace ui::layout::streetTilePanel {
const float textPaddingX = 0.08f * size::multiplier;
const float textPaddingY = 0.05f * size::multiplier;
const float borderThickness = 0.025f * size::multiplier;
const float topTextOffsetRatio = 0.20f;
const float bottomTextOffsetRatio = 0.60f;

}  // namespace ui::layout::streetTilePanel

namespace ui::layout::actionTilePanel {
const float textPaddingX = 0.08f * size::multiplier;
const float textPaddingY = 0.05f * size::multiplier;
const float borderThickness = 0.025f * size::multiplier;
const float textHeightRatio = 0.25f;
const float logoHeightRatio = 0.50f;
const float logoWidthRatio = 0.80f;
const float logoWidthOffset = 0.10f;
const float bottomTextOffsetRatio = 0.75f;

}  // namespace ui::layout::actionTilePanel

namespace ui::layout::cornerTilePanel {
const float textPaddingX = 0.08f * size::multiplier;
const float textPaddingY = 0.05f * size::multiplier;
const float borderThickness = 0.025f * size::multiplier;
const float logoSizeRatio = 0.62f;
const float diagonalInsetRatio = 0.06f;
const float nonJailTextWidthRatio = 0.56f;
const float nonJailTextHeightRatio = 0.28f;
const float jailTextBandRatio = 0.24f;

// Jail-specific ratios.
const float jailLogoSizeRatio = 1;
const float jailLogoInsetRatio = 0.04f;
const float jailVisitingOffsetXRatio = 0.52f;
const float jailVisitingOffsetYRatio = 0.68f;

}  // namespace ui::layout::cornerTilePanel

namespace ui::layout::tileOverlay {
const float paddingRatio = 0.08f;
const float tokenSizeRatio = 0.20f;
const float houseSizeRatio = 0.16f;
const float hotelSizeRatio = 0.20f;

}  // namespace ui::layout::tileOverlay

namespace ui::layout::dialog {

const float modalWidth = 4.8f * size::multiplier;
const float modalHeight = 5.0f * size::multiplier;
const float padding = 0.25f * size::multiplier;
const float titleHeight = 0.55f * size::multiplier;
const float buttonHeight = 0.45f * size::multiplier;
const float rowGap = 0.12f * size::multiplier;

const float deedWidth = 2.8f * size::multiplier;
const float deedHeight = 4.8f * size::multiplier;
const float deedBandHeight = 0.9f * size::multiplier;
const float deedRowHeight =
    buttonHeight * 0.7f;  // height of each data row in deed

// Auction dialog (taller to fit player table)
const float auctionModalWidth = modalWidth;
const float auctionModalHeight = 6.5f * size::multiplier;
const float auctionPlayerRowHeight = 0.32f * size::multiplier;

}  // namespace ui::layout::dialog
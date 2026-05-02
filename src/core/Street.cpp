#include <algorithm>

#include "core/GameException.hpp"
#include "core/Property.hpp"
#include "core/Tiles.hpp"

namespace core {

Street::Street(const std::string& initial, const std::string& name, int price,
               int mortgageValue, ColorGroup colorGroup,
               std::vector<int> rentValues, int houseCost)
    : Property(initial, name, price, mortgageValue),
      colorGroup_(colorGroup),
      houseCount_(0),
      rentValues_(std::move(rentValues)),
      houseCost_(houseCost) {
  if (rentValues_.size() != 6)
    throw InvalidConfigException("rentValues untuk '" + getName() + "'",
                                 "tepat 6 elemen (level 0-5)");
}

int Street::calculateRent([[maybe_unused]] int diceRoll,
                          [[maybe_unused]] int ownedSameType,
                          bool hasMonopoly) const {
  if (isMortgagedStatus()) return 0;

  int rent;
  if (houseCount_ >= 5) {
    rent = rentValues_[5];
  } else if (houseCount_ > 0) {
    rent = rentValues_[houseCount_];
  } else if (hasMonopoly) {
    rent = rentValues_[0] * 2;
  } else {
    rent = rentValues_[0];
  }

  return rent * getFestMultiplier();
}

PropertyTileType Street::getType() const { return PropertyTileType::STREET; }

void Street::build() {
  if (houseCount_ >= 5)
    throw InvalidMoveException("Petak '" + getName() +
                               "' sudah memiliki hotel");

  ++houseCount_;
}

void Street::demolish(int n) {
  if (n <= 0) return;
  int toRemove = std::min(n, houseCount_);
  houseCount_ -= toRemove;
}

void Street::setLevel(int level) {
  if (level < 0 || level > 5)
    throw InvalidConfigException("Street level", "0-4 (rumah) atau 5 (hotel)");
  houseCount_ = level;
}

bool Street::canBuild(bool hasMonopoly) const {
  return hasMonopoly && houseCount_ < 5;
}

ColorGroup Street::getColorGroup() const { return colorGroup_; }
int Street::getHouseCount() const { return houseCount_; }
int Street::getHouseCost() const { return houseCost_; }

}  // namespace core

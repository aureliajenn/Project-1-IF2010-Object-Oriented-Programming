#pragma once

#include <map>
#include <string>
#include <vector>

#include "core/player/Player.hpp"

namespace core {
class Player;
}
namespace core {

enum class PropertyTileType : int;

enum class ColorGroup {
  BROWN,
  LIGHT_BLUE,
  PINK,
  ORANGE,
  RED,
  YELLOW,
  GREEN,
  DARK_BLUE,
  GREY,
  PURPLE,
  LIGHT_GREEN,
  LAVENDER,
  WHITE,
  BLACK,
  DEFAULT
};

class Property {
 protected:
  std::string initial_;
  std::string name_;
  Player* owner_;
  bool isMortgaged_;
  int price_;
  int mortgageValue_;
  int festMultiplier_;
  int festDuration_;

 public:
  Property();
  Property(const std::string& initial, const std::string& name, int price,
           int mortgageValue);

  virtual int calculateRent(int diceRoll, int ownedSameType,
                            bool hasMonopoly) const = 0;
  virtual PropertyTileType getType() const = 0;
  void mortgage();
  void unmortgage();
  void setOwner(Player* p);
  Player* getOwner() const;
  bool isOwned() const;
  bool isMortgagedStatus() const;
  const std::string& getInitial() const;
  const std::string& getName() const;
  int getPrice() const;
  int getMortgageValue() const;
  void applyFestival();
  void tickFestival();
  int getFestMultiplier() const;
  int getFestDuration() const;
  void setFestivalState(int mult, int dur);

  virtual ~Property() = default;
};
class Street : public Property {
 private:
  ColorGroup colorGroup_;
  int houseCount_;
  std::vector<int> rentValues_;
  int houseCost_;

 public:
  Street(const std::string& initial, const std::string& name, int price,
         int mortgageValue, ColorGroup colorGroup, std::vector<int> rentValues,
         int houseCost);
  int calculateRent(int diceRoll, int ownedSameType,
                    bool hasMonopoly) const override;
  PropertyTileType getType() const override;

  void build();
  void demolish(int n);

  void setLevel(int level);

  bool canBuild(bool hasMonopoly) const;

  ColorGroup getColorGroup() const;
  int getHouseCount() const;
  int getHouseCost() const;
};

class Railroad : public Property {
 private:
  int baseFare_;
  static std::map<int, int> rentTable_;

 public:
  Railroad(const std::string& initial, const std::string& name,
           int mortgageValue, int baseFare);
  static void setRentTable(const std::map<int, int>& table);
  int calculateRent(int diceRoll, int ownedSameType,
                    bool hasMonopoly) const override;
  PropertyTileType getType() const override;
  int getBaseFare() const;
};

class Utility : public Property {
 private:
  static std::map<int, int> multiplierTable_;  // jmlh utility -> faktor pengali
 public:
  Utility(const std::string& initial, const std::string& name,
          int mortgageValue);
  static void setMultiplierTabel(const std::map<int, int>& table);
  int calculateRent(int diceRoll, int ownedSameType,
                    bool hasMonopoly) const override;
  PropertyTileType getType() const override;
  int getCurrentMultiplier(int ownedUtilities) const;
};

}  // namespace core
#include "logic/GameLoader.hpp"

#include <memory>

#include "core/Property.hpp"
#include "core/Tiles.hpp"
#include "core/card/Card.hpp"
#include "core/card/CardDeck.hpp"
#include "core/card/DemolitionCard.hpp"
#include "core/card/DiscountCard.hpp"
#include "core/card/LassoCard.hpp"
#include "core/card/MoveCard.hpp"
#include "core/card/ShieldCard.hpp"
#include "core/card/TeleportCard.hpp"
#include "core/player/Player.hpp"
#include "data/TransactionLogger.hpp"
#include "logic/Board.hpp"
#include "logic/Game.hpp"

namespace logic {

static std::unique_ptr<core::ActionCard> buildCardFromDTO(
    const data::HeldCardDTO& dto) {
  if (dto.cardType == "MoveCard") {
    int steps = (dto.value > 0) ? dto.value : 1;
    return core::MoveCard::make(steps,
                                "Maju " + std::to_string(steps) + " petak.");
  }
  if (dto.cardType == "ShieldCard") {
    return core::ShieldCard::make(
        "Kebal tagihan atau sanksi selama 1 giliran.");
  }
  if (dto.cardType == "DiscountCard") {
    // value disimpan sebagai persentase bulat (misal 30 = 30%)
    float rate =
        (dto.value > 0) ? static_cast<float>(dto.value) / 100.0f : 0.10f;
    return std::unique_ptr<core::ActionCard>(
        new core::DiscountCard(rate, "Diskon pembelian properti."));
  }
  if (dto.cardType == "TeleportCard") {
    return core::TeleportCard::make(0, "Pindah ke petak manapun.");
  }
  if (dto.cardType == "LassoCard") {
    return core::LassoCard::make("Tarik lawan ke posisimu.");
  }
  if (dto.cardType == "DemolitionCard") {
    return core::DemolitionCard::make("Hancurkan bangunan lawan.");
  }
  // Fallback: jenis tidak dikenal, kembalikan nullptr (diabaikan oleh caller)
  return nullptr;
}

void GameLoader::applyDTO(const data::GameStateDTO& dto, Game& game,
                          const std::string& configPath) {
  // Step 1: rebuild board dari config sesuai boardSize yang tersimpan di save
  game.initialize(dto.boardSize, configPath);

  // Step 2-5: restore runtime state
  restoreGameMeta(dto, game);
  restorePlayers(dto, game);
  restoreProperties(dto, game);
  restoreDeck(dto, game);
}

void GameLoader::restoreGameMeta(const data::GameStateDTO& dto, Game& game) {
  game.setTurnCount(dto.turnCount);
  game.setMaxTurn(dto.maxTurn);
  game.setTurnOrder(dto.turnOrder);

  int idx = 0;
  for (int i = 0; i < static_cast<int>(dto.turnOrder.size()); ++i) {
    if (dto.turnOrder[i] == dto.activePlayerName) {
      idx = i;
      break;
    }
  }
  game.setCurrentPlayerIdx(idx);
  data::TransactionLogger::get().restore(dto.log);
}

void GameLoader::restorePlayers(const data::GameStateDTO& dto, Game& game) {
  Board& board = game.getBoard();

  for (const auto& pDTO : dto.players) {
    core::Player* player = game.getPlayerByName(pDTO.name);
    if (!player) continue;

    // Balance, setBalance dipakai agar tidak menambah ke nilai default
    player->setBalance(pDTO.balance);

    // Position, resolve dari code tile ke 0-indexed board index
    core::Tile* tile = board.getTileByCode(pDTO.positionCode);
    if (tile) player->setPosition(tile->getPosition());

    // Status jail / bankrupt
    if (pDTO.isBankrupt) {
      player->declareBankrupt();
    } else if (pDTO.jailTurns > 0) {
      player->goToJail();
      for (int i = 0; i < pDTO.jailTurns; ++i) player->incrementJailTurns();
    }

    // Kartu tangan, direstorasi AKURAT dari HeldCardDTO
    for (const auto& cardDTO : pDTO.heldCards) {
      auto card = buildCardFromDTO(cardDTO);
      if (card) {
        player->addCard(std::move(card));
      }
    }
  }
}

void GameLoader::restoreProperties(const data::GameStateDTO& dto, Game& game) {
  Board& board = game.getBoard();

  for (const auto& propDTO : dto.properties) {
    const auto* dtoPtr = propDTO.get();
    if (!dtoPtr) continue;

    core::Tile* tile = board.getTileByCode(dtoPtr->code);
    if (!tile) continue;

    if (tile->getType() != core::TileType::PROPERTY) continue;
    auto* propertyTile = static_cast<core::PropertyTile*>(tile);
    core::Property& prop = propertyTile->getProperty();

    // 1. Set owner DULU, mortgage() butuh isOwned() == true
    if (!dtoPtr->ownerName.empty()) {
      core::Player* owner = game.getPlayerByName(dtoPtr->ownerName);
      if (owner) {
        prop.setOwner(owner);
        owner->addProperty(prop);
      }
    }

    // 2. Mortgage status
    if (dtoPtr->isMortgaged && prop.isOwned()) prop.mortgage();

    // 3. Street-specific: building level + festival
    if (dtoPtr->getType() == "street" &&
        prop.getType() == core::PropertyTileType::STREET) {
      const auto* sDTO = static_cast<const data::StreetPropertyDTO*>(dtoPtr);
      auto* street = static_cast<core::Street*>(&prop);
      street->setLevel(sDTO->level);
      if (sDTO->festMult != 1 || sDTO->festDur != 0)
        prop.setFestivalState(sDTO->festMult, sDTO->festDur);
    }
  }
}

void GameLoader::restoreDeck(const data::GameStateDTO& dto, Game& game) {
  if (dto.skillDeckOrder.empty()) return;

  std::vector<std::unique_ptr<core::ActionCard>> newDeckCards;
  newDeckCards.reserve(dto.skillDeckOrder.size());

  for (const auto& cardType : dto.skillDeckOrder) {
    data::HeldCardDTO dummy;
    dummy.cardType = cardType;
    dummy.value = 0;  // random akan di-generate oleh factory

    // Untuk MoveCard dan DiscountCard, nilai di deck di-random ulang
    auto card = buildCardFromDTO(dummy);
    if (card) newDeckCards.push_back(std::move(card));
  }

  // Ganti isi skill deck dengan urutan yang direstorasi (tanpa shuffle ulang)
  game.getSkillDeck() =
      core::CardDeck<core::ActionCard>(std::move(newDeckCards));
}

data::GameStateDTO GameLoader::toDTO(Game& game) {
  data::GameStateDTO dto;
  dto.boardSize = game.getBoardSize();
  dto.turnCount = game.getTurnCount();
  dto.maxTurn = game.getMaxTurn();

  const core::Player* currentPlayer = game.getCurrentPlayer();
  dto.activePlayerName = currentPlayer ? currentPlayer->getName() : "";
  dto.currentPlayerIdx = 0;

  // Players (in turnOrder)
  const std::vector<core::Player*>& players = game.getPlayers();
  for (int i = 0; i < static_cast<int>(players.size()); ++i) {
    core::Player* p = players[i];
    if (!p) continue;
    dto.turnOrder.push_back(p->getName());

    data::PlayerDTO pDTO;
    pDTO.name = p->getName();
    pDTO.balance = p->getBalance();
    pDTO.jailTurns = p->getJailTurns();
    pDTO.isBankrupt = p->isBankrupted();
    pDTO.isComputer = !p->isHuman();

    // positionCode: tile at player's position
    core::Tile* posTile = game.getBoard().getTile(p->getPosition());
    pDTO.positionCode = posTile ? posTile->getInitial() : "GO";

    // held cards
    for (core::ActionCard* card : p->getHeldCards()) {
      if (!card) continue;
      data::HeldCardDTO cardDTO;
      // getCardType() returns "Move", "Shield", etc. — append "Card" to match
      // the token format expected by SaveLoadManager
      const std::string t = card->getCardType();
      cardDTO.cardType = t + "Card";
      cardDTO.value = 0;
      pDTO.heldCards.push_back(cardDTO);
    }

    if (p->getName() == dto.activePlayerName) {
      dto.currentPlayerIdx = i;
    }

    dto.players.push_back(std::move(pDTO));
  }

  // Properties
  const int tileCount = game.getBoard().getTileCount();
  for (int i = 0; i < tileCount; ++i) {
    core::Tile* tile = game.getBoard().getTile(i);
    if (!tile || tile->getType() != core::TileType::PROPERTY) continue;
    auto* propTile = static_cast<core::PropertyTile*>(tile);
    const core::Property& prop = propTile->getProperty();

    std::unique_ptr<data::PropertyDTO> propDTO;
    if (prop.getType() == core::PropertyTileType::STREET) {
      const auto& street = static_cast<const core::Street&>(prop);
      auto sp = std::make_unique<data::StreetPropertyDTO>();
      sp->level = street.getHouseCount();
      sp->festMult = prop.getFestMultiplier();
      sp->festDur = prop.getFestDuration();
      propDTO = std::move(sp);
    } else if (prop.getType() == core::PropertyTileType::RAILROAD) {
      propDTO = std::make_unique<data::RailroadPropertyDTO>();
    } else {
      propDTO = std::make_unique<data::UtilityPropertyDTO>();
    }

    propDTO->code = prop.getInitial();
    propDTO->id = i;
    propDTO->ownerName = prop.getOwner() ? prop.getOwner()->getName() : "";
    propDTO->isMortgaged = prop.isMortgagedStatus();

    dto.properties.push_back(std::move(propDTO));
  }

  // Log
  dto.log = data::TransactionLogger::get().getEntries();

  return dto;
}
}  // namespace logic

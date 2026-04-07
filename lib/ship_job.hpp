#include <iostream>
#include <string>
#include <cstdint>
#include <cstring>
#include <map>

uint8_t GenerateInfoBit(char direction, uint8_t num_of_decks);

namespace {
  int8_t kNumOfBytesForShip = 17;
  const uint8_t kNumOfBytesFor64Bites = 8;
  const uint8_t kNumOfBytesFor8Bites = 1;
  const uint8_t kDeckHit [4] = {8, 16, 32, 64};
  const uint8_t kShipKillBit = 128;
  const char* kShipKilled = "kill";
  const char* kShipHitted = "hit";
  const char* kShipMissed = "miss";
};

class Game;

struct ShipContainer {
  public:
  virtual ~ShipContainer() = default;
  
  friend void DumpFile(ShipContainer& current_ships, std::fstream& file, uint64_t height, uint64_t width);
  friend std::pair<uint64_t, uint64_t> LoadFile(ShipContainer& current_ships, std::fstream& file, bool& flag);
  friend void GenerateShipPlacement(Game& curr_game, ShipContainer& current_ships);
  uint64_t GetNumOfKilled();
  uint64_t size() {
    return ship_coordinates.size();
  }
  std::pair<uint64_t, uint64_t> GetCords() {
    return (ship_coordinates.begin())->first;
  }

  uint8_t CheckShipInfo(uint8_t delta_x, uint8_t delta_y, uint8_t& info, std::string& result);
  uint64_t MinusForUint(uint64_t x);
  bool CheckKill(uint8_t ship_info, std::string& result);
  std::string CheckHit(std::pair<uint64_t, uint64_t>& cords);
  void AddShip(uint64_t x, uint64_t y, uint8_t info);
  void Clear();

  private:
  uint64_t num_of_killed = 0;
  std::map<std::pair<uint64_t, uint64_t>, uint8_t> ship_coordinates;
};
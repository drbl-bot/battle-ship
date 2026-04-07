#include "ship_job.hpp"
#include <cstdint>

uint64_t ShipContainer::GetNumOfKilled() {
  return num_of_killed;
}

uint64_t ShipContainer::MinusForUint(uint64_t x) {
  return ((x > 4) ? x - 4 : 0);
}

uint8_t GenerateInfoBit(char direction, uint8_t num_of_decks) {
  uint8_t result = 0;
  result |= (num_of_decks);
  if (direction == 'v') 
    result |= 4;
  
  return result;
}

bool ShipContainer::CheckKill (uint8_t ship_info, std::string& result) {
  uint8_t len = 1 + (ship_info & 3);
  
  for (uint8_t i = 0; i < len; ++i) {
    if ((ship_info & kDeckHit[i]) == 0) {
      result = kShipHitted;
      return 0;
    }
  }

  result = kShipKilled;
  return 1;
}

void ShipContainer::AddShip(uint64_t x, uint64_t y, uint8_t info) {
  ship_coordinates.insert({{x, y}, info});
}

uint8_t ShipContainer::CheckShipInfo(uint8_t delta_x, uint8_t delta_y, uint8_t& info, std::string& result) {
  
  if ((info & 3) >= delta_x) {
    info |= kDeckHit[delta_x];
    if (CheckKill(info, result)) 
      ++num_of_killed;
    return 1;
  }
    
  if ((info & 3) >= delta_y) {
    info |= kDeckHit[delta_y];
    if (CheckKill(info, result)) 
      ++num_of_killed;
    return 1;
  }
  
  return 0;
}

std::string ShipContainer::CheckHit(std::pair<uint64_t, uint64_t>& cords) {
  std::string result = kShipMissed;
  
  for(uint8_t i = 0; i < 4; ++i) {
    if (ship_coordinates.find({cords.first, cords.second - i}) != ship_coordinates.end()) {
      CheckShipInfo(0, i, ship_coordinates[{cords.first, cords.second - i}], result);
    }
    
    if (cords.second <= i)
      break;
  }

  if (result != "")
    return result;

  for(uint8_t i = 0; i < 4; ++i) {
    if (ship_coordinates.find({cords.first - i, cords.second}) != ship_coordinates.end()) {
      CheckShipInfo(i, 0, ship_coordinates[{cords.first - i, cords.second}], result);
    }
    
    if (cords.first < i)
      break;
  }

  return result;
}


void ShipContainer::Clear() {
  ship_coordinates.clear();
  num_of_killed = 0;
}
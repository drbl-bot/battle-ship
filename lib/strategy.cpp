#include "strategy.hpp"

uint64_t StrategyBase::GetNumOfKilled() {
  return num_of_killed;
}

void StrategyBase::SetSize(uint64_t field_width, uint64_t field_height) {
  width = field_width;
  height = field_height;
}

void OrderStrategy::RegistrateShot(char result) { 
  if (result == 'k') {
    ++num_of_killed;
  }
}

std::pair<uint32_t, uint32_t> OrderStrategy::GetShot()  {
  if (y < height) {
    std::pair<uint64_t, uint64_t> result = {x++, y};

    if (x == width) {
      x = 0;
      ++y;
    }

    return result;
  }

  return {0, 0};
}

void CustomStrategy::RegistrateShot(char result) { 
  if (result == 'k') {
    ++num_of_killed;
  }
}

std::pair<uint32_t, uint32_t> CustomStrategy::GetShot()  {
  if (x < width) {
    std::pair<uint64_t, uint64_t> result = {x, y++};

    if (y == height) {
      y = 0;
      ++x;
    }

    return result;
  }

  return {0, 0};
}

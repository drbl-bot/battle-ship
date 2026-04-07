#include "file_job.hpp"

std::vector<std::string> SplitString(const std::string& str) {
	std::vector<std::string> result;
	uint32_t prev = 0;
	for (uint32_t i = 0; i < str.size() + 1; ++i) {
		if ((str[i] == ' ') || (str[i] == '\0')) {
			result.push_back(str.substr(prev, i - prev));
      prev = i + 1;
    }
	}

	return result;
}

void AddShipsFromFile(ShipContainer& current_ships, std::fstream& file, bool& flag) {
  std::string str;
  while (std::getline(file, str)) {
    std::vector<std::string> parsed_str = SplitString(str);
    if (parsed_str.size() != 4) {
      flag = 0;
      return;
    }

    uint64_t x, y;
    char direction;
    uint8_t num_of_decks;
    if (*std::from_chars(parsed_str[0].data(), parsed_str[0].data() + parsed_str[0].size(), num_of_decks).ptr != '\0') {
      flag = 0;
      return;
    }
    direction = parsed_str[1][0];
    if (*std::from_chars(parsed_str[2].data(), parsed_str[2].data() + parsed_str[2].size(), x).ptr != '\0') {
      flag = 0;
      return;
    }
    if (*std::from_chars(parsed_str[3].data(), parsed_str[3].data() + parsed_str[3].size(), y).ptr != '\0') {
      flag = 0;
      return;
    }

    current_ships.AddShip(x, y, GenerateInfoBit(direction, num_of_decks));
  }
}

std::pair<uint64_t, uint64_t> LoadFile(ShipContainer& current_ships, std::fstream& file, bool& flag) {
  uint64_t x, y;
  std::string str;
  std::getline(file, str);
  std::vector<std::string> parsed_str = SplitString(str);
  if (*std::from_chars(parsed_str[0].data(), parsed_str[0].data() + parsed_str[0].size(), x).ptr != '\0') {
    flag = 0;
    return {0, 0};
  }

  if (*std::from_chars(parsed_str[1].data(), parsed_str[1].data() + parsed_str[1].size(), x).ptr != '\0') {
    flag = 0;
    return {0, 0};
  }
  
  AddShipsFromFile(current_ships, file, flag);
  if (!flag) {
    current_ships.ship_coordinates.clear();
  }

  return {x, y};
}

void DumpFile(ShipContainer& current_ships, std::fstream& file, uint64_t height, uint64_t width) {
  std::string wait = std::to_string(width);
  file.write(wait.c_str(), wait.size());
  file.write(" ", 1);
  wait = std::to_string(height);
  file.write(wait.c_str(), wait.size());
  file.write("\n", 1);
  
  for (auto i: current_ships.ship_coordinates) {
    std::pair<uint64_t, uint64_t> curr_cords = i.first;
    uint8_t info = i.second;
    wait = std::to_string((info & 3) + 1);
    file.write(wait.c_str(), wait.size());
    file.write(" ", 1);
    wait = (info & 4)? "v" : "h";
    file.write(wait.c_str(), wait.size());
    file.write(" ", 1);
    wait = std::to_string(curr_cords.first);
    file.write(wait.c_str(), wait.size());
    file.write(" ", 1);
    wait = std::to_string(curr_cords.second);
    file.write(wait.c_str(), wait.size());
    file.write("\n", 1);
  }
}
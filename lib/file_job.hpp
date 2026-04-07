#include <iostream>
#include <string>
#include <charconv>
#include <vector>
#include <cstdint>
#include <fstream>
#include "ship_job.hpp"

void DumpFile(ShipContainer& current_ships, std::fstream& file, uint64_t height, uint64_t width);
void AddShipsFromFile(ShipContainer& current_ships, std::fstream& file, bool& flag);
std::pair<uint64_t, uint64_t> LoadFile(ShipContainer& current_ships, std::fstream& file, bool& flag);
std::vector<std::string> SplitString(const std::string& str);
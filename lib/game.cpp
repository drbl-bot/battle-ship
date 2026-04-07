#include "game.hpp"

namespace {
  const char* kAnsOk = "ok\n";
  const char* kAnsFailed = "failed\n";

  std::map<std::string, std::shared_ptr<FuncBase>> all_commands = {
    {"ping", std::shared_ptr<FuncBase> {new FuncPing}},
    {"exit", std::shared_ptr<FuncBase> {new FuncExit}},
    {"create", std::shared_ptr<FuncBase> {new FuncCreate}}, 
    {"start", std::shared_ptr<FuncBase> {new FuncStart}}, 
    {"stop", std::shared_ptr<FuncBase> {new FuncStop}},
    {"set_width", std::shared_ptr<FuncBase> {new FuncSetWidth}},
    {"get_width", std::shared_ptr<FuncBase> {new FuncGetWidth}},
    {"set_height", std::shared_ptr<FuncBase> {new FuncSetHeight}},
    {"get_height", std::shared_ptr<FuncBase> {new FuncGetHeight}},
    {"set_count", std::shared_ptr<FuncBase> {new FuncSetCount}},
    {"get_count", std::shared_ptr<FuncBase> {new FuncGetCount}},
    {"set_strategy", std::shared_ptr<FuncBase> {new FuncSetStrategy}},
    {"shot", std::shared_ptr<FuncBase> {new FuncShot}},
    {"set_result", std::shared_ptr<FuncBase> {new FuncSetResult}}, 
    {"finished", std::shared_ptr<FuncBase> {new FuncFinished}},
    {"lose", std::shared_ptr<FuncBase> {new FuncLose}},
    {"win", std::shared_ptr<FuncBase> {new FuncWin}},
    {"load", std::shared_ptr<FuncBase> {new FuncLoad}}, 
    {"dump", std::shared_ptr<FuncBase> {new FuncDump}}
  };
  
} // namespace

uint8_t Substruction(uint64_t x, uint64_t y) {
  if (x < y) {
    return 0;
  } else if (x - y < 4) {
    return x - y;
  } else {
    return 4;
  }
}

void GenerateShipPlacement(Game& curr_game, ShipContainer& ship_container) {
  uint64_t x = 0;
  uint64_t y = 0;
  uint64_t* ships = new uint64_t [4] {0};
  for (int8_t i = 1; i < 5; ++i) {
    ships[i - 1] = curr_game.GetShip(i);
  }

  while (x < curr_game.GetWidth()) {
    if (Substruction(curr_game.GetHeight(), y) == 0) {
      x += 2;
      y = 0;
      if (x >= curr_game.GetWidth())
        break;
    }
    
    for (int8_t i = Substruction(curr_game.GetHeight(), y); i > 0; --i) {
      if (ships[i - 1]) {
        curr_game.GetContainerReference().AddShip(x, y, GenerateInfoBit('v', i - 1));
        y += i + 1;
        if (y >= curr_game.GetHeight()) 
          break;
      }
    }
  } 

  delete[] ships;
}


Game::~Game() {
  delete strategy;
}

void Game::SetHeight(uint64_t value) {
  this->height = value;
}

uint64_t Game::GetStrategyNumOfKilled() {
  return strategy->GetNumOfKilled();
}

uint64_t Game::GetHeight() {
  return this->height;
}

void Game::SetWidth(uint64_t value) {
  this->width = value;
}

uint64_t Game::GetWidth() {
  return this->width;
}

void Game::Clear() {  
  this->conatainer.Clear();
  this->info_byte = 0;
  this->width = 0;
  this->height = 0;
  for(uint64_t* i = this->ships; *i != '\0'; ++i) {
    *i = 0;
  }
}

void Game::SetInfo(uint8_t value) {
  this->info_byte = value;
}

uint8_t Game::GetInfo() {
  return this->info_byte;
}

void Game::SetShip(uint32_t index, uint64_t value) {
  this->ships[index - 1] = value;
}

uint64_t Game::GetShip(uint32_t index) {
  return this->ships[index - 1];
}

void Game::SetAbsolutShips(uint64_t value) {
  this->absolut_number_of_ships = value;
}
  
uint64_t Game::GetAbsolutShips() {
  return this->absolut_number_of_ships;
}

void Game::SetStrategy(StrategyBase* value) {
  this->strategy = value;
}

void Game::SetStrategySize(uint64_t width, uint64_t height) {
  this->strategy->SetSize(width, height);
}

std::string Game::CheckHit(std::pair<uint64_t, uint64_t>& value) {
  return this->conatainer.CheckHit(value);
}

std::pair<uint64_t,uint64_t> Game::GetShot() {
  return this->strategy->GetShot();
}

void Game::RegistrateShot(char value) {
  this->strategy->RegistrateShot(value);
}

ShipContainer& Game::GetContainerReference() {
  return this->conatainer;
}

void FuncPing::functional(Game&, std::vector<std::string>&) {
  std::cout << "pong\n";
}

void FuncExit::functional(Game&, std::vector<std::string>&) {
  std::cout << kAnsOk;
  exit(0);
}


void FuncCreate::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    std::cout << kAnsFailed;
    return;
  }

  curr_game.SetInfo(curr_game.GetInfo() | 128);
  if (str.back() == "master") {
    curr_game.SetHeight(3);
    curr_game.SetWidth(3);
    curr_game.SetAbsolutShips(4);
    curr_game.SetShip(1, 4);
    curr_game.SetStrategy(new OrderStrategy);
    curr_game.SetInfo(curr_game.GetInfo() | 16);
  } else if (str.back() == "slave") {
    curr_game.SetInfo(curr_game.GetInfo() | 64);
  } else {
    std::cout << kAnsFailed;
    curr_game.SetInfo(curr_game.GetInfo() ^ 128);
    return;
  }

  std::cout << kAnsOk;
}

void FuncStart::functional(Game& curr_game, std::vector<std::string>&) {
  if ((curr_game.GetInfo() & 128) && (curr_game.GetHeight() != 0) 
    && (curr_game.GetWidth() != 0) && (curr_game.GetInfo() & 16)) {
    curr_game.SetStrategySize(curr_game.GetWidth(), curr_game.GetHeight());

    GenerateShipPlacement(curr_game, curr_game.GetContainerReference());
    

    curr_game.SetInfo(curr_game.GetInfo() | 32);
    // for(uint32_t i = 0; i < curr_game.GetContainerReference().size(); ++i) {
    //   std::cout << curr_game.GetContainerReference().GetCords().first << ' ' << curr_game.GetContainerReference().GetCords().second;
    // }
    std::cout << kAnsOk;
  } else {
    std::cout << kAnsFailed;
  }
}

void FuncStop::functional(Game& curr_game, std::vector<std::string>&) {
  curr_game.Clear();
}

void FuncSetWidth::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    if (((curr_game.GetInfo() & 32)) || ((curr_game.GetInfo() & 64) == 0) || (curr_game.GetInfo() & 2)) {
      std::cout << kAnsFailed;
    } else {
      uint64_t curr_value = 0;
      if (*std::from_chars(str.back().data(), str.back().data() + str.back().size(), curr_value).ptr != '\0') {
        std::cout << kAnsFailed;
        return;
      }

      curr_game.SetWidth(curr_value);
      std::cout << kAnsOk;
    }
  } else {
    std::cout << kAnsFailed;
  }
}

void FuncGetWidth::functional(Game& curr_game, std::vector<std::string>&) {
  std::cout << curr_game.GetWidth() << '\n';
}

void FuncSetHeight::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    if (((curr_game.GetInfo() & 32)) || ((curr_game.GetInfo() & 64) == 0) || (curr_game.GetInfo() & 2)) {
      std::cout << kAnsFailed;
    } else {
      uint64_t curr_value = 0;
      if (*std::from_chars(str.back().data(), str.back().data() + str.back().size(), curr_value).ptr != '\0') {
        std::cout << kAnsFailed;
        return;
      }

      curr_game.SetHeight(curr_value);
      std::cout << kAnsOk;
    }
  } else {
    std::cout << "n";
    std::cout << kAnsFailed;
  }
}

void FuncGetHeight::functional(Game& curr_game, std::vector<std::string>&) {
  std::cout << curr_game.GetHeight() << '\n';
}

void FuncSetCount::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    if (((curr_game.GetInfo() & 32)) || ((curr_game.GetInfo() & 64) == 0) || (curr_game.GetInfo() & 2)) {
      std::cout << kAnsFailed;
    } else {
      curr_game.SetInfo(curr_game.GetInfo() | 16);
      uint8_t index = 0;
      if (*std::from_chars(str[2].data(), str[2].data() + str[2].size(), index).ptr != '\0') {
        std::cout << kAnsFailed;
        return;
      }
      uint64_t count = 0;
      if (*std::from_chars(str[3].data(), str[3].data() + str[3].size(), count).ptr != '\0') {
        std::cout << kAnsFailed;
        return;
      }

      curr_game.SetShip(index, count);
      curr_game.SetAbsolutShips(curr_game.GetAbsolutShips() + count);
      std::cout << kAnsOk;
    }
  } else {
    std::cout << kAnsFailed;
  }
}

void FuncGetCount::functional(Game& curr_game, std::vector<std::string>& str) {
  uint8_t index = 0;
  
  if (*std::from_chars(str.back().data(), str.back().data() + str.back().size(), index).ptr != '\0') {
    std::cout << kAnsFailed;
    return;
  }

  if ((index == 0) || (index > 4)) {
    std::cout << kAnsFailed;
    return;
  }

  std::cout << curr_game.GetShip(index) << '\n';
}

void FuncSetStrategy::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    if (((curr_game.GetInfo() & 32) == 0) || ((curr_game.GetInfo() & 64) == 0)) {
      if (*str.end() == "custom") {
        curr_game.SetStrategy(new CustomStrategy);
      } else if (*str.end() == "order") {
        curr_game.SetStrategy(new OrderStrategy);
      } else {
        std::cout <<kAnsFailed;
      }
    }
  } else {
    std::cout << kAnsFailed;
  }
}

void RecieveShot(Game& curr_game, std::vector<std::string>& str) {
  uint64_t x, y;
  if (*std::from_chars(str[1].data(), str[1].data() + str[1].size(), x).ptr != '\0') {
    std::cout << kAnsFailed;
    return;
  }

  if (*std::from_chars(str[2].data(), str[2].data() + str[2].size(), y).ptr != '\0') {
    std::cout << kAnsFailed;
    return;
  }
  
  std::pair<uint64_t, uint64_t> hitted_cords{x,y};
  std::string result;
  result = curr_game.CheckHit(hitted_cords);
  if (result == "miss")
    curr_game.SetInfo(curr_game.GetInfo() ^ 64);
  else if(result == "kill") 
    if(curr_game.GetContainerReference().GetNumOfKilled() == curr_game.GetAbsolutShips()) {
      if ((curr_game.GetInfo() & 8) == 0) {
        curr_game.SetInfo(curr_game.GetInfo() | 8);
      }
    }
  std::cout << result << '\n';
}

void MakeShot(Game& curr_game, std::vector<std::string>&) {
  if ((curr_game.GetInfo() & 1)) {
    std::cout << kAnsFailed;
    return;
  }

  curr_game.SetInfo(curr_game.GetInfo() | 1);
  std::pair<uint64_t, uint64_t> cords_of_shot = curr_game.GetShot();
  std::cout << cords_of_shot.first << ' ' << cords_of_shot.second <<'\n';
}

void FuncShot::functional(Game& curr_game, std::vector<std::string>& str) {
  if ((curr_game.GetInfo() & 32) && (curr_game.GetInfo() & 128)) {
    if ((curr_game.GetInfo() & 64) == 0) {
      RecieveShot(curr_game, str);
    } else {
      MakeShot(curr_game, str);
    }
  } else {
    std::cout << kAnsFailed;
  }
}

void FuncSetResult::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    if ((curr_game.GetInfo() & 1) == 0) {
      std::cout << kAnsFailed;
      return;
    }
    
    if ((curr_game.GetInfo() & 32) && (curr_game.GetInfo() & 64)) {
      curr_game.SetInfo(curr_game.GetInfo() ^ 1);
      if ((str.back() != "miss") && (str.back() != "hit") && (str.back() != "kill")) {
        std::cout << kAnsFailed;
        return;
      }

      curr_game.RegistrateShot((str.back())[0]);
      if (str.back() == "miss") {
        curr_game.SetInfo(curr_game.GetInfo() ^ 64);
      }
      if(curr_game.GetStrategyNumOfKilled() == curr_game.GetAbsolutShips()) {
        if ((curr_game.GetInfo() & 8) == 0) {
          curr_game.SetInfo(curr_game.GetInfo() | 12);
        }
      }

      std::cout << kAnsOk;
    } else {
      std::cout << kAnsFailed;
    }
  } else {
    std::cout << kAnsFailed;
  } 
}

void FuncFinished::functional(Game& curr_game, std::vector<std::string>&) {
  if (curr_game.GetInfo() & 128) {
    if (curr_game.GetInfo() & 8) {
      std::cout << "yes\n";
    } else {
      std::cout << "no\n";
    }
  } else {
    std::cout << kAnsFailed;
  }
}

void FuncLose::functional(Game& curr_game, std::vector<std::string>&) {
  if ((curr_game.GetInfo() & 128) && (curr_game.GetInfo() & 8)) {
    if ((curr_game.GetInfo() & 4) == 0) {
      std::cout << "yes\n";
    } else {
      std::cout << "no\n";
    }
  } else {
    std::cout << "no\n";
  }
}

void FuncWin::functional(Game& curr_game, std::vector<std::string>&) {
  if (curr_game.GetInfo() & 128) {
    if (curr_game.GetInfo() & 4) {
      std::cout << "yes\n";
    } else {
      std::cout << "no\n";
    }
  } else {
    std::cout << kAnsFailed;
  }
}

void FuncLoad::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    std::fstream file(str.back(), std::ios::in);
    if (!file.is_open()) {
      std::cerr << kAnsFailed;
    } else {
      bool flag = 1;
      std::pair<uint64_t, uint64_t> size = LoadFile(curr_game.GetContainerReference(), file, flag);
      curr_game.SetWidth(size.first);
      curr_game.SetHeight(size.second);
      if (!flag) {
        std::cout << kAnsFailed;
      } else {
        std::cout << kAnsOk;
      }
    }
  } else {
    std::cout << kAnsFailed;
  }
}

void FuncDump::functional(Game& curr_game, std::vector<std::string>& str) {
  if (curr_game.GetInfo() & 128) {
    if (curr_game.GetInfo() & 32) {
      std::fstream file(str.back(), std::ios::out | std::ios::trunc);
      if (!file.is_open()) {
        std::cout << kAnsFailed;
        return;
      }
      DumpFile(curr_game.GetContainerReference(), file, curr_game.GetHeight(), curr_game.GetWidth());
      std::cout << kAnsOk;
    }
  } else {
    std::cout << kAnsFailed;
  }
}


std::string GenerateCommand (std::vector<std::string>& strs) {
  if ((strs.size() == 0) || (strs.size() >= 5)) {
    return "Unknown";
  } else if (strs.size() >= 2) {
    if ((strs[0] == "create") || (strs[0] == "load") || (strs[0] == "dump")) {
      return strs[0];
    }
    if ((strs[1][0] >= '0') && (strs[1][0] <= '9')) {
      return strs[0];
    } else {
      return strs[0] + "_" + strs[1];
    }
  } else {
    return strs[0];
  }
}


void BattleShip() {
  Game current_game;

  while (true) {
    std::string str;
    std::getline(std::cin, str);
    std::vector<std::string> splitted_str = SplitString(str);
    std::string command = GenerateCommand(splitted_str);

    if (all_commands.find(command) != all_commands.end()) {
      std::cout << "--computer: ";
      all_commands.find(command)->second->functional(current_game, splitted_str);
    } else {
      std::cout << kAnsFailed;
    }
  }
}
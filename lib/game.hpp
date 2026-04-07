#include <memory>
#include <vector>
#include <charconv>
#include "strategy.hpp"
#include "file_job.hpp"


void BattleShip();
class Game;


struct FuncBase {
  virtual void functional(Game& curr_game, std::vector<std::string>& str) = 0;
  virtual ~FuncBase() = default;
};

struct FuncPing : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncExit : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncCreate : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncStart : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncStop : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncSetWidth : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncGetWidth : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncSetHeight : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncGetHeight : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncSetCount : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncGetCount : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncSetStrategy : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncShot : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncSetResult : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncFinished : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncLose : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncWin : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncLoad : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};

struct FuncDump : FuncBase {
  void functional(Game& curr_game, std::vector<std::string>& str) override;
};


class Game {
  public:
  Game() = default;
  ~Game();
  Game(Game& value) = delete;
  Game& operator=(Game& value) = delete;

  void SetHeight(uint64_t value);
  void SetWidth(uint64_t value);
  void SetInfo(uint8_t value);
  void SetShip(uint32_t index, uint64_t value);
  void SetAbsolutShips(uint64_t value);
  void SetStrategy(StrategyBase* value);
  void SetStrategySize(uint64_t width, uint64_t height);
  uint64_t GetHeight();
  uint64_t GetWidth();
  uint8_t GetInfo();
  uint64_t GetShip(uint32_t index);
  uint64_t GetAbsolutShips();
  ShipContainer& GetContainerReference();
  uint64_t GetStrategyNumOfKilled();

  void Clear();
  std::string CheckHit(std::pair<uint64_t, uint64_t>& value);
  std::pair<uint64_t, uint64_t> GetShot();
  void RegistrateShot(char value);

  private:
  uint64_t width;
  uint64_t height;
  uint8_t info_byte;
  uint64_t ships [4] = {0};
  uint64_t absolut_number_of_ships = 0;
  StrategyBase* strategy {new OrderStrategy};
  ShipContainer conatainer;
};
#include <iostream>
#include <cstdint>

namespace {
  const uint8_t kStrategyInfoBase = 1;
  const uint8_t kAimingBit = 4;
  const uint8_t kDirectionBit = 8;
  const uint8_t kFirstLogicalShotBit = 16;
}

struct StrategyBase {
  public:
  virtual ~StrategyBase() = default;
  
  uint64_t GetNumOfKilled();
  void SetSize(uint64_t field_width, uint64_t field_height);
  virtual std::pair<uint32_t, uint32_t> GetShot() = 0;
  virtual void RegistrateShot(char result) = 0;
  
  protected:
  uint64_t num_of_killed;
  uint64_t width;
  uint64_t height;
  uint64_t x = 0;
  uint64_t y = 0;
};

struct OrderStrategy : public StrategyBase {
  public:
  void RegistrateShot(char result) override;
  std::pair<uint32_t, uint32_t> GetShot() override;
  
  private:
};

struct CustomStrategy : public StrategyBase {
  public:
  void RegistrateShot(char result) override;
  std::pair<uint32_t, uint32_t> GetShot() override;

  private:
};
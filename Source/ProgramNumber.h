#pragma once

#include <atomic>

class ProgramNumber
{
  public:
    static constexpr int kMin = 0;
    static constexpr int kMax = 127;

    int get() const noexcept { return currentProgramNumber_.load(); }

    bool set(int programNumber);
    bool increment();
    bool decrement();

  private:
    static int clamp(int programNumber) noexcept;

    std::atomic<int> currentProgramNumber_{kMin};
};

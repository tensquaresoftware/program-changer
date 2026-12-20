#pragma once

class ProgramNumber
{
public:
    static constexpr int kMin = 0;
    static constexpr int kMax = 127;

    int get() const noexcept { return currentProgramNumber_; }
    bool shouldSendProgramChange() const noexcept { return shouldSendProgramChange_; }

    void set(int programNumber);
    void increment();
    void decrement();
    void clearSendFlag() noexcept { shouldSendProgramChange_ = false; }

private:
    static int clamp(int programNumber) noexcept;

    int currentProgramNumber_ = 0;
    bool shouldSendProgramChange_ = false;
};

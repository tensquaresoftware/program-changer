#include <algorithm>

#include "ProgramNumber.h"

int ProgramNumber::clamp(int programNumber) noexcept
{
    return std::clamp(programNumber, kMin, kMax);
}

void ProgramNumber::set(int programNumber)
{
    const int clamped = clamp(programNumber);

    if (currentProgramNumber_ == clamped)
        return;

    currentProgramNumber_ = clamped;
    shouldSendProgramChange_ = true;
}

void ProgramNumber::increment()
{
    if (currentProgramNumber_ < kMax)
        set(currentProgramNumber_ + 1);
}

void ProgramNumber::decrement()
{
    if (currentProgramNumber_ > kMin)
        set(currentProgramNumber_ - 1);
}

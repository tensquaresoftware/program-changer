#include <algorithm>

#include "ProgramNumber.h"

int ProgramNumber::clamp(int programNumber) noexcept
{
    return std::clamp(programNumber, kMin, kMax);
}

bool ProgramNumber::set(int programNumber)
{
    const int clamped = clamp(programNumber);

    if (currentProgramNumber_ == clamped)
        return false;

    currentProgramNumber_ = clamped;
    return true;
}

bool ProgramNumber::increment()
{
    if (currentProgramNumber_ >= kMax)
        return false;

    return set(currentProgramNumber_ + 1);
}

bool ProgramNumber::decrement()
{
    if (currentProgramNumber_ <= kMin)
        return false;

    return set(currentProgramNumber_ - 1);
}

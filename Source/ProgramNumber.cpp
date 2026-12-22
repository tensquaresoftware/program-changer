#include <algorithm>

#include "ProgramNumber.h"

int ProgramNumber::clamp(int programNumber) noexcept
{
    return std::clamp(programNumber, kMin, kMax);
}

bool ProgramNumber::set(int programNumber)
{
    const int clamped = clamp(programNumber);

    if (currentProgramNumber_.load() == clamped)
        return false;

    currentProgramNumber_.store(clamped);
    return true;
}

bool ProgramNumber::increment()
{
    const int current = currentProgramNumber_.load();

    if (current >= kMax)
        return false;

    return set(current + 1);
}

bool ProgramNumber::decrement()
{
    const int current = currentProgramNumber_.load();

    if (current <= kMin)
        return false;

    return set(current - 1);
}

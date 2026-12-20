#include <cstdlib>

#include "ProgramNumber.h"

namespace
{
bool testClampLow()
{
    ProgramNumber program;
    program.set(-4);
    return program.get() == ProgramNumber::kMin;
}

bool testClampHigh()
{
    ProgramNumber program;
    program.set(200);
    return program.get() == ProgramNumber::kMax;
}

bool testIncrementAtCeiling()
{
    ProgramNumber program;
    program.set(ProgramNumber::kMax);
    program.increment();
    return program.get() == ProgramNumber::kMax;
}

bool testDecrementAtFloor()
{
    ProgramNumber program;
    program.decrement();
    return program.get() == ProgramNumber::kMin;
}

bool testUnchangedValueAtBounds()
{
    ProgramNumber atFloor;
    atFloor.set(ProgramNumber::kMin);
    const bool floorUnchanged = atFloor.get() == ProgramNumber::kMin
        && ! atFloor.shouldSendProgramChange();

    ProgramNumber atCeiling;
    atCeiling.set(ProgramNumber::kMax);
    atCeiling.clearSendFlag();
    atCeiling.set(ProgramNumber::kMax);
    const bool ceilingUnchanged = atCeiling.get() == ProgramNumber::kMax
        && ! atCeiling.shouldSendProgramChange();

    return floorUnchanged && ceilingUnchanged;
}
}

int main()
{
    if (! testClampLow())
        return EXIT_FAILURE;
    if (! testClampHigh())
        return EXIT_FAILURE;
    if (! testIncrementAtCeiling())
        return EXIT_FAILURE;
    if (! testDecrementAtFloor())
        return EXIT_FAILURE;
    if (! testUnchangedValueAtBounds())
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

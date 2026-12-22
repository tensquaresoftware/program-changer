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
    return !program.increment() && program.get() == ProgramNumber::kMax;
}

bool testDecrementAtFloor()
{
    ProgramNumber program;
    return !program.decrement() && program.get() == ProgramNumber::kMin;
}

bool testUnchangedValueAtBounds()
{
    ProgramNumber atFloor;
    const bool floorUnchanged =
        !atFloor.set(ProgramNumber::kMin) && atFloor.get() == ProgramNumber::kMin;

    ProgramNumber atCeiling;
    atCeiling.set(ProgramNumber::kMax);
    const bool ceilingUnchanged =
        !atCeiling.set(ProgramNumber::kMax) && atCeiling.get() == ProgramNumber::kMax;

    return floorUnchanged && ceilingUnchanged;
}

bool testSetReportsChange()
{
    ProgramNumber program;
    return program.set(ProgramNumber::kMin + 1) && program.get() == ProgramNumber::kMin + 1;
}
} // namespace

bool runProgramNumberTests()
{
    return testClampLow() && testClampHigh() && testIncrementAtCeiling() &&
           testDecrementAtFloor() && testUnchangedValueAtBounds() && testSetReportsChange();
}

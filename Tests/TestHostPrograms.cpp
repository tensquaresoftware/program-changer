#include <cstdint>
#include <string>
#include <vector>

#include "HostPrograms.h"

namespace
{
bool testProgramCount()
{
    return HostPrograms::kCount == ProgramNumber::kMax - ProgramNumber::kMin + 1;
}

bool testNamesAreOneBased()
{
    const std::string lastName =
        "Program " + std::to_string(ProgramNumber::kMax - ProgramNumber::kMin + 1);
    return HostPrograms::nameFor(ProgramNumber::kMin) == "Program 1" &&
           HostPrograms::nameFor(ProgramNumber::kMax) == lastName;
}

bool testInvalidNameIsEmpty()
{
    return HostPrograms::nameFor(ProgramNumber::kMin - 1).empty() &&
           HostPrograms::nameFor(ProgramNumber::kMax + 1).empty();
}

bool testStateRoundtrip()
{
    const int program = ProgramNumber::kMin + 5;
    const auto encoded = HostPrograms::encodeState(program);
    const auto decoded =
        HostPrograms::decodeState(encoded.data(), static_cast<int>(encoded.size()));
    return decoded.has_value() && *decoded == program;
}

bool testStateRoundtripAtBounds()
{
    const auto floorBytes = HostPrograms::encodeState(ProgramNumber::kMin);
    const auto ceilingBytes = HostPrograms::encodeState(ProgramNumber::kMax);
    const auto floor =
        HostPrograms::decodeState(floorBytes.data(), static_cast<int>(floorBytes.size()));
    const auto ceiling =
        HostPrograms::decodeState(ceilingBytes.data(), static_cast<int>(ceilingBytes.size()));
    return floor.has_value() && *floor == ProgramNumber::kMin && ceiling.has_value() &&
           *ceiling == ProgramNumber::kMax;
}

bool testDecodeRejectsGarbage()
{
    const std::uint8_t garbage[] = {1, 2, 3};
    return !HostPrograms::decodeState(garbage, 3).has_value() &&
           !HostPrograms::decodeState(nullptr, 0).has_value();
}

bool testEncodeClampsOutOfRange()
{
    const auto encoded = HostPrograms::encodeState(200);
    const auto decoded =
        HostPrograms::decodeState(encoded.data(), static_cast<int>(encoded.size()));
    return decoded.has_value() && *decoded == ProgramNumber::kMax;
}
} // namespace

bool runHostProgramsTests()
{
    return testProgramCount() && testNamesAreOneBased() && testInvalidNameIsEmpty() &&
           testStateRoundtrip() && testStateRoundtripAtBounds() && testDecodeRejectsGarbage() &&
           testEncodeClampsOutOfRange();
}

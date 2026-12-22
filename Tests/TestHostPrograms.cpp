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
    const int channel = MidiChannel::kMin + 3;
    const std::string outputId = "iac-bus-1";
    const auto encoded = HostPrograms::encodeState(program, channel, outputId);
    const auto decoded =
        HostPrograms::decodeState(encoded.data(), static_cast<int>(encoded.size()));
    return decoded.has_value() && decoded->programIndex == program &&
           decoded->midiChannel == channel && decoded->midiOutputIdentifier == outputId;
}

bool testStateRoundtripAtBounds()
{
    const auto floorBytes = HostPrograms::encodeState(ProgramNumber::kMin, MidiChannel::kMin, {});
    const auto ceilingBytes =
        HostPrograms::encodeState(ProgramNumber::kMax, MidiChannel::kMax, "out");
    const auto floor =
        HostPrograms::decodeState(floorBytes.data(), static_cast<int>(floorBytes.size()));
    const auto ceiling =
        HostPrograms::decodeState(ceilingBytes.data(), static_cast<int>(ceilingBytes.size()));
    return floor.has_value() && floor->programIndex == ProgramNumber::kMin &&
           floor->midiChannel == MidiChannel::kMin && floor->midiOutputIdentifier.empty() &&
           ceiling.has_value() && ceiling->programIndex == ProgramNumber::kMax &&
           ceiling->midiChannel == MidiChannel::kMax && ceiling->midiOutputIdentifier == "out";
}

bool testDecodeRejectsGarbage()
{
    const std::uint8_t garbage[] = {1, 2, 3};
    return !HostPrograms::decodeState(garbage, 3).has_value() &&
           !HostPrograms::decodeState(nullptr, 0).has_value();
}

bool testEncodeClampsOutOfRange()
{
    const auto encoded = HostPrograms::encodeState(200, MidiChannel::kMax + 4, {});
    const auto decoded =
        HostPrograms::decodeState(encoded.data(), static_cast<int>(encoded.size()));
    return decoded.has_value() && decoded->programIndex == ProgramNumber::kMax &&
           decoded->midiChannel == MidiChannel::kMax;
}

bool testLegacyProgramStateKeepsDefaults()
{
    const std::uint8_t legacy[] = {'P', 'C', 'S', '1',
                                   static_cast<std::uint8_t>(ProgramNumber::kMin + 2)};
    const auto decoded = HostPrograms::decodeState(legacy, static_cast<int>(sizeof(legacy)));
    return decoded.has_value() && decoded->programIndex == ProgramNumber::kMin + 2 &&
           decoded->midiChannel == MidiChannel::kMin && decoded->midiOutputIdentifier.empty();
}

bool testChannelOnlyStateKeepsEmptyOutput()
{
    const std::uint8_t channelOnly[] = {'P',
                                        'C',
                                        'S',
                                        '1',
                                        static_cast<std::uint8_t>(ProgramNumber::kMin + 2),
                                        static_cast<std::uint8_t>(MidiChannel::kMin + 1)};
    const auto decoded =
        HostPrograms::decodeState(channelOnly, static_cast<int>(sizeof(channelOnly)));
    return decoded.has_value() && decoded->programIndex == ProgramNumber::kMin + 2 &&
           decoded->midiChannel == MidiChannel::kMin + 1 && decoded->midiOutputIdentifier.empty();
}
} // namespace

bool runHostProgramsTests()
{
    return testProgramCount() && testNamesAreOneBased() && testInvalidNameIsEmpty() &&
           testStateRoundtrip() && testStateRoundtripAtBounds() && testDecodeRejectsGarbage() &&
           testEncodeClampsOutOfRange() && testLegacyProgramStateKeepsDefaults() &&
           testChannelOnlyStateKeepsEmptyOutput();
}

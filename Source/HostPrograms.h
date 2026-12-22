#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "MidiChannel.h"
#include "ProgramNumber.h"

struct HostState
{
    int programIndex = ProgramNumber::kMin;
    int midiChannel = MidiChannel::kMin;
    std::string midiOutputIdentifier;
};

class HostPrograms
{
  public:
    static constexpr int kCount = ProgramNumber::kMax - ProgramNumber::kMin + 1;

    static std::string nameFor(int index);
    static std::vector<std::uint8_t> encodeState(int programIndex, int midiChannel,
                                                 const std::string& midiOutputIdentifier);
    static std::optional<HostState> decodeState(const std::uint8_t* data, int sizeInBytes);
};

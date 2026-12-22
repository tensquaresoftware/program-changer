#include "HostPrograms.h"

namespace
{
constexpr std::uint8_t kMagic[] = {'P', 'C', 'S', '1'};
constexpr int kLegacyStateSize = 5;
constexpr int kStateSize = 6;
constexpr int kIndexOffset = 4;
constexpr int kChannelOffset = 5;

bool hasMagic(const std::uint8_t* data)
{
    return data[0] == kMagic[0] && data[1] == kMagic[1] && data[2] == kMagic[2] &&
           data[3] == kMagic[3];
}
} // namespace

std::string HostPrograms::nameFor(int index)
{
    if (index < ProgramNumber::kMin || index > ProgramNumber::kMax)
        return {};

    return "Program " + std::to_string(index - ProgramNumber::kMin + 1);
}

std::vector<std::uint8_t> HostPrograms::encodeState(int programIndex, int midiChannel)
{
    ProgramNumber program;
    program.set(programIndex);

    MidiChannel channel;
    channel.set(midiChannel);

    return {kMagic[0],
            kMagic[1],
            kMagic[2],
            kMagic[3],
            static_cast<std::uint8_t>(program.get()),
            static_cast<std::uint8_t>(channel.get())};
}

std::optional<HostState> HostPrograms::decodeState(const std::uint8_t* data, int sizeInBytes)
{
    if (data == nullptr || sizeInBytes < kLegacyStateSize)
        return std::nullopt;

    if (!hasMagic(data))
        return std::nullopt;

    HostState state;
    ProgramNumber program;
    program.set(static_cast<int>(data[kIndexOffset]));
    state.programIndex = program.get();

    MidiChannel channel;
    if (sizeInBytes >= kStateSize)
        channel.set(static_cast<int>(data[kChannelOffset]));

    state.midiChannel = channel.get();
    return state;
}

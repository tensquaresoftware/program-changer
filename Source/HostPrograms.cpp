#include "HostPrograms.h"

namespace
{
constexpr std::uint8_t kMagic[] = {'P', 'C', 'S', '1'};
constexpr int kLegacyStateSize = 5;
constexpr int kChannelStateSize = 6;
constexpr int kOutputHeaderSize = 8;
constexpr int kIndexOffset = 4;
constexpr int kChannelOffset = 5;
constexpr int kOutputLengthOffset = 6;
constexpr int kOutputBytesOffset = 8;
constexpr int kByteShift = 8;
constexpr int kLowByteMask = 0xff;

bool hasMagic(const std::uint8_t* data)
{
    return data[0] == kMagic[0] && data[1] == kMagic[1] && data[2] == kMagic[2] &&
           data[3] == kMagic[3];
}

void appendOutputIdentifier(std::vector<std::uint8_t>& bytes, const std::string& identifier)
{
    const auto length = static_cast<std::uint16_t>(identifier.size());
    bytes.push_back(static_cast<std::uint8_t>(length & kLowByteMask));
    bytes.push_back(static_cast<std::uint8_t>(length >> kByteShift));
    bytes.insert(bytes.end(), identifier.begin(), identifier.end());
}

std::string readOutputIdentifier(const std::uint8_t* data, int sizeInBytes)
{
    if (sizeInBytes < kOutputHeaderSize)
        return {};

    const int length = static_cast<int>(data[kOutputLengthOffset]) |
                       (static_cast<int>(data[kOutputLengthOffset + 1]) << kByteShift);
    if (length < 0 || sizeInBytes < kOutputBytesOffset + length)
        return {};

    return std::string(reinterpret_cast<const char*>(data + kOutputBytesOffset),
                       static_cast<std::size_t>(length));
}
} // namespace

std::string HostPrograms::nameFor(int index)
{
    if (index < ProgramNumber::kMin || index > ProgramNumber::kMax)
        return {};

    return "Program " + std::to_string(index - ProgramNumber::kMin + 1);
}

std::vector<std::uint8_t> HostPrograms::encodeState(int programIndex, int midiChannel,
                                                    const std::string& midiOutputIdentifier)
{
    ProgramNumber program;
    program.set(programIndex);

    MidiChannel channel;
    channel.set(midiChannel);

    std::vector<std::uint8_t> bytes{kMagic[0],
                                    kMagic[1],
                                    kMagic[2],
                                    kMagic[3],
                                    static_cast<std::uint8_t>(program.get()),
                                    static_cast<std::uint8_t>(channel.get())};
    appendOutputIdentifier(bytes, midiOutputIdentifier);
    return bytes;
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
    if (sizeInBytes >= kChannelStateSize)
        channel.set(static_cast<int>(data[kChannelOffset]));

    state.midiChannel = channel.get();
    state.midiOutputIdentifier = readOutputIdentifier(data, sizeInBytes);
    return state;
}

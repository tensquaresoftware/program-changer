#include "HostPrograms.h"

namespace
{
constexpr std::uint8_t kMagic[] = {'P', 'C', 'S', '1'};
constexpr int kStateSize = 5;
constexpr int kIndexOffset = 4;
} // namespace

std::string HostPrograms::nameFor(int index)
{
    if (index < ProgramNumber::kMin || index > ProgramNumber::kMax)
        return {};

    return "Program " + std::to_string(index - ProgramNumber::kMin + 1);
}

std::vector<std::uint8_t> HostPrograms::encodeState(int programIndex)
{
    ProgramNumber program;
    program.set(programIndex);

    return {kMagic[0], kMagic[1], kMagic[2], kMagic[3], static_cast<std::uint8_t>(program.get())};
}

std::optional<int> HostPrograms::decodeState(const std::uint8_t* data, int sizeInBytes)
{
    if (data == nullptr || sizeInBytes < kStateSize)
        return std::nullopt;

    if (data[0] != kMagic[0] || data[1] != kMagic[1] || data[2] != kMagic[2] ||
        data[3] != kMagic[3])
        return std::nullopt;

    ProgramNumber program;
    program.set(static_cast<int>(data[kIndexOffset]));
    return program.get();
}

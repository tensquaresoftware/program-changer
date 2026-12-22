#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "ProgramNumber.h"

class HostPrograms
{
  public:
    static constexpr int kCount = ProgramNumber::kMax - ProgramNumber::kMin + 1;

    static std::string nameFor(int index);
    static std::vector<std::uint8_t> encodeState(int programIndex);
    static std::optional<int> decodeState(const std::uint8_t* data, int sizeInBytes);
};

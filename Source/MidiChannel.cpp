#include <algorithm>

#include "MidiChannel.h"

int MidiChannel::clamp(int midiChannel) noexcept
{
    return std::clamp(midiChannel, kMin, kMax);
}

bool MidiChannel::set(int midiChannel)
{
    const int clamped = clamp(midiChannel);

    if (currentMidiChannel_.load() == clamped)
        return false;

    currentMidiChannel_.store(clamped);
    return true;
}

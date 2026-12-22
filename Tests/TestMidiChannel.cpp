#include "MidiChannel.h"

namespace
{
bool testDefaultChannel()
{
    MidiChannel channel;
    return channel.get() == MidiChannel::kMin;
}

bool testClampLow()
{
    MidiChannel channel;
    channel.set(MidiChannel::kMin - 1);
    return channel.get() == MidiChannel::kMin;
}

bool testClampHigh()
{
    MidiChannel channel;
    channel.set(MidiChannel::kMax + 1);
    return channel.get() == MidiChannel::kMax;
}

bool testUnchangedValueAtBounds()
{
    MidiChannel atFloor;
    const bool floorUnchanged =
        !atFloor.set(MidiChannel::kMin) && atFloor.get() == MidiChannel::kMin;

    MidiChannel atCeiling;
    atCeiling.set(MidiChannel::kMax);
    const bool ceilingUnchanged =
        !atCeiling.set(MidiChannel::kMax) && atCeiling.get() == MidiChannel::kMax;

    return floorUnchanged && ceilingUnchanged;
}

bool testSetReportsChange()
{
    MidiChannel channel;
    return channel.set(MidiChannel::kMin + 1) && channel.get() == MidiChannel::kMin + 1;
}
} // namespace

bool runMidiChannelTests()
{
    return testDefaultChannel() && testClampLow() && testClampHigh() &&
           testUnchangedValueAtBounds() && testSetReportsChange();
}

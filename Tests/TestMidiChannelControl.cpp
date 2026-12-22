#include "MidiChannelControl.h"

#include "MidiChannel.h"

namespace
{
class FakeMidiChannelControl : public MidiChannelControl
{
  public:
    int getMidiChannel() const override { return channel_.get(); }

    void setMidiChannel(int midiChannel) override { channel_.set(midiChannel); }

  private:
    MidiChannel channel_;
};

bool testControlMovesChannel()
{
    FakeMidiChannelControl control;
    control.setMidiChannel(MidiChannel::kMax);
    return control.getMidiChannel() == MidiChannel::kMax;
}
} // namespace

bool runMidiChannelControlTests()
{
    return testControlMovesChannel();
}

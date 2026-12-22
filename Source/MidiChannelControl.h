#pragma once

class MidiChannelControl
{
  public:
    virtual ~MidiChannelControl() = default;

    virtual int getMidiChannel() const = 0;
    virtual void setMidiChannel(int midiChannel) = 0;
};

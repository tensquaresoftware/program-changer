#pragma once

class MidiChannel
{
  public:
    static constexpr int kMin = 1;
    static constexpr int kMax = 16;

    int get() const noexcept { return currentMidiChannel_; }

    bool set(int midiChannel);

  private:
    static int clamp(int midiChannel) noexcept;

    int currentMidiChannel_ = kMin;
};

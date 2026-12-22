#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

#include "MidiChannel.h"
#include "MidiChannelControl.h"
#include "ProgramChangeRequest.h"
#include "ProgramControl.h"
#include "ProgramNumber.h"

class PluginProcessor : public juce::AudioProcessor,
                        public ProgramControl,
                        public MidiChannelControl
{
  public:
    PluginProcessor();
    ~PluginProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    int getCurrentProgramNumber() const override { return programNumber_.get(); }
    void setCurrentProgramNumber(int programNumber) override;
    void incrementProgram() override;
    void decrementProgram() override;

    int getMidiChannel() const override { return midiChannel_.get(); }
    void setMidiChannel(int midiChannel) override;

  private:
    void applyProgramNumber(int programNumber);

    ProgramNumber programNumber_;
    MidiChannel midiChannel_;
    ProgramChangeRequest programChangeRequest_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};

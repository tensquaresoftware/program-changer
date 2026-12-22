#pragma once

#include <string>
#include <vector>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include "MidiChannelControl.h"
#include "MidiOutputControl.h"
#include "ProgramControl.h"

class PluginEditor : public juce::AudioProcessorEditor,
                     public juce::Button::Listener,
                     public juce::Slider::Listener,
                     public juce::ComboBox::Listener
{
  public:
    PluginEditor(juce::AudioProcessor& audioProcessor, ProgramControl& programControl,
                 MidiChannelControl& midiChannelControl, MidiOutputControl& midiOutputControl);
    ~PluginEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;
    void comboBoxChanged(juce::ComboBox* comboBox) override;

  private:
    ProgramControl& programControl_;
    MidiChannelControl& midiChannelControl_;
    MidiOutputControl& midiOutputControl_;

    juce::TextButton decrementButton_;
    juce::TextButton incrementButton_;
    juce::Slider currentProgramSlider_;
    juce::Label currentProgramLabel_;
    juce::ComboBox midiChannelBox_;
    juce::Label midiChannelLabel_;
    juce::ComboBox midiOutputBox_;
    juce::Label midiOutputLabel_;
    std::vector<std::string> midiOutputIdentifiers_;

    void configureProgramControls();
    void configureMidiChannelControl();
    void configureMidiOutputControl();
    void updateButtonStates();
    void updateSliderValue();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};

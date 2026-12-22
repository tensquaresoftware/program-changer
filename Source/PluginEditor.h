#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include "ProgramControl.h"

class PluginEditor : public juce::AudioProcessorEditor,
                     public juce::Button::Listener,
                     public juce::Slider::Listener
{
  public:
    PluginEditor(juce::AudioProcessor& audioProcessor, ProgramControl& programControl);
    ~PluginEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

  private:
    ProgramControl& programControl_;

    juce::TextButton decrementButton_;
    juce::TextButton incrementButton_;
    juce::Slider currentProgramSlider_;
    juce::Label currentProgramLabel_;

    void updateButtonStates();
    void updateSliderValue();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};

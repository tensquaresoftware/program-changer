#include "PluginEditor.h"

#include "MidiChannel.h"
#include "ProgramNumber.h"

PluginEditor::PluginEditor(juce::AudioProcessor& audioProcessor, ProgramControl& programControl,
                           MidiChannelControl& midiChannelControl)
    : AudioProcessorEditor(&audioProcessor), programControl_(programControl),
      midiChannelControl_(midiChannelControl), decrementButton_("<"), incrementButton_(">"),
      currentProgramSlider_(juce::Slider::LinearHorizontal, juce::Slider::TextBoxLeft),
      currentProgramLabel_("", "Current"), midiChannelLabel_("", "Channel")
{
    configureProgramControls();
    configureMidiChannelControl();
    setSize(250, 190);
}

PluginEditor::~PluginEditor() {}

void PluginEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void PluginEditor::resized()
{
    const int buttonWidth = 100;
    const int buttonHeight = 40;
    const int margin = 10;
    const int sliderHeight = 40;
    const int labelHeight = 20;
    const int comboHeight = 24;

    const int totalWidth = buttonWidth * 2 + margin;
    const int startX = (getWidth() - totalWidth) / 2;
    const int buttonY = margin + 20;

    decrementButton_.setBounds(startX, buttonY, buttonWidth, buttonHeight);
    incrementButton_.setBounds(startX + buttonWidth + margin, buttonY, buttonWidth, buttonHeight);

    const int sliderY = buttonY + buttonHeight + margin + labelHeight;
    currentProgramSlider_.setBounds(margin, sliderY, getWidth() - 2 * margin, sliderHeight);

    currentProgramLabel_.setBounds(margin, buttonY + buttonHeight + margin, getWidth() - 2 * margin,
                                   labelHeight);

    const int channelLabelY = sliderY + sliderHeight + margin;
    midiChannelLabel_.setBounds(margin, channelLabelY, getWidth() - 2 * margin, labelHeight);
    midiChannelBox_.setBounds(margin, channelLabelY + labelHeight, getWidth() - 2 * margin,
                              comboHeight);
}

void PluginEditor::buttonClicked(juce::Button* button)
{
    if (button == &decrementButton_)
    {
        programControl_.decrementProgram();
        updateSliderValue();
        updateButtonStates();
    }
    else if (button == &incrementButton_)
    {
        programControl_.incrementProgram();
        updateSliderValue();
        updateButtonStates();
    }
}

void PluginEditor::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &currentProgramSlider_)
    {
        const int newValue = static_cast<int>(currentProgramSlider_.getValue());
        programControl_.setCurrentProgramNumber(newValue);
        updateButtonStates();
    }
}

void PluginEditor::comboBoxChanged(juce::ComboBox* comboBox)
{
    if (comboBox == &midiChannelBox_)
        midiChannelControl_.setMidiChannel(midiChannelBox_.getSelectedId());
}

void PluginEditor::configureProgramControls()
{
    addAndMakeVisible(decrementButton_);
    addAndMakeVisible(incrementButton_);
    addAndMakeVisible(currentProgramSlider_);
    addAndMakeVisible(currentProgramLabel_);

    decrementButton_.addListener(this);
    incrementButton_.addListener(this);
    currentProgramSlider_.addListener(this);

    currentProgramSlider_.setRange(static_cast<double>(ProgramNumber::kMin),
                                   static_cast<double>(ProgramNumber::kMax), 1.0);
    currentProgramSlider_.setValue(programControl_.getCurrentProgramNumber());

    currentProgramLabel_.attachToComponent(&currentProgramSlider_, false);
    currentProgramLabel_.setJustificationType(juce::Justification::centredLeft);

    updateButtonStates();
}

void PluginEditor::configureMidiChannelControl()
{
    addAndMakeVisible(midiChannelBox_);
    addAndMakeVisible(midiChannelLabel_);

    midiChannelBox_.addListener(this);

    for (int channel = MidiChannel::kMin; channel <= MidiChannel::kMax; ++channel)
        midiChannelBox_.addItem(juce::String(channel), channel);

    midiChannelBox_.setSelectedId(midiChannelControl_.getMidiChannel(), juce::dontSendNotification);
    midiChannelLabel_.attachToComponent(&midiChannelBox_, false);
    midiChannelLabel_.setJustificationType(juce::Justification::centredLeft);
}

void PluginEditor::updateButtonStates()
{
    const int currentProgram = programControl_.getCurrentProgramNumber();

    decrementButton_.setEnabled(currentProgram > ProgramNumber::kMin);
    incrementButton_.setEnabled(currentProgram < ProgramNumber::kMax);
}

void PluginEditor::updateSliderValue()
{
    currentProgramSlider_.setValue(programControl_.getCurrentProgramNumber(),
                                   juce::dontSendNotification);
}

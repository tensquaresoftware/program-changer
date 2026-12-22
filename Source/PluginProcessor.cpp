#include "PluginProcessor.h"

#include <juce_audio_devices/juce_audio_devices.h>

#include "HostPrograms.h"
#include "PluginEditor.h"

PluginProcessor::PluginProcessor()
    : AudioProcessor(BusesProperties()
#if !JucePlugin_IsMidiEffect
#if !JucePlugin_IsSynth
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
      )
{
}

PluginProcessor::~PluginProcessor()
{
    cancelPendingUpdate();
}

const juce::String PluginProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PluginProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool PluginProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool PluginProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double PluginProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PluginProcessor::getNumPrograms()
{
    return HostPrograms::kCount;
}

int PluginProcessor::getCurrentProgram()
{
    return programNumber_.get();
}

void PluginProcessor::setCurrentProgram(int index)
{
    applyProgramNumber(index);
}

const juce::String PluginProcessor::getProgramName(int index)
{
    return HostPrograms::nameFor(index);
}

void PluginProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void PluginProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(sampleRate, samplesPerBlock);
}

void PluginProcessor::releaseResources() {}

void PluginProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    if (programChangeRequest_.consume())
    {
        juce::MidiMessage programChangeMessage =
            juce::MidiMessage::programChange(midiChannel_.get(), programNumber_.get());
        midiMessages.addEvent(programChangeMessage, 0);
    }
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new PluginEditor(*this, *this, *this, *this);
}

void PluginProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    const auto bytes =
        HostPrograms::encodeState(programNumber_.get(), midiChannel_.get(), midiOutputIdentifier_);
    destData.replaceAll(bytes.data(), bytes.size());
}

void PluginProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    const auto decoded =
        HostPrograms::decodeState(static_cast<const std::uint8_t*>(data), sizeInBytes);
    if (!decoded)
        return;

    programNumber_.set(decoded->programIndex);
    midiChannel_.set(decoded->midiChannel);
    midiOutputIdentifier_ = decoded->midiOutputIdentifier;
    triggerAsyncUpdate();
}

void PluginProcessor::setCurrentProgramNumber(int programNumber)
{
    applyProgramNumber(programNumber);
}

void PluginProcessor::incrementProgram()
{
    if (programNumber_.increment())
        requestProgramChangeSend();
}

void PluginProcessor::decrementProgram()
{
    if (programNumber_.decrement())
        requestProgramChangeSend();
}

void PluginProcessor::setMidiChannel(int midiChannel)
{
    if (midiChannel_.set(midiChannel))
        requestProgramChangeSend();
}

std::vector<MidiOutputPort> PluginProcessor::getMidiOutputPorts() const
{
    std::vector<MidiOutputPort> ports;
    for (const auto& device : juce::MidiOutput::getAvailableDevices())
        ports.push_back({device.identifier.toStdString(), device.name.toStdString()});

    return ports;
}

std::string PluginProcessor::getMidiOutputIdentifier() const
{
    return midiOutputIdentifier_;
}

void PluginProcessor::setMidiOutputIdentifier(std::string identifier)
{
    midiOutputIdentifier_ = std::move(identifier);
    openSelectedMidiOutput();
    requestProgramChangeSend();
}

void PluginProcessor::handleAsyncUpdate()
{
    openSelectedMidiOutput();

    if (hardwareSendPending_.exchange(false))
        sendProgramChangeToSelectedOutput();
}

void PluginProcessor::applyProgramNumber(int programNumber)
{
    if (programNumber_.set(programNumber))
        requestProgramChangeSend();
}

void PluginProcessor::requestProgramChangeSend()
{
    programChangeRequest_.request();
    hardwareSendPending_.store(true);
    triggerAsyncUpdate();
}

void PluginProcessor::openSelectedMidiOutput()
{
    if (midiOutputIdentifier_.empty())
    {
        midiOutput_.reset();
        return;
    }

    if (midiOutput_ != nullptr &&
        midiOutput_->getIdentifier().toStdString() == midiOutputIdentifier_)
        return;

    midiOutput_ = juce::MidiOutput::openDevice(midiOutputIdentifier_);
}

void PluginProcessor::sendProgramChangeToSelectedOutput()
{
    if (midiOutput_ == nullptr)
        return;

    midiOutput_->sendMessageNow(
        juce::MidiMessage::programChange(midiChannel_.get(), programNumber_.get()));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}

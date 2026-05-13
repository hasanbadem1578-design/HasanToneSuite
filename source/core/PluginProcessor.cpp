#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    // Parameter IDs
    constexpr const char* gateThresholdId = "gate_threshold";
    constexpr const char* gateRangeId = "gate_range";
    constexpr const char* gateAttackId = "gate_attack";
    constexpr const char* gateReleaseId = "gate_release";
    
    // Parameter names
    constexpr const char* gateThresholdName = "Gate Threshold";
    constexpr const char* gateRangeName = "Gate Range";
    constexpr const char* gateAttackName = "Gate Attack";
    constexpr const char* gateReleaseName = "Gate Release";
}

HasanToneSuiteAudioProcessor::HasanToneSuiteAudioProcessor()
    : AudioProcessor(BusesProperties()
                     .withInput("Input", juce::AudioChannelSet::stereo(), true)
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true))
    , parameters(*this, nullptr, juce::Identifier("HasanToneSuite"),
    {
        // Gate parameters
        std::make_unique<juce::AudioParameterFloat>(
            gateThresholdId, gateThresholdName,
            juce::NormalisableRange<float>(-80.0f, 0.0f, 0.1f),
            -40.0f,
            juce::AudioParameterFloat::AudioParameterFloatAttributes().withLabel("dB")
        ),
        std::make_unique<juce::AudioParameterFloat>(
            gateRangeId, gateRangeName,
            juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
            1.0f,
            juce::AudioParameterFloat::AudioParameterFloatAttributes().withLabel("%")
        ),
        std::make_unique<juce::AudioParameterFloat>(
            gateAttackId, gateAttackName,
            juce::NormalisableRange<float>(0.001f, 0.1f, 0.001f),
            0.005f,
            juce::AudioParameterFloat::AudioParameterFloatAttributes().withLabel("s")
        ),
        std::make_unique<juce::AudioParameterFloat>(
            gateReleaseId, gateReleaseName,
            juce::NormalisableRange<float>(0.01f, 1.0f, 0.01f),
            0.1f,
            juce::AudioParameterFloat::AudioParameterFloatAttributes().withLabel("s")
        )
    })
{
    // Add listener for parameter changes
    parameters.addParameterListener(gateThresholdId, &parameterListener);
    parameters.addParameterListener(gateRangeId, &parameterListener);
    parameters.addParameterListener(gateAttackId, &parameterListener);
    parameters.addParameterListener(gateReleaseId, &parameterListener);
}

HasanToneSuiteAudioProcessor::~HasanToneSuiteAudioProcessor()
{
}

void HasanToneSuiteAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    dspChain.prepare(sampleRate, samplesPerBlock);
}

void HasanToneSuiteAudioProcessor::releaseResources()
{
    dspChain.reset();
}

void HasanToneSuiteAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    
    // Clear unused output channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());
    
    // Process through DSP chain
    dspChain.process(buffer);
    
    juce::ignoreUnused(midiMessages);
}

juce::AudioProcessorEditor* HasanToneSuiteAudioProcessor::createEditor()
{
    return new HasanToneSuiteAudioProcessorEditor(*this);
}

juce::String HasanToneSuiteAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

void HasanToneSuiteAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void HasanToneSuiteAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

void HasanToneSuiteAudioProcessor::ParameterListener::parameterChanged(
    const juce::String& parameterID, float newValue)
{
    auto& gate = processor->dspChain.getGate();
    
    if (parameterID == gateThresholdId)
        gate.setThreshold(newValue);
    else if (parameterID == gateRangeId)
        gate.setRange(newValue);
    else if (parameterID == gateAttackId)
        gate.setAttack(newValue);
    else if (parameterID == gateReleaseId)
        gate.setRelease(newValue);
}

// This creates plugin instance
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HasanToneSuiteAudioProcessor();
}

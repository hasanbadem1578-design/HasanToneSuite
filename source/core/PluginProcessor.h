#pragma once

#include <JuceHeader.h>
#include "../dsp/DspChain.h"

class HasanToneSuiteAudioProcessor : public juce::AudioProcessor
{
public:
    HasanToneSuiteAudioProcessor();
    ~HasanToneSuiteAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    juce::String getName() const override;
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int index, const juce::String& name) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // APVTS access
    juce::AudioProcessorValueTreeState& getParameters() { return parameters; }

private:
    // DSP chain
    hasantone::dsp::DspChain dspChain;
    
    // Parameters
    juce::AudioProcessorValueTreeState parameters;
    
    // Parameter listeners
    struct ParameterListener : juce::AudioProcessorValueTreeState::Listener
    {
        ParameterListener(HasanToneSuiteAudioProcessor* p) : processor(p) {}
        void parameterChanged(const juce::String& parameterID, float newValue) override;
        HasanToneSuiteAudioProcessor* processor;
    };
    
    ParameterListener parameterListener{ this };
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HasanToneSuiteAudioProcessor)
};

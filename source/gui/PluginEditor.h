#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class HasanToneSuiteAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit HasanToneSuiteAudioProcessorEditor(HasanToneSuiteAudioProcessor&);
    ~HasanToneSuiteAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    HasanToneSuiteAudioProcessor& audioProcessor;
    
    // Gate section
    juce::GroupComponent gateGroup;
    
    juce::Label thresholdLabel;
    juce::Slider thresholdSlider;
    juce::Label rangeLabel;
    juce::Slider rangeSlider;
    juce::Label attackLabel;
    juce::Slider attackSlider;
    juce::Label releaseLabel;
    juce::Slider releaseSlider;
    
    // APVTS attachments
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> thresholdAttachment;
    std::unique_ptr<SliderAttachment> rangeAttachment;
    std::unique_ptr<SliderAttachment> attackAttachment;
    std::unique_ptr<SliderAttachment> releaseAttachment;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HasanToneSuiteAudioProcessorEditor)
};

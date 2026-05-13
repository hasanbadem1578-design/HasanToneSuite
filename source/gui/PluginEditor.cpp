#include "PluginEditor.h"
#include "PluginProcessor.h"

HasanToneSuiteAudioProcessorEditor::HasanToneSuiteAudioProcessorEditor(HasanToneSuiteAudioProcessor& p)
    : AudioProcessorEditor(p)
    , audioProcessor(p)
    , gateGroup("Noise Gate")
    , thresholdLabel("Threshold", "Threshold (dB):")
    , rangeLabel("Range", "Range (%):")
    , attackLabel("Attack", "Attack (s):")
    , releaseLabel("Release", "Release (s):")
{
    // Gate section
    addAndMakeVisible(gateGroup);
    
    // Threshold slider
    addAndMakeVisible(thresholdLabel);
    addAndMakeVisible(thresholdSlider);
    thresholdSlider.setSliderStyle(juce::Slider::LinearBar);
    thresholdSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    thresholdAttachment = std::make_unique<SliderAttachment>(
        audioProcessor.getParameters(), "gate_threshold", thresholdSlider);
    
    // Range slider
    addAndMakeVisible(rangeLabel);
    addAndMakeVisible(rangeSlider);
    rangeSlider.setSliderStyle(juce::Slider::LinearBar);
    rangeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    rangeAttachment = std::make_unique<SliderAttachment>(
        audioProcessor.getParameters(), "gate_range", rangeSlider);
    
    // Attack slider
    addAndMakeVisible(attackLabel);
    addAndMakeVisible(attackSlider);
    attackSlider.setSliderStyle(juce::Slider::LinearBar);
    attackSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    attackAttachment = std::make_unique<SliderAttachment>(
        audioProcessor.getParameters(), "gate_attack", attackSlider);
    
    // Release slider
    addAndMakeVisible(releaseLabel);
    addAndMakeVisible(releaseSlider);
    releaseSlider.setSliderStyle(juce::Slider::LinearBar);
    releaseSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    releaseAttachment = std::make_unique<SliderAttachment>(
        audioProcessor.getParameters(), "gate_release", releaseSlider);
    
    setSize(600, 400);
}

HasanToneSuiteAudioProcessorEditor::~HasanToneSuiteAudioProcessorEditor()
{
}

void HasanToneSuiteAudioProcessorEditor::paint(juce::Graphics& g)
{
    // Background gradient
    g.setGradientFill(juce::ColourGradient(
        juce::Colours::darkslategrey, 0.0f, 0.0f,
        juce::Colours::black, 0.0f, static_cast<float>(getHeight()),
        false));
    g.fillAll();
    
    // Title
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(28.0f, juce::Font::bold));
    g.drawText("HasanToneSuite", getLocalBounds().removeFromTop(50), juce::Justify::centred);
}

void HasanToneSuiteAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced(20);
    bounds.removeFromTop(50); // Title space
    
    // Gate section
    auto gateBounds = bounds.removeFromTop(150);
    gateGroup.setBounds(gateBounds);
    
    auto gateContent = gateBounds.reduced(10).withTrimmedTop(25);
    auto sliderWidth = 100;
    auto sliderHeight = 100;
    auto spacing = 20;
    
    // Arrange sliders horizontally
    auto sliderBounds = gateContent.removeFromLeft(sliderWidth);
    thresholdLabel.setBounds(sliderBounds.removeFromTop(20));
    thresholdSlider.setBounds(sliderBounds);
    
    sliderBounds = gateContent.removeFromLeft(sliderWidth).withMovedX(spacing);
    rangeLabel.setBounds(sliderBounds.removeFromTop(20));
    rangeSlider.setBounds(sliderBounds);
    
    sliderBounds = gateContent.removeFromLeft(sliderWidth).withMovedX(spacing * 2);
    attackLabel.setBounds(sliderBounds.removeFromTop(20));
    attackSlider.setBounds(sliderBounds);
    
    sliderBounds = gateContent.removeFromLeft(sliderWidth).withMovedX(spacing * 3);
    releaseLabel.setBounds(sliderBounds.removeFromTop(20));
    releaseSlider.setBounds(sliderBounds);
}

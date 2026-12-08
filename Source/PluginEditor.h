/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "LookAndFeel/LookAndFeel.h"

//==============================================================================
/**
*/
class DaKaiAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    DaKaiAudioProcessorEditor (DaKaiAudioProcessor&);
    ~DaKaiAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    DaKaiAudioProcessor& audioProcessor;

    juce::Slider inputGainSlider;
    juce::Slider bitDepthSlider;
    juce::Slider bandwidthSlider;
    juce::Slider cutoffSlider;
    juce::Slider outputGainSlider;

    juce::Label inputGainLabel;
    juce::Label bitDepthLabel;
    juce::Label bandwidthLabel;
    juce::Label cutoffLabel;
    juce::Label outputGainLabel;
    
    mLookAndFeel lookAndFeel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    std::unique_ptr<SliderAttachment> inputGainAttachment;
    std::unique_ptr<SliderAttachment> bitDepthAttachment;
    std::unique_ptr<SliderAttachment> bandwidthAttachment;
    std::unique_ptr<SliderAttachment> cutoffAttachment;
    std::unique_ptr<SliderAttachment> outputGainAttachment;

    void configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& labelText);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaKaiAudioProcessorEditor)
};

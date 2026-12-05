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
    
    mLookAndFeel lookAndFeel;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaKaiAudioProcessorEditor)
};

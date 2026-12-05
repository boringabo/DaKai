/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
DaKaiAudioProcessorEditor::DaKaiAudioProcessorEditor (DaKaiAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    inputGainSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    inputGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);

    addAndMakeVisible(inputGainSlider);
    inputGainSlider.setLookAndFeel(&lookAndFeel);
    addAndMakeVisible(bitDepthSlider);
    addAndMakeVisible(bandwidthSlider);
    addAndMakeVisible(cutoffSlider);
    addAndMakeVisible(outputGainSlider);

    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (600, 200);
}

DaKaiAudioProcessorEditor::~DaKaiAudioProcessorEditor()
{
    
    inputGainSlider.setLookAndFeel(nullptr);
}

//==============================================================================
void DaKaiAudioProcessorEditor::paint (juce::Graphics& g)
{
}

void DaKaiAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    inputGainSlider.setBounds(10, 10, 100, 100);
}

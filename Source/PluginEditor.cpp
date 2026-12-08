/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"


namespace
{
    const juce::Colour labelBlue { 0xff3540f5 };
}

//==============================================================================
DaKaiAudioProcessorEditor::DaKaiAudioProcessorEditor (DaKaiAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{

    configureKnob(inputGainSlider, inputGainLabel, "INPUT");
    configureKnob(bitDepthSlider, bitDepthLabel, "BIT DEPTH");
    configureKnob(bandwidthSlider, bandwidthLabel, "BANDWIDTH");
    configureKnob(cutoffSlider, cutoffLabel, "CUTOFF");
    configureKnob(outputGainSlider, outputGainLabel, "OUTPUT");

    inputGainAttachment = std::make_unique<SliderAttachment> (
        audioProcessor.apvts, "inputGain", inputGainSlider);
    bitDepthAttachment = std::make_unique<SliderAttachment> (
        audioProcessor.apvts, "bitDepth", bitDepthSlider);
    bandwidthAttachment = std::make_unique<SliderAttachment> (
        audioProcessor.apvts, "bandwidth", bandwidthSlider);
    cutoffAttachment = std::make_unique<SliderAttachment> (
        audioProcessor.apvts, "cutoff", cutoffSlider);
    outputGainAttachment = std::make_unique<SliderAttachment> (
        audioProcessor.apvts, "outputGain", outputGainSlider);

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
    inputGainSlider.setBounds(10, 50, 100, 100);
    inputGainLabel.setBounds(10, 10, 100, 50);
    bitDepthSlider.setBounds(120, 50, 100, 100);
    bitDepthLabel.setBounds(120, 10, 100, 50);
    bandwidthSlider.setBounds(230, 50, 100, 100);
    bandwidthLabel.setBounds(230, 10, 100, 50);
    cutoffSlider.setBounds(340, 50, 100, 100);
    cutoffLabel.setBounds(340, 10, 100, 50);
    outputGainSlider.setBounds(450, 50, 100, 100);
    outputGainLabel.setBounds(450, 10, 100, 50);
}

void DaKaiAudioProcessorEditor::configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& labelText)
{
    slider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 20);
    addAndMakeVisible(slider);
    slider.setLookAndFeel(&lookAndFeel);

    label.setText(labelText, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, labelBlue);
    label.setFont (juce::Font (juce::Font::getDefaultMonospacedFontName(), 16.0f, juce::Font::bold));
    addAndMakeVisible(label);
}

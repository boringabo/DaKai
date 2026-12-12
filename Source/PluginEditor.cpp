/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"


// namespace
// {
//     const juce::Colour labelBlue { 0xff2c5e8a };
//     const juce::Colour chassisBeige { 0xffc8c2b6 };
//     const juce::Colour akaiRed { 0xffc20439 };
// }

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
    bitDepthSlider.setLookAndFeel(nullptr);
    bandwidthSlider.setLookAndFeel(nullptr);
    cutoffSlider.setLookAndFeel(nullptr);
    outputGainSlider.setLookAndFeel(nullptr);
}

//==============================================================================
void DaKaiAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll(chassisBeige);

    juce::Rectangle<int> header { 0, 0, getWidth(), 50 };
    g.setColour(akaiRed);
    g.fillRect(header);

    auto boldTitle = juce::Font(juce::FontOptions(32.0f, juce::Font::bold));
    g.setColour(juce::Colours::white);
    g.setFont(boldTitle);
    g.drawText("DAKAI", header, juce::Justification::centred);
    
}

void DaKaiAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    inputGainSlider.setBounds(30, 60, 100, 100);
    inputGainLabel.setBounds(30, 150, 100, 50);
    bitDepthSlider.setBounds(140, 60, 100, 100);
    bitDepthLabel.setBounds(140, 150, 100, 50);
    bandwidthSlider.setBounds(250, 60, 100, 100);
    bandwidthLabel.setBounds(250, 150, 100, 50);
    cutoffSlider.setBounds(360, 60, 100, 100);
    cutoffLabel.setBounds(360, 150, 100, 50);
    outputGainSlider.setBounds(470, 60, 100, 100);
    outputGainLabel.setBounds(470, 150, 100, 50);
}

void DaKaiAudioProcessorEditor::configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& labelText)
{
    slider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 20);
    slider.setTextBoxIsEditable(true);
    addAndMakeVisible(slider);
    slider.setLookAndFeel(&lookAndFeel);

    auto monoFont = juce::Font(juce::FontOptions("Liberation Mono", 16.0f, juce::Font::bold));

    label.setText(labelText, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, labelBlue);
    label.setFont(monoFont);
    addAndMakeVisible(label);
}

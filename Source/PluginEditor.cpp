#include "PluginEditor.h"

NightDriftAudioProcessorEditor::NightDriftAudioProcessorEditor(NightDriftAudioProcessor& processor)
    : juce::AudioProcessorEditor(processor), audioProcessor(processor)
{
    setSize(560, 320);
}

void NightDriftAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff08090c));
    g.setColour(juce::Colour(0xff11121a));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(20.0f), 14.0f);

    g.setColour(juce::Colour(0xffa48cff));
    g.setFont(juce::Font(30.0f, juce::Font::bold));
    g.drawText("NIGHT DRIFT", 48, 50, 464, 45, juce::Justification::centred);

    g.setColour(juce::Colour(0xffe5e1ef));
    g.setFont(18.0f);
    g.drawText("WINDOWS ENGINE TEST", 48, 112, 464, 30, juce::Justification::centred);

    g.setColour(juce::Colour(0xff8c8996));
    g.setFont(14.0f);
    g.drawFittedText(
        "Play MIDI notes to test the eight-voice sine engine.\n"
        "The dark oscillator, drift, bass and effects engine comes next.",
        getLocalBounds().reduced(55, 65), juce::Justification::centredBottom, 3);
}

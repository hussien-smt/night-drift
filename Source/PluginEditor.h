#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class NightDriftAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit NightDriftAudioProcessorEditor(NightDriftAudioProcessor& processor);
    void paint(juce::Graphics& graphics) override;
    void resized() override {}

private:
    NightDriftAudioProcessor& audioProcessor;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NightDriftAudioProcessorEditor)
};

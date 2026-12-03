#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
class TestSound final : public juce::SynthesiserSound
{
public:
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};

class TestVoice final : public juce::SynthesiserVoice
{
public:
    bool canPlaySound(juce::SynthesiserSound* sound) override
    {
        return dynamic_cast<TestSound*>(sound) != nullptr;
    }

    void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound*, int) override
    {
        const auto frequency = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
        phase = 0.0f;
        phaseIncrement = juce::MathConstants<float>::twoPi * static_cast<float>(frequency / getSampleRate());
        level = velocity * 0.12f;
        envelope.setSampleRate(getSampleRate());
        envelope.setParameters({0.01f, 0.15f, 0.65f, 0.25f});
        envelope.noteOn();
    }

    void stopNote(float, bool allowTailOff) override
    {
        if (allowTailOff) envelope.noteOff();
        else { envelope.reset(); clearCurrentNote(); }
    }

    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}

    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override
    {
        for (int sample = 0; sample < numSamples; ++sample)
        {
            if (!envelope.isActive()) { clearCurrentNote(); break; }
            const auto value = std::sin(phase) * level * envelope.getNextSample();
            phase = std::fmod(phase + phaseIncrement, juce::MathConstants<float>::twoPi);
            for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
                outputBuffer.addSample(channel, startSample + sample, value);
        }
    }

private:
    juce::ADSR envelope;
    float phase = 0.0f;
    float phaseIncrement = 0.0f;
    float level = 0.0f;
};
}

NightDriftAudioProcessor::NightDriftAudioProcessor()
    : juce::AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    synth.addSound(new TestSound());
    for (int voice = 0; voice < 8; ++voice)
        synth.addVoice(new TestVoice());
}

void NightDriftAudioProcessor::prepareToPlay(double sampleRate, int)
{
    synth.setCurrentPlaybackSampleRate(sampleRate);
}

void NightDriftAudioProcessor::releaseResources() {}

bool NightDriftAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo();
}

void NightDriftAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    synth.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());
}

juce::AudioProcessorEditor* NightDriftAudioProcessor::createEditor()
{
    return new NightDriftAudioProcessorEditor(*this);
}

const juce::String NightDriftAudioProcessor::getName() const { return JucePlugin_Name; }

void NightDriftAudioProcessor::getStateInformation(juce::MemoryBlock&) {}
void NightDriftAudioProcessor::setStateInformation(const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NightDriftAudioProcessor();
}

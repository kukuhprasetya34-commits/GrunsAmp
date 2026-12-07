#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "CircuitModel.h"

class ClassicPreampProcessor : public juce::AudioProcessor
{
public:
    ClassicPreampProcessor();
    ~ClassicPreampProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "GrunsAmp"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 3; }
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    juce::AudioProcessorValueTreeState apvts;

    void loadFactoryPreset (int index);

private:
    circuit::Settings readSettings() const;

    std::array<circuit::Model, 2> models;
    circuit::Settings lastSettings;
    bool settingsValid = false;
    int currentProgram = 0;

    juce::dsp::Oversampling<float> oversampling { 2, 2,
        juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, false };

    juce::SmoothedValue<float> volSmooth, inSmooth, outSmooth;
    std::vector<float> volGain, inGain;
    double sr = 44100.0;

    std::atomic<float> *pInTrim, *pOutTrim, *pPresence, *pAmp, *pOutput, *pHigh, *pRange, *pActive;
    std::array<std::atomic<float>*, 8> pDip;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ClassicPreampProcessor)
};

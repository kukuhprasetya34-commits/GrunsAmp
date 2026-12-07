#pragma once
#include "PluginProcessor.h"

namespace Skin
{
    static const juce::Colour chassisTop { 0xff242424 };
    static const juce::Colour chassisBot { 0xff0c0c0c };
    static const juce::Colour yellow     { 0xfff0c000 };
    static const juce::Colour text       { 0xfff0f0f0 };
    static const juce::Colour dipBlue    { 0xff2f6db5 };
    static const char* const  logo       = "GrunsAmp";
    static const char* const  byline     = "By. Prase Audio Project";
}

class PedalLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool, bool) override;
};

class RangeSwitch : public juce::Component
{
public:
    explicit RangeSwitch (juce::RangedAudioParameter& p);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
private:
    int idx = 1;
    juce::ParameterAttachment att;
};

class ClassicPreampEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit ClassicPreampEditor (ClassicPreampProcessor&);
    ~ClassicPreampEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using BA = juce::AudioProcessorValueTreeState::ButtonAttachment;

    struct Knob { juce::Slider s; juce::String label; std::unique_ptr<SA> att; };

    ClassicPreampProcessor& proc;
    PedalLookAndFeel lnf;
    std::array<Knob, 4> knobs;
    std::array<Knob, 2> trims;
    std::array<juce::ToggleButton, 8> dips;
    std::array<std::unique_ptr<BA>, 8> dipAtt;
    juce::ToggleButton foot;
    std::unique_ptr<BA> footAtt;
    std::unique_ptr<RangeSwitch> range;

    juce::ComboBox presetBox;
    void presetChanged();

    bool ledOn = true;
    juce::Image bg;
    void buildBackground();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ClassicPreampEditor)
};

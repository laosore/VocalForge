#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class VocalForgeEditor : public juce::AudioProcessorEditor
{
public:
    explicit VocalForgeEditor (VocalForgeProcessor&);
    ~VocalForgeEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    VocalForgeProcessor& proc;

    juce::ComboBox   presetBox;
    juce::TextEditor promptInput;
    juce::TextButton applyTextBtn { "Apply Text" };
    juce::TextButton resetBtn     { "Reset" };
    juce::Label      statusLabel;

    struct ParamSlider
    {
        juce::Slider slider;
        juce::Label  label;
        std::function<void (float)> setter;
        std::function<float()> getter;
    };
    std::vector<std::unique_ptr<ParamSlider>> sliders;

    void rebuildSliders();
    void syncSlidersFromChain();
    void applyPreset (const juce::String& name);
    void applyPrompt();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalForgeEditor)
};

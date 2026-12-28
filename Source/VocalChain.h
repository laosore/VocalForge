#pragma once
#include <JuceHeader.h>

class VocalChain
{
public:
    struct Params
    {
        float lowCut      = 0.30f;
        float deEssAmount = 0.40f;
        float compAmount  = 0.50f;
        float satDrive    = 0.25f;
        float airGain     = 0.40f;
        float width       = 0.50f;
        float delayMix    = 0.15f;
        float reverbMix   = 0.20f;
        float outputGain  = 0.50f;
    };

    Params params;

    VocalChain();
    void prepare (double sampleRate, int samplesPerBlock, int numChannels);
    void reset();
    void process (juce::AudioBuffer<float>& buffer);

private:
    double sr = 44100.0;

    juce::dsp::IIR::Filter<float> lowCutL, lowCutR;
    juce::dsp::IIR::Filter<float> airL, airR;
    juce::dsp::IIR::Filter<float> deEssHP_L, deEssHP_R;

    float deEssEnvL = 0.0f, deEssEnvR = 0.0f;
    float compEnvL  = 0.0f, compEnvR  = 0.0f;

    juce::Reverb reverb;

    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delayL, delayR;

    void updateFilters();
    float saturate (float x, float drive);
};

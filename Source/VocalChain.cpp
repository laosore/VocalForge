#include "VocalChain.h"

VocalChain::VocalChain()
    : delayL (96000), delayR (96000)
{
    updateFilters();
}

void VocalChain::prepare (double sampleRate, int samplesPerBlock, int numChannels)
{
    sr = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate,
                                   (juce::uint32) samplesPerBlock,
                                   (juce::uint32) numChannels };

    lowCutL.prepare (spec); lowCutR.prepare (spec);
    airL.prepare (spec);    airR.prepare (spec);
    deEssHP_L.prepare (spec); deEssHP_R.prepare (spec);

    delayL.prepare (spec); delayR.prepare (spec);
    delayL.setMaximumDelayInSamples ((int) (sr * 0.5));
    delayR.setMaximumDelayInSamples ((int) (sr * 0.5));

    reverb.setSampleRate (sampleRate);

    updateFilters();
    reset();
}

void VocalChain::reset()
{
    lowCutL.reset(); lowCutR.reset();
    airL.reset(); airR.reset();
    deEssHP_L.reset(); deEssHP_R.reset();
    delayL.reset(); delayR.reset();
    deEssEnvL = deEssEnvR = 0.0f;
    compEnvL = compEnvR = 0.0f;
}

void VocalChain::updateFilters()
{
    float lcHz = 20.0f + params.lowCut * 480.0f;
    auto lcCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighPass (sr, lcHz, 0.707f);
    *lowCutL.coefficients = *lcCoeffs;
    *lowCutR.coefficients = *lcCoeffs;

    float airDb = params.airGain * 10.0f;
    auto airCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighShelf (
        sr, 10000.0f, 0.707f, juce::Decibels::decibelsToGain (airDb));
    *airL.coefficients = *airCoeffs;
    *airR.coefficients = *airCoeffs;

    auto deEssCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighPass (sr, 5500.0f, 0.707f);
    *deEssHP_L.coefficients = *deEssCoeffs;
    *deEssHP_R.coefficients = *deEssCoeffs;
}

float VocalChain::saturate (float x, float drive)
{
    float d = 1.0f + drive * 12.0f;
    return std::tanh (x * d) / std::tanh (d);
}

void VocalChain::process (juce::AudioBuffer<float>& buffer)
{
    if (buffer.getNumChannels() < 2) return;
    updateFilters();

    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    int n = buffer.getNumSamples();

    float deEssAmt = params.deEssAmount;
    float deEssAtk = std::exp (-1.0f / (0.001f * (float) sr));
    float deEssRel = std::exp (-1.0f / (0.050f * (float) sr));

    float compRatio    = 1.0f + params.compAmount * 7.0f;
    float compThreshDb = -6.0f - params.compAmount * 12.0f;
    float compAtk      = std::exp (-1.0f / (0.005f * (float) sr));
    float compRel      = std::exp (-1.0f / (0.100f * (float) sr));
    float compMakeup   = juce::Decibels::decibelsToGain (params.compAmount * 4.0f);

    int delaySamples = (int) (sr * 0.125 * (0.5 + params.delayMix));
    delayL.setDelay ((float) delaySamples);
    delayR.setDelay ((float) delaySamples * 1.5f);

    for (int i = 0; i < n; ++i)
    {
        float xl = lowCutL.processSample (L[i]);
        float xr = lowCutR.processSample (R[i]);

        // De-esser
        float hfL = std::abs (deEssHP_L.processSample (xl));
        float hfR = std::abs (deEssHP_R.processSample (xr));
        deEssEnvL = (hfL > deEssEnvL) ? deEssAtk * deEssEnvL + (1 - deEssAtk) * hfL
                                      : deEssRel * deEssEnvL + (1 - deEssRel) * hfL;
        deEssEnvR = (hfR > deEssEnvR) ? deEssAtk * deEssEnvR + (1 - deEssAtk) * hfR
                                      : deEssRel * deEssEnvR + (1 - deEssRel) * hfR;
        float thr = 0.05f;
        if (deEssEnvL > thr) xl *= (thr + (deEssEnvL - thr) * (1 - deEssAmt * 0.8f)) / deEssEnvL;
        if (deEssEnvR > thr) xr *= (thr + (deEssEnvR - thr) * (1 - deEssAmt * 0.8f)) / deEssEnvR;

        // Compressor
        auto comp = [&](float x, float& env) -> float
        {
            float a = std::abs (x);
            env = (a > env) ? compAtk * env + (1 - compAtk) * a
                            : compRel * env + (1 - compRel) * a;
            float envDb = juce::Decibels::gainToDecibels (env + 1e-9f);
            float overDb = envDb - compThreshDb;
            if (overDb > 0.0f)
            {
                float gainRedDb = overDb * (1.0f - 1.0f / compRatio);
                x *= juce::Decibels::decibelsToGain (-gainRedDb);
            }
            return x * compMakeup;
        };
        xl = comp (xl, compEnvL);
        xr = comp (xr, compEnvR);

        // Saturator
        xl = saturate (xl, params.satDrive);
        xr = saturate (xr, params.satDrive);

        // Air
        xl = airL.processSample (xl);
        xr = airR.processSample (xr);

        // Delay
        float dL = delayL.popSample (0);
        float dR = delayR.popSample (1);
        delayL.pushSample (0, xl + dL * 0.30f);
        delayR.pushSample (1, xr + dR * 0.30f);
        xl += dL * params.delayMix;
        xr += dR * params.delayMix;

        L[i] = xl;
        R[i] = xr;
    }

    // Reverb
    juce::Reverb::Parameters rp;
    rp.roomSize = 0.4f + params.reverbMix * 0.5f;
    rp.damping  = 0.5f;
    rp.wetLevel = params.reverbMix;
    rp.dryLevel = 1.0f;
    reverb.setParameters (rp);
    reverb.processStereo (L, R, n);

    // Width
    float w = params.width * 2.0f;
    for (int i = 0; i < n; ++i)
    {
        float m = 0.5f * (L[i] + R[i]);
        float s = 0.5f * (L[i] - R[i]) * w;
        L[i] = m + s;
        R[i] = m - s;
    }

    // Output
    float outGain = juce::Decibels::decibelsToGain (-18.0f + params.outputGain * 24.0f);
    buffer.applyGain (outGain);
}

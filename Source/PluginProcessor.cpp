#include "PluginProcessor.h"
#include "PluginEditor.h"

VocalForgeProcessor::VocalForgeProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{}

void VocalForgeProcessor::prepareToPlay (double sr, int block)
{
    chain.prepare (sr, block, 2);
}

void VocalForgeProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    chain.process (buffer);
}

juce::AudioProcessorEditor* VocalForgeProcessor::createEditor()
{
    return new VocalForgeEditor (*this);
}

void VocalForgeProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto* obj = new juce::DynamicObject();
    auto& p = chain.params;
    obj->setProperty ("lowCut",      p.lowCut);
    obj->setProperty ("deEssAmount", p.deEssAmount);
    obj->setProperty ("compAmount",  p.compAmount);
    obj->setProperty ("satDrive",    p.satDrive);
    obj->setProperty ("airGain",     p.airGain);
    obj->setProperty ("width",       p.width);
    obj->setProperty ("delayMix",    p.delayMix);
    obj->setProperty ("reverbMix",   p.reverbMix);
    obj->setProperty ("outputGain",  p.outputGain);
    juce::MemoryOutputStream out (dest, false);
    juce::JSON::writeToStream (out, juce::var (obj));
}

void VocalForgeProcessor::setStateInformation (const void* data, int size)
{
    auto json = juce::JSON::parse (juce::String::fromUTF8 ((const char*) data, size));
    auto* obj = json.getDynamicObject();
    if (!obj) return;
    auto get = [&](const char* k, float def)
    {
        return obj->hasProperty (k) ? (float) (double) obj->getProperty (k) : def;
    };
    auto& p = chain.params;
    p.lowCut      = get ("lowCut",      p.lowCut);
    p.deEssAmount = get ("deEssAmount", p.deEssAmount);
    p.compAmount  = get ("compAmount",  p.compAmount);
    p.satDrive    = get ("satDrive",    p.satDrive);
    p.airGain     = get ("airGain",     p.airGain);
    p.width       = get ("width",       p.width);
    p.delayMix    = get ("delayMix",    p.delayMix);
    p.reverbMix   = get ("reverbMix",   p.reverbMix);
    p.outputGain  = get ("outputGain",  p.outputGain);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VocalForgeProcessor();
}

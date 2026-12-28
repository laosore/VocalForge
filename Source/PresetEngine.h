#pragma once
#include <JuceHeader.h>
#include "VocalChain.h"
#include <vector>

class PresetEngine
{
public:
    struct Preset
    {
        juce::String name;
        VocalChain::Params params;
    };

    static const std::vector<Preset>& all();
    static int indexByName (const juce::String& name);
    static VocalChain::Params fromText (const juce::String& text);
    static juce::String matchedInfo (const juce::String& text);
};

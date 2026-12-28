#include "PluginEditor.h"
#include "PresetEngine.h"

VocalForgeEditor::VocalForgeEditor (VocalForgeProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setSize (560, 620);

    // Presets
    int pid = 1;
    for (auto& pr : PresetEngine::all())
        presetBox.addItem (pr.name, pid++);
    presetBox.setSelectedId (1, juce::dontSendNotification);
    presetBox.onChange = [this]()
    {
        applyPreset (presetBox.getText());
    };
    addAndMakeVisible (presetBox);

    // Prompt
    promptInput.setMultiLine (false);
    promptInput.setReturnKeyStartsNewLine (false);
    promptInput.onReturnKey = [this] { applyPrompt(); };
    promptInput.setTextToShowWhenEmpty (
        "Опиши: «тёмный трэп», «мягкая баллада», «больше ревера»...",
        juce::Colours::grey);
    promptInput.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff2a2a2a));
    promptInput.setColour (juce::TextEditor::textColourId, juce::Colours::white);
    addAndMakeVisible (promptInput);

    applyTextBtn.onClick = [this] { applyPrompt(); };
    addAndMakeVisible (applyTextBtn);

    resetBtn.onClick = [this] { applyPreset ("Pop Clean"); };
    addAndMakeVisible (resetBtn);

    statusLabel.setColour (juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible (statusLabel);

    rebuildSliders();
}

void VocalForgeEditor::rebuildSliders()
{
    struct Def { const char* name; std::function<void(float)> s; std::function<float()> g; };
    std::vector<Def> defs = {
        { "Low Cut",    [this](float v){ proc.chain.params.lowCut      = v; }, [this]{ return proc.chain.params.lowCut; } },
        { "De-Ess",     [this](float v){ proc.chain.params.deEssAmount = v; }, [this]{ return proc.chain.params.deEssAmount; } },
        { "Comp",       [this](float v){ proc.chain.params.compAmount  = v; }, [this]{ return proc.chain.params.compAmount; } },
        { "Saturate",   [this](float v){ proc.chain.params.satDrive    = v; }, [this]{ return proc.chain.params.satDrive; } },
        { "Air",        [this](float v){ proc.chain.params.airGain     = v; }, [this]{ return proc.chain.params.airGain; } },
        { "Width",      [this](float v){ proc.chain.params.width       = v; }, [this]{ return proc.chain.params.width; } },
        { "Delay",      [this](float v){ proc.chain.params.delayMix    = v; }, [this]{ return proc.chain.params.delayMix; } },
        { "Reverb",     [this](float v){ proc.chain.params.reverbMix   = v; }, [this]{ return proc.chain.params.reverbMix; } },
        { "Output",     [this](float v){ proc.chain.params.outputGain  = v; }, [this]{ return proc.chain.params.outputGain; } },
    };

    for (auto& d : defs)
    {
        auto ps = std::make_unique<ParamSlider>();
        ps->setter = d.s;
        ps->getter = d.g;

        ps->label.setText (d.name, juce::dontSendNotification);
        ps->label.setColour (juce::Label::textColourId, juce::Colours::white);
        ps->label.setJustificationType (juce::Justification::centredRight);
        addAndMakeVisible (ps->label);

        ps->slider.setRange (0.0, 1.0, 0.001);
        ps->slider.setSliderStyle (juce::Slider::LinearHorizontal);
        ps->slider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 50, 18);
        ps->slider.onValueChange = [&]()
        {
            ps->setter ((float) ps->slider.getValue());
        };
        addAndMakeVisible (ps->slider);

        sliders.push_back (std::move (ps));
    }

    syncSlidersFromChain();
}

void VocalForgeEditor::syncSlidersFromChain()
{
    for (auto& s : sliders)
    {
        s->slider.setValue (s->getter(), juce::dontSendNotification);
    }
}

void VocalForgeEditor::applyPreset (const juce::String& name)
{
    int idx = PresetEngine::indexByName (name);
    if (idx < 0) return;
    proc.chain.params = PresetEngine::all()[idx].params;
    syncSlidersFromChain();
    statusLabel.setText ("Preset: " + name, juce::dontSendNotification);
}

void VocalForgeEditor::applyPrompt()
{
    auto text = promptInput.getText().trim();
    if (text.isEmpty()) return;

    proc.chain.params = PresetEngine::fromText (text);
    syncSlidersFromChain();

    auto matched = PresetEngine::matchedInfo (text);
    int idx = PresetEngine::indexByName (matched);
    if (idx >= 0) presetBox.setSelectedId (idx + 1, juce::dontSendNotification);

    statusLabel.setText ("Applied: " + matched, juce::dontSendNotification);
    promptInput.clear();
}

void VocalForgeEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff171717));
}

void VocalForgeEditor::resized()
{
    auto r = getLocalBounds().reduced (10);

    // Верхняя панель
    auto top = r.removeFromTop (30);
    presetBox.setBounds (top.removeFromLeft (200));
    statusLabel.setBounds (top.reduced (10, 0));

    // Строка промта
    r.removeFromTop (6);
    auto promptRow = r.removeFromTop (30);
    applyTextBtn.setBounds (promptRow.removeFromRight (100));
    resetBtn.setBounds (promptRow.removeFromRight (70).reduced (4, 0));
    promptInput.setBounds (promptRow);

    // Слайдеры
    r.removeFromTop (10);
    int rowH = 32;
    for (auto& s : sliders)
    {
        auto row = r.removeFromTop (rowH);
        s->label.setBounds (row.removeFromLeft (90));
        s->slider.setBounds (row);
    }
}

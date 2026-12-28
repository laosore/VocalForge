#include "PresetEngine.h"

const std::vector<PresetEngine::Preset>& PresetEngine::all()
{
    static const std::vector<Preset> presets = {
        // ===== Базовые стилевые пресеты =====
        { "Pop Clean",      { 0.35f, 0.55f, 0.55f, 0.15f, 0.55f, 0.55f, 0.10f, 0.15f, 0.60f } },
        { "Bright Pop",     { 0.40f, 0.50f, 0.60f, 0.20f, 0.75f, 0.60f, 0.15f, 0.25f, 0.65f } },
        { "Warm Ballad",    { 0.15f, 0.35f, 0.45f, 0.30f, 0.25f, 0.50f, 0.10f, 0.35f, 0.55f } },
        { "Dark Trap",      { 0.20f, 0.40f, 0.65f, 0.55f, 0.15f, 0.55f, 0.25f, 0.30f, 0.55f } },
        { "Cloud Rap",      { 0.25f, 0.60f, 0.55f, 0.35f, 0.30f, 0.70f, 0.35f, 0.55f, 0.50f } },
        { "Drill",          { 0.35f, 0.55f, 0.75f, 0.40f, 0.45f, 0.50f, 0.10f, 0.15f, 0.60f } },
        { "R&B Smooth",     { 0.25f, 0.40f, 0.45f, 0.20f, 0.55f, 0.65f, 0.20f, 0.30f, 0.55f } },
        { "Hip-Hop Dry",    { 0.35f, 0.60f, 0.55f, 0.25f, 0.50f, 0.50f, 0.05f, 0.05f, 0.60f } },
        { "Whisper / ASMR", { 0.10f, 0.30f, 0.30f, 0.10f, 0.40f, 0.55f, 0.15f, 0.25f, 0.50f } },
        { "Lo-Fi",          { 0.25f, 0.45f, 0.60f, 0.55f, 0.10f, 0.45f, 0.30f, 0.35f, 0.45f } },
        { "Radio Ready",    { 0.35f, 0.65f, 0.65f, 0.25f, 0.60f, 0.55f, 0.05f, 0.10f, 0.65f } },
        { "Aggressive",     { 0.30f, 0.55f, 0.80f, 0.65f, 0.50f, 0.50f, 0.10f, 0.20f, 0.65f } },

        // ===== Российские артисты =====
        { "MADK1D",         { 0.25f, 0.45f, 0.70f, 0.60f, 0.45f, 0.50f, 0.10f, 0.15f, 0.60f } },
        { "TEWIQ",          { 0.20f, 0.50f, 0.75f, 0.70f, 0.35f, 0.55f, 0.15f, 0.25f, 0.60f } },
        { "Тёмный принц",   { 0.10f, 0.35f, 0.60f, 0.50f, 0.10f, 0.45f, 0.20f, 0.45f, 0.50f } },
        { "9mice",          { 0.30f, 0.55f, 0.70f, 0.45f, 0.50f, 0.55f, 0.15f, 0.25f, 0.60f } },
        { "Kai Angel",      { 0.35f, 0.50f, 0.55f, 0.20f, 0.65f, 0.80f, 0.20f, 0.35f, 0.55f } },
        { "Пошлая Молли",   { 0.15f, 0.40f, 0.60f, 0.35f, 0.55f, 0.60f, 0.10f, 0.20f, 0.60f } },
        { "Егор Крид",      { 0.20f, 0.35f, 0.45f, 0.15f, 0.50f, 0.55f, 0.15f, 0.30f, 0.55f } },
        { "FORTUNA 812",    { 0.15f, 0.45f, 0.65f, 0.55f, 0.20f, 0.50f, 0.10f, 0.20f, 0.55f } },
        { "Jupi",           { 0.25f, 0.40f, 0.50f, 0.25f, 0.55f, 0.60f, 0.20f, 0.40f, 0.55f } },
        { "Paranoia",       { 0.30f, 0.45f, 0.55f, 0.20f, 0.55f, 0.55f, 0.15f, 0.30f, 0.55f } }
    };
    return presets;
}

int PresetEngine::indexByName (const juce::String& name)
{
    auto& all = PresetEngine::all();
    for (size_t i = 0; i < all.size(); ++i)
        if (all[i].name == name) return (int) i;
    return -1;
}

juce::String PresetEngine::matchedInfo (const juce::String& text)
{
    auto s = text.toLowerCase();

    // ===== Артисты =====
    if (s.contains ("madk1d") || s.contains ("мадкид") || s.contains ("мадк1д")) return "MADK1D";
    if (s.contains ("tewiq")  || s.contains ("тевик") || s.contains ("тэвик"))  return "TEWIQ";
    if (s.contains ("тёмный принц") || s.contains ("темный принц") || s.contains ("dark prince")) return "Тёмный принц";
    if (s.contains ("9mice")  || s.contains ("9 майс") || s.contains ("найн майс")) return "9mice";
    if (s.contains ("kai angel") || s.contains ("кай энджел") || s.contains ("кай ангел")) return "Kai Angel";
    if (s.contains ("пошлая молли") || s.contains ("пошлой молли") || s.contains ("пошлая")) return "Пошлая Молли";
    if (s.contains ("егор крид") || s.contains ("егор") || s.contains ("крид")) return "Егор Крид";
    if (s.contains ("fortuna") || s.contains ("фортуна") || s.contains ("812")) return "FORTUNA 812";
    if (s.contains ("jupi")   || s.contains ("юпи"))   return "Jupi";
    if (s.contains ("paranoia") || s.contains ("паранойя")) return "Paranoia";

    // ===== Стили =====
    if (s.contains ("тепл") || s.contains ("warm") || s.contains ("баллад") || s.contains ("ballad")) return "Warm Ballad";
    if (s.contains ("ярк")  || s.contains ("bright"))   return "Bright Pop";
    if (s.contains ("поп")  || s.contains ("pop"))      return "Pop Clean";
    if (s.contains ("тёмн") || s.contains ("темн") || s.contains ("dark") || s.contains ("трэп") || s.contains ("trap")) return "Dark Trap";
    if (s.contains ("облак")|| s.contains ("cloud"))    return "Cloud Rap";
    if (s.contains ("дрилл")|| s.contains ("drill"))    return "Drill";
    if (s.contains ("r&b")  || s.contains ("rnb") || s.contains ("рнб") || s.contains ("smooth")) return "R&B Smooth";
    if (s.contains ("рэп")  || s.contains ("rap") || s.contains ("hip-hop") || s.contains ("хип-хоп")) return "Hip-Hop Dry";
    if (s.contains ("шёпот")|| s.contains ("шепот") || s.contains ("whisper") || s.contains ("asmr")) return "Whisper / ASMR";
    if (s.contains ("лоу-фай") || s.contains ("лоу фай") || s.contains ("lofi") || s.contains ("lo-fi")) return "Lo-Fi";
    if (s.contains ("радио")|| s.contains ("radio") || s.contains ("master")) return "Radio Ready";
    if (s.contains ("агресс")|| s.contains ("aggressive") || s.contains ("louder")) return "Aggressive";

    return "Pop Clean";
}

VocalChain::Params PresetEngine::fromText (const juce::String& text)
{
    auto name = matchedInfo (text);
    int idx = indexByName (name);
    VocalChain::Params p = (idx >= 0) ? all()[idx].params : all()[0].params;

    auto s = text.toLowerCase();

    // Модификаторы поверх пресета
    if (s.contains ("ревер") || s.contains ("reverb"))  p.reverbMix = juce::jmin (1.0f, p.reverbMix + 0.25f);
    if (s.contains ("меньше ревер") || s.contains ("less reverb")) p.reverbMix = juce::jmax (0.0f, p.reverbMix - 0.20f);
    if (s.contains ("диле") || s.contains ("delay"))    p.delayMix = juce::jmin (1.0f, p.delayMix + 0.20f);
    if (s.contains ("сух")  || s.contains ("dry"))      { p.reverbMix *= 0.3f; p.delayMix *= 0.3f; }
    if (s.contains ("широ") || s.contains ("wide"))     p.width = 0.90f;
    if (s.contains ("моно") || s.contains ("mono"))     p.width = 0.0f;
    if (s.contains ("шипящ")|| s.contains ("ess"))      p.deEssAmount = 0.85f;
    if (s.contains ("сатур")|| s.contains ("dist") || s.contains ("грязн")) p.satDrive = 0.75f;
    if (s.contains ("чист") || s.contains ("clean"))    p.satDrive = 0.05f;
    if (s.contains ("громк")|| s.contains ("louder"))   { p.compAmount = 0.75f; p.outputGain = 0.65f; }
    if (s.contains ("тих")  || s.contains ("quieter"))  p.outputGain = 0.35f;

       float* ptrs[] = { &p.lowCut, &p.deEssAmount, &p.compAmount, &p.satDrive,
                      &p.airGain, &p.width, &p.delayMix, &p.reverbMix, &p.outputGain };
    for (auto* v : ptrs)
        *v = juce::jlimit (0.0f, 1.0f, *v);

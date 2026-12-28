#pragma once

#include <juce_core/juce_core.h>

namespace barulheira
{
/** For searching: small letters without accents. */
inline juce::String plain (const juce::String& text)
{
    // Capitals too, because toLowerCase() leaves those with accents alone on some systems.
    static const auto from = juce::String::fromUTF8 ("áàâãäéèêëíìîïóòôõöúùûüçñÁÀÂÃÄÉÈÊËÍÌÎÏÓÒÔÕÖÚÙÛÜÇÑ"), to = juce::String ("aaaaaeeeeiiiiooooouuuucnaaaaaeeeeiiiiooooouuuucn");
    return text.toLowerCase().replaceCharacters (from, to);
}

/** Whether each word of what was typed is somewhere in the text. */
inline bool containsWords (const juce::String& text, const juce::String& typed)
{
    const auto all = plain (text);
    for (const auto& word : juce::StringArray::fromTokens (plain (typed), " ", {}))
        if (! all.contains (word))
            return false;
    return true;
}
}

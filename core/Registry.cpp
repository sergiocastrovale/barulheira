#include "Board.h"
#include "Speed.h"

#if JUCE_WINDOWS
 #include <windows.h>
#endif

#if BARULHEIRA_HAS_FAST
namespace barulheira_fast
{
std::vector<barulheira::AmpType> everyAmp();
std::vector<barulheira::PedalType> everyPedal();
}
#endif

namespace barulheira
{
std::vector<AmpType> everyAmp();
std::vector<PedalType> everyPedal();

namespace
{
bool canRunFastCircuits()
{
   #if ! BARULHEIRA_HAS_FAST
    return false;
   #elif JUCE_WINDOWS
    // Also false if Windows has been told not to use AVX, which JUCE does not notice.
    return IsProcessorFeaturePresent (PF_AVX2_INSTRUCTIONS_AVAILABLE) && juce::SystemStats::hasFMA3();
   #else
    return juce::SystemStats::hasAVX2() && juce::SystemStats::hasFMA3();
   #endif
}

template <typename Type>
std::vector<Type> join (std::vector<Type> plain, const std::vector<Type>& fast)
{
    for (size_t i = 0; i < fast.size(); ++i)
        plain[i].create.fast = fast[i].create.plain;

    return plain;
}
}

bool& useFastCircuits()
{
    static auto use = canRunFastCircuits();
    return use;
}

#if BARULHEIRA_HAS_FAST
const std::vector<AmpType>& ampTypes()
{
    static const auto types = join (everyAmp(), barulheira_fast::everyAmp());
    return types;
}

const std::vector<PedalType>& pedalTypes()
{
    static const auto types = join (everyPedal(), barulheira_fast::everyPedal());
    return types;
}
#else
const std::vector<AmpType>& ampTypes()
{
    static const auto types = everyAmp();
    return types;
}

const std::vector<PedalType>& pedalTypes()
{
    static const auto types = everyPedal();
    return types;
}
#endif

const AmpType* findAmpType (const juce::String& id)
{
    for (const auto& type : ampTypes())
        if (type.id == id)
            return &type;

    return nullptr;
}
}

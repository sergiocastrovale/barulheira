#include "Amp.h"

#include "Trovoada.h"

namespace barulheira
{
// To add an amp: one folder in amps/, and one line here. The first one is in every new project.
const std::vector<AmpType>& ampTypes()
{
    static const std::vector<AmpType> types { Trovoada::type() };
    return types;
}

const AmpType* findAmpType (const juce::String& id)
{
    for (const auto& type : ampTypes())
        if (type.id == id)
            return &type;

    return nullptr;
}
}

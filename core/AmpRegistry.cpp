#include "Amp.h"

#include "Baile.h"
#include "Bloco.h"
#include "Cordel.h"
#include "Estrela.h"
#include "Gelo.h"
#include "Lava.h"
#include "Marco.h"
#include "Maresia.h"
#include "Motim.h"
#include "Olhar.h"
#include "Palito.h"
#include "Protesto.h"
#include "Quintal.h"
#include "Sino.h"
#include "Trovoada.h"
#include "Vidro.h"

namespace barulheira
{
// To add an amp: one folder in amps/, and one line here. The first one is in every new project.
const std::vector<AmpType>& ampTypes()
{
    static const std::vector<AmpType> types { Trovoada::type(), Protesto::type(), Vidro::type(), Maresia::type(), Quintal::type(), Sino::type(), Palito::type(),
                                              Lava::type(), Bloco::type(), Motim::type(), Marco::type(), Estrela::type(),
                                              Cordel::type(), Olhar::type(), Baile::type(), Gelo::type() };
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

#include "Amp.h"

#include "Banco2C.h"
#include "BancoEstrelado.h"
#include "BomSilva.h"
#include "Ervilha5150.h"
#include "Feiticeiro002.h"
#include "FendaDupla.h"
#include "FendaPrincipe.h"
#include "FendaVibrante.h"
#include "FritoBE100.h"
#include "Helena5150.h"
#include "Marechal2203.h"
#include "Marechal2205.h"
#include "OrlandoJC120.h"
#include "SemIgual30.h"
#include "Solnado100.h"
#include "Voz30.h"

namespace barulheira
{
// To add an amp: one folder in amps/, and one line here. The first one is in every new project.
const std::vector<AmpType>& ampTypes()
{
    static const std::vector<AmpType> types { Marechal2203::type(), Marechal2205::type(), FendaDupla::type(), FendaVibrante::type(), FendaPrincipe::type(), Voz30::type(),
                                              SemIgual30::type(), Solnado100::type(), Ervilha5150::type(), Helena5150::type(), Banco2C::type(),
                                              BancoEstrelado::type(), Feiticeiro002::type(), FritoBE100::type(), BomSilva::type(), OrlandoJC120::type() };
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

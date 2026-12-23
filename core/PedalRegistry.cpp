#include "Board.h"

#include "Aperto.h"
#include "Bruto.h"
#include "Crista.h"
#include "Fado.h"
#include "Feitio.h"
#include "Hairy.h"
#include "Neblina.h"
#include "Saudade.h"
#include "Turbina.h"

namespace barulheira
{
// To add a pedal: one folder in pedals/, and one line here. This is also their order on a new board.
const std::vector<PedalType>& pedalTypes()
{
    static const std::vector<PedalType> types { Aperto::type(),
                                                Crista::type(),
                                                Fado::type(),
                                                Bruto::type(),
                                                Hairy::type(),
                                                Turbina::type(),
                                                Saudade::type(),
                                                Neblina::type(),
                                                Feitio::type() };
    return types;
}
}

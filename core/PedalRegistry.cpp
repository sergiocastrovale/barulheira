#include "Board.h"

#include "Abismo.h"
#include "Aperto.h"
#include "Bruto.h"
#include "Crista.h"
#include "Deriva.h"
#include "Enxame.h"
#include "Espiral.h"
#include "Eterno.h"
#include "Fado.h"
#include "Feitio.h"
#include "Ferrugem.h"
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
                                                Abismo::type(),
                                                Crista::type(),
                                                Fado::type(),
                                                Ferrugem::type(),
                                                Bruto::type(),
                                                Hairy::type(),
                                                Enxame::type(),
                                                Turbina::type(),
                                                Espiral::type(),
                                                Deriva::type(),
                                                Eterno::type(),
                                                Saudade::type(),
                                                Neblina::type(),
                                                Feitio::type() };
    return types;
}
}

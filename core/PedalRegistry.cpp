#include "Board.h"

#include "Abismo.h"
#include "Aperto.h"
#include "Bruto.h"
#include "Crista.h"
#include "Enxame.h"
#include "Espiral.h"
#include "Fado.h"
#include "Feitio.h"
#include "Ferrugem.h"
#include "Neblina.h"
#include "Pelo.h"
#include "Quimera.h"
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
                                                Quimera::type(),
                                                Fado::type(),
                                                Ferrugem::type(),
                                                Bruto::type(),
                                                Pelo::type(),
                                                Enxame::type(),
                                                Turbina::type(),
                                                Espiral::type(),
                                                Saudade::type(),
                                                Neblina::type(),
                                                Feitio::type() };
    return types;
}
}

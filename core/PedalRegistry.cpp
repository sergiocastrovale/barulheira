#include "Board.h"

#include "Aperto.h"
#include "Hairy.h"

namespace barulheira
{
// To add a pedal: one folder in pedals/, and one line here.
const std::vector<PedalType>& pedalTypes()
{
    static const std::vector<PedalType> types { Aperto::type(),
                                                Hairy::type() };
    return types;
}
}

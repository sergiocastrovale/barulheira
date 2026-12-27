#include "Pedal.h"

#include "Abismo.h"
#include "Abraco.h"
#include "Alicerce.h"
#include "Aperto.h"
#include "Beira.h"
#include "Birra.h"
#include "Bisturi.h"
#include "Brasa.h"
#include "Bruto.h"
#include "Campainha.h"
#include "Careta.h"
#include "Catavento.h"
#include "Conjunto.h"
#include "Coro.h"
#include "Crista.h"
#include "Dezena.h"
#include "Enxame.h"
#include "Espiral.h"
#include "Estopa.h"
#include "Fado.h"
#include "Faisca.h"
#include "Feitio.h"
#include "Ferrugem.h"
#include "Grito.h"
#include "Impulso.h"
#include "Joia.h"
#include "Labareda.h"
#include "Lembranca.h"
#include "Mare.h"
#include "Miau.h"
#include "Microbio.h"
#include "Neblina.h"
#include "Noventa.h"
#include "Nuvens.h"
#include "Orbita.h"
#include "Pelo.h"
#include "Quimera.h"
#include "Remoinho.h"
#include "Saudade.h"
#include "Serra.h"
#include "Torto.h"
#include "Turbina.h"

namespace barulheira
{
std::vector<PedalType> everyPedal();

// To add a pedal: one folder in pedals/, and one line here. Their order is that of the signal: a pedal that is added goes where it stands here.
std::vector<PedalType> everyPedal()
{
    return { Aperto::type(),
             Abraco::type(),
             Impulso::type(),
             Birra::type(),
             Joia::type(),
             Catavento::type(),
             Miau::type(),
             Careta::type(),
             Torto::type(),
             Abismo::type(),
             Crista::type(),
             Grito::type(),
             Faisca::type(),
             Quimera::type(),
             Fado::type(),
             Brasa::type(),
             Labareda::type(),
             Ferrugem::type(),
             Serra::type(),
             Bruto::type(),
             Estopa::type(),
             Alicerce::type(),
             Pelo::type(),
             Dezena::type(),
             Bisturi::type(),
             Microbio::type(),
             Campainha::type(),
             Enxame::type(),
             Noventa::type(),
             Remoinho::type(),
             Coro::type(),
             Conjunto::type(),
             Mare::type(),
             Turbina::type(),
             Espiral::type(),
             Saudade::type(),
             Orbita::type(),
             Beira::type(),
             Lembranca::type(),
             Nuvens::type(),
             Neblina::type(),
             Feitio::type() };
}
}

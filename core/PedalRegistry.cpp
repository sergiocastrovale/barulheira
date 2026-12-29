#include "Amor.h"
#include "Dimensao.h"
#include "Pedal.h"

#include "Abismo.h"
#include "Cola.h"
#include "Alicerce.h"
#include "Aperto.h"
#include "Beira.h"
#include "Birra.h"
#include "Bisturi.h"
#include "Brasa.h"
#include "Dado.h"
#include "Demais.h"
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
#include "Gravidade.h"
#include "Fabrica.h"
#include "Fado.h"
#include "Faisca.h"
#include "Fagulha.h"
#include "Feitio.h"
#include "Ferrugem.h"
#include "Grito.h"
#include "Impulso.h"
#include "Joia.h"
#include "Labareda.h"
#include "Lembra.h"
#include "Mare.h"
#include "Miau.h"
#include "Microbio.h"
#include "Neblina.h"
#include "Noventa.h"
#include "Pedrinha.h"
#include "Nuvens.h"
#include "Orbita.h"
#include "Repete.h"
#include "Vaivem.h"
#include "Pelo.h"
#include "Mofo.h"
#include "Quebra.h"
#include "Chefia.h"
#include "Triturador.h"
#include "Quimera.h"
#include "Couteiro.h"
#include "Empurrao.h"
#include "Remoinho.h"
#include "Saudade.h"
#include "Serra.h"
#include "Sosia.h"
#include "Torto.h"
#include "Turbina.h"
#include "Ciclone.h"
#include "Rasga.h"

namespace barulheira
{
std::vector<PedalType> everyPedal();

// To add a pedal: one folder in pedals/, and one line here. Their order is that of the signal: a pedal that is added goes where it stands here.
std::vector<PedalType> everyPedal()
{
    return { Aperto::type(),
             Cola::type(),
             Impulso::type(),
             Birra::type(),
             Joia::type(),
             Catavento::type(),
             Miau::type(),
             Careta::type(),
             Torto::type(),
             Fabrica::type(),
             Abismo::type(),
             Crista::type(),
             Grito::type(),
             Faisca::type(),
             Fagulha::type(),
             Quimera::type(),
             Quebra::type(),
             Chefia::type(),
             Triturador::type(),
             Couteiro::type(),
             Empurrao::type(),
             Rasga::type(),
             Fado::type(),
             Brasa::type(),
             Demais::type(),
             Dado::type(),
             Labareda::type(),
             Ferrugem::type(),
             Serra::type(),
             Bruto::type(),
             Gravidade::type(),
             Alicerce::type(),
             Pelo::type(),
             Mofo::type(),
             Dezena::type(),
             Bisturi::type(),
             Microbio::type(),
             Campainha::type(),
             Enxame::type(),
             Noventa::type(),
             Pedrinha::type(),
             Remoinho::type(),
             Coro::type(),
             Conjunto::type(),
             Mare::type(),
             Dimensao::type(),
             Turbina::type(),
             Ciclone::type(),
             Amor::type(),
             Espiral::type(),
             Saudade::type(),
             Orbita::type(),
             Vaivem::type(),
             Beira::type(),
             Repete::type(),
             Lembra::type(),
             Sosia::type(),
             Nuvens::type(),
             Neblina::type(),
             Feitio::type() };
}
}

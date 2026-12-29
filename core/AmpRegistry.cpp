#include "Amp.h"

#include "Altivo103.h"
#include "AmparoB15.h"
#include "AmparoSVT.h"
#include "Banco2C.h"
#include "BancoIII.h"
#include "Angulo530.h"
#include "BancoDuplo.h"
#include "BancoEstrelado.h"
#include "BancoQuadruplo.h"
#include "BancoV.h"
#include "BancoIV.h"
#include "BomSilva.h"
#include "Ervilha5150.h"
#include "Feiticeiro002.h"
#include "FendaBaixista.h"
#include "FendaGemea.h"
#include "FendaDupla.h"
#include "FendaLuxo.h"
#include "FendaPalco.h"
#include "FendaBaixista100.h"
#include "Prateado1484.h"
#include "Supremo6424.h"
#include "Sol200S.h"
#include "Galego800.h"
#include "FendaPrincipe.h"
#include "FendaTweed.h"
#include "FendaCampea.h"
#include "FendaVibrante.h"
#include "FendaRei.h"
#include "FritoBE100.h"
#include "CarvaoLegado.h"
#include "GasoleoVH4.h"
#include "Helena5150.h"
#include "IdaMP1.h"
#include "Laranja120.h"
#include "Marechal1959.h"
#include "Marechal1987.h"
#include "Marechal1992.h"
#include "Marechal45.h"
#include "Marechal100.h"
#include "MarechalMajor.h"
#include "LenhaSupergrupo.h"
#include "MarechalTres.h"
#include "Marechal2203.h"
#include "Marechal2205.h"
#include "Marechal4140.h"
#include "MarechalJubileu.h"
#include "MarechalJVM.h"
#include "OrlandoJC120.h"
#include "Fenda85.h"
#include "SolBeta.h"
#include "Rendeiro100.h"
#include "PolitomMini.h"
#include "Lesma147.h"
#include "SemIgual30.h"
#include "Solnado100.h"
#include "Voz30.h"

namespace barulheira
{
std::vector<AmpType> everyAmp();

// To add an amp: one folder in amps/, and one line here. The first one is in every new project.
std::vector<AmpType> everyAmp()
{
    return { Marechal2203::type(), Marechal2205::type(), Marechal4140::type(), MarechalJubileu::type(), MarechalJVM::type(), FendaDupla::type(), FendaVibrante::type(), FendaRei::type(), FendaPrincipe::type(), Voz30::type(),
             SemIgual30::type(), Solnado100::type(), Ervilha5150::type(), Helena5150::type(), GasoleoVH4::type(), Banco2C::type(), BancoIII::type(),
             BancoEstrelado::type(), Feiticeiro002::type(), FritoBE100::type(), CarvaoLegado::type(), BomSilva::type(), OrlandoJC120::type(), Fenda85::type(), SolBeta::type(), Rendeiro100::type(), PolitomMini::type(), Lesma147::type(),
             Marechal1959::type(), Marechal1987::type(), Marechal1992::type(), Marechal45::type(), Marechal100::type(), MarechalMajor::type(), LenhaSupergrupo::type(), MarechalTres::type(), FendaBaixista::type(), FendaGemea::type(), FendaTweed::type(), FendaCampea::type(), FendaLuxo::type(), FendaPalco::type(), FendaBaixista100::type(), Prateado1484::type(), Supremo6424::type(), Sol200S::type(), Galego800::type(), BancoDuplo::type(), BancoQuadruplo::type(), BancoV::type(), BancoIV::type(), IdaMP1::type(), Angulo530::type(), Altivo103::type(),
             Laranja120::type(), AmparoB15::type(), AmparoSVT::type() };
}
}

"""SPICE reference for Labareda: the Boss DS-2 Turbo Distortion, after the factory drawing (board 7510952000).

The electronic bypass switches are resistors: those in the way of the signal are closed, and the ones that belong to TURBO
are open or closed as the mode wants.
"""

from reference import audio_taper, create, ohms, pluck, s_taper

NETLIST = """labareda
{source}
Vcc vcc 0 8
Vh half 0 4
R13 in a 10k
C12 a g6 47n
R16 g6 half 1meg
J6 vcc g6 s6 JF
R17 s6 0 4.7k
C15 s6 b 1u
R18 b half 100k
Rq21 b c {closed}
R60 c half 100k
C38 c d 1u
R62 d k 4.7k
D15 k 0 DG
D14 0 k DG
C40 k b22 47n
R63 b22 half 100k
Q22 c22 b22 e22 QN
R65 vcc c22 2.2k
R66 e22 0 1.5k
R67 e22 e67 220
C42 e67 0 10u
C41 c22 t1 2.2n
R64 t1 mix 10k
R69 c22 t2 22k
C43 t2 e23 47n
R70 t2 b23 22k
C44 b23 0 1n
Q23 vcc b23 e23 QN
R72 e23 0 4.7k
C45 e23 t3 22n
R71 t3 half 100k
R68 t3 mix 10k
Rq15 mix g {two}
C39 c22 t4 47n
R61 t4 half 100k
Rq14 t4 g {one}
R49 g half 100k
J16 d16 g s JF
J19 vcc f s JF
R53 s 0 4.7k
R50 vcc d16 2.2k
Q17 c17 d16 vcc QP
C31 d16 c17 1n
R51 c17 0 2.2k
Q18 vcc c17 o QN
R52 o 0 4.7k
C32 f o 100p
R54 f leg 1k
C33 leg 0 220n
D9 f x DS
D8 x f DS
C34 x y 2.2n
R56 y o 1meg
Rq20 y o {one}
R55 f v 1k
Rv1 v o {dist}
C35 o m 10u
R57 m n 4.7k
D11 n 0 DS
D12 0 n DS
C36 n hi 10u
R58 hi w 15k
R59 hi p3 1k
Rv2a p3 p2 {high}
Rv2b p2 p1 {low}
C37 p2 w 6.8n
R45 p1 c13 4.7k
R46 w c13 33k
C30 w b13 10u
R48 vcc b13 150k
R35 b13 0 150k
C29 b13 c13 470p
Q13 c13 b13 e13 QN
R47 vcc c13 4.7k
R34 e13 0 4.7k
C22 e13 0 10u
R33 c13 mid 22k
R44 mid b12 22k
C28 c13 b12 4.7n
R32 mid s10 1meg
Rq10 mid s10 {one}
C21 s10 0 10n
Q12 vcc b12 e12 QN
R43 e12 0 4.7k
R42 e12 lp 10k
C26 lp 0 1n
R41 lp l2 10k
C25 l2 0 6.8n
C27 lp top 10u
Rv3a top wip {up}
Rv3b wip 0 {down}
C9 wip z 1u
R11 z half 100k
Rq4 z z2 {closed}
R36 z2 half 100k
C23 z2 b11 1u
R37 b11 half 100k
Q11 vcc b11 e11 QN
R38 e11 0 4.7k
C24 e11 o2 1u
R39 o2 0 100k
R40 o2 out 1k
Rnext out 0 1meg
.model JF NJF(VTO=-0.55 BETA=13.6m {fet})
.model QN NPN(IS=2e-14 BF=300 {npn})
.model QP PNP(IS=2e-14 BF=300 BR=4 VAF=100 {pnp})
.model DS D(IS=2.52n N=1.752 {silicon})
.model DG D(IS=0.3u N=1.5 {germanium})
"""

SIMPLE = dict(fet="", npn="BR=4 VAF=100", pnp="", silicon="", germanium="")
FULL = dict(fet="LAMBDA=5m RD=10 RS=10 CGS=13p CGD=3p", npn="BR=4 VAF=100 RB=50 RE=0.3 RC=1 TF=0.5n TR=10n CJE=10p CJC=3.5p",
            pnp="RB=50 RE=0.3 RC=1 TF=0.5n TR=10n CJE=10p CJC=7p", silicon="RS=0.6 TT=4n CJO=2p", germanium="RS=5 CJO=1p")

CLOSED = 300        # ohms of a 2SK118-Y that is on


def build(models, source, level, tone, dist, turbo):
    """level, tone, dist: knobs 0...1. turbo: 1 or 2."""
    return NETLIST.format(source=source, **models, closed=CLOSED, one=CLOSED if turbo == 1 else "1g", two=CLOSED if turbo == 2 else "1g",
                          dist=ohms(250e3 * audio_taper(dist)), high=ohms(100e3 * (1 - s_taper(tone))), low=ohms(100e3 * s_taper(tone)),
                          up=ohms(50e3 * (1 - audio_taper(level))), down=ohms(50e3 * audio_taper(level)))


CASES = {
    "one": (0.12, dict(source=pluck(110.0, 0.20, 5), level=0.5, tone=0.5, dist=0.5, turbo=1)),
    "two": (0.12, dict(source=pluck(196.0, 0.20, 6), level=0.5, tone=0.5, dist=0.5, turbo=2)),
    "full": (0.12, dict(source=pluck(82.4, 0.60, 5), level=1.0, tone=0.8, dist=1.0, turbo=2)),
    "clean": (0.12, dict(source=pluck(329.6, 0.004, 6), level=0.8, tone=1.0, dist=0.0, turbo=1)),
    "loud": (0.12, dict(source=pluck(146.8, 0.80, 5), level=1.0, tone=0.0, dist=1.0, turbo=1)),
}

if __name__ == "__main__":
    create("labareda", CASES, build, SIMPLE, FULL)

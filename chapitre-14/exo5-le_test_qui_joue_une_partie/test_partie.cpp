#include "Dames/NkDamesRegles.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::jeux;

static bool JouerPartie(int32 &coups, int32 &blancs, int32 &noirs, NkDamesCamp &gagnant, NkDamesPartie &p) {
    coups = 0;
    NkVector<NkDamesCoup> liste;
    while (!p.EstTerminee(gagnant) && coups < 1000) {
        p.CoupsLegaux(liste);
        if (liste.Empty() || !p.Jouer(liste[0])) return false;
        ++coups;
    }
    if (!p.EstTerminee(gagnant) || gagnant == p.Trait()) return false;
    p.CoupsLegaux(liste);
    blancs = p.CompterPieces(NkDamesCamp::NK_BLANC);
    noirs = p.CompterPieces(NkDamesCamp::NK_NOIR);
    return liste.Empty();
}

int main() {
    NkDamesPartie p1, p2;
    int32 c1 = 0, b1 = 0, n1 = 0, c2 = 0, b2 = 0, n2 = 0;
    NkDamesCamp g1 = NkDamesCamp::NK_BLANC, g2 = NkDamesCamp::NK_BLANC;
    const bool ok1 = JouerPartie(c1, b1, n1, g1, p1);
    std::printf("partie : %d coups, blancs %d pieces, noirs %d pieces, gagnant %s %s\n",
                c1, b1, n1, g1 == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR", ok1 ? "OK" : "ECHEC");
    const bool ok2 = JouerPartie(c2, b2, n2, g2, p2);
    bool identique = ok1 && ok2 && c1 == c2 && b1 == b2 && n1 == n2 && g1 == g2;
    for (int32 r = 0; r < NkDamesPartie::NK_TAILLE && identique; ++r)
        for (int32 c = 0; c < NkDamesPartie::NK_TAILLE && identique; ++c)
            if (p1.Case(r, c) != p2.Case(r, c)) identique = false;
    std::printf("rejouee : %s %s\n", identique ? "identique" : "differente", identique ? "OK" : "ECHEC");
    if (ok1 && identique) { std::printf("TOUS LES TESTS PASSENT\n"); return 0; }
    return 1;
}

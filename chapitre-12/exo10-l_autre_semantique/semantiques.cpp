#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"
#include <cstdio>

using nkref::NkRefAutosave;
using nkref::NkRefAutosaveModif;

template <typename Autosave>
static bool TestDistingue() {
    Autosave a(60.0f);
    for (int i = 0; i < 600; ++i) {
        a.Tick(1.0f);
    }
    a.Touch();
    return a.Tick(1.0f);
}

template <typename Autosave>
static int ScenarioDejeuner() {
    Autosave a(60.0f);
    int secours = -1;
    for (int t = 1; t <= 3600; ++t) {
        if (t == 150) {
            a.Touch();
        }
        if (a.Tick(1.0f)) {
            if (t >= 150 && secours == -1) {
                secours = t;
            }
            a.Saved();
        }
    }
    return secours;
}

int main() {
    const bool okSauve = TestDistingue<NkRefAutosave>();
    const bool okModif = TestDistingue<NkRefAutosaveModif>();
    std::printf("distingue : sauvegarde %s, modification %s\n",
                okSauve ? "OK" : "ECHEC",
                okModif ? "OK" : "ECHEC");

    const int sSauve = ScenarioDejeuner<NkRefAutosave>();
    const int fSauve = sSauve - 150;
    std::printf("depuis la sauvegarde : touche 150, secours %d, fenetre %d, avant le depart : %s\n",
                sSauve, fSauve, sSauve <= 170 ? "oui" : "non");

    const int sModif = ScenarioDejeuner<NkRefAutosaveModif>();
    const int fModif = sModif - 150;
    std::printf("depuis la modification : touche 150, secours %d, fenetre %d, avant le depart : %s\n",
                sModif, fModif, sModif <= 170 ? "oui" : "non");
    return 0;
}

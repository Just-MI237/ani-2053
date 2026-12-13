#include "NKCanvas/App/NkCanvasApp.h"
#include "NKWindow/NKMain.h"
#include "NKEvent/NkEventDispatcher.h"
#include <cstdio>
#include <cstring>

using nkentseu::NkEntryState;
using nkentseu::NkInput;
using nkentseu::NkKey;
using nkentseu::NkOptional;
using nkentseu::NkString;
using nkentseu::NkVector;
using nkentseu::usize;
using nkentseu::renderer::NkCanvasApp;

// Version directe : interroge le singleton global NkInput.
static bool DoitSauterDirect(bool auSol) {
    return auSol && NkInput.IsKeyDown(NkKey::NK_SPACE);
}

// Version testable : recoit l'etat de la touche en parametre, sans singleton.
static bool DoitSauterTestable(bool auSol, bool espaceEnfonce) {
    return auSol && espaceEnfonce;
}

class AppBanc : public NkCanvasApp {
    protected:
        NkOptional<int> OnCommandLine(const NkVector<NkString> &args) override {
            const char *outPath = "banc_resultats.txt";
            for (usize i = 1; i < args.Size(); ++i) {
                if (std::strncmp(args[i].CStr(), "--out=", 6) == 0) {
                    outPath = args[i].CStr() + 6;
                }
            }

            std::FILE *f = std::fopen(outPath, "w");
            int echecs = 0;

            struct Cas {
                const char *nom;
                bool auSol;
                bool espace;
                bool attendu;
            };
            const Cas cas[] = {
                {"au_sol_espace_enfonce", true, true, true},
                {"au_sol_espace_relache", true, false, false},
                {"en_air_espace_enfonce", false, true, false},
                {"en_air_espace_relache", false, false, false},
            };

            for (const Cas &c : cas) {
                const bool obtenu = DoitSauterTestable(c.auSol, c.espace);
                const bool ok = (obtenu == c.attendu);
                if (!ok) {
                    ++echecs;
                }
                if (f) {
                    std::fprintf(f, "TEST %s : attendu=%d obtenu=%d -> %s\n",
                                 c.nom, c.attendu ? 1 : 0, obtenu ? 1 : 0, ok ? "OK" : "ECHEC");
                }
            }

            const bool directAuSol = DoitSauterDirect(true);
            const bool directEnAir = DoitSauterDirect(false);
            if (f) {
                std::fprintf(f, "DIRECT au_sol=1 sans_fenetre : rendu=%d\n", directAuSol ? 1 : 0);
                std::fprintf(f, "DIRECT au_sol=0 sans_fenetre : rendu=%d\n", directEnAir ? 1 : 0);
                std::fprintf(f, "echecs : %d\n", echecs);
                std::fclose(f);
            }

            return NkOptional<int>(echecs);
        }
};

int nkmain(const NkEntryState &state) {
    return NkCanvasApp::Run<AppBanc>(state);
}

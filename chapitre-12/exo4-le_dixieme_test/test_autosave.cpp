#include "NkRefAutosave.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkref;

static bool verifier(int num, const char *desc, bool ok, int &echecs) {
    std::printf("%d. %s %s\n", num, desc, ok ? "OK" : "ECHEC");
    if (!ok) {
        ++echecs;
    }
    return ok;
}

int main() {
    int echecs = 0;

    // 1. Sans modification, aucune sauvegarde en une heure
    {
        NkRefAutosave a(60.0f);
        bool declenche = false;
        for (int i = 0; i < 3600; ++i) {
            if (a.Tick(1.0f)) {
                declenche = true;
            }
        }
        verifier(1, "sans modification, aucune sauvegarde en une heure", !declenche, echecs);
    }

    // 2. Une modification n'est pas sauvee avant l'intervalle
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        bool declenche = false;
        for (int i = 0; i < 59; ++i) {
            if (a.Tick(1.0f)) {
                declenche = true;
            }
        }
        verifier(2, "une modification n'est pas sauvee avant l'intervalle", !declenche, echecs);
    }

    // 3. Une modification est sauvee a l'intervalle
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        bool ok = false;
        for (int i = 0; i < 59; ++i) {
            a.Tick(1.0f);
        }
        ok = a.Tick(1.0f);
        verifier(3, "une modification est sauvee a l'intervalle", ok, echecs);
    }

    // 4. Apres une sauvegarde, plus rien sans modification
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        bool premier = a.Tick(60.0f);
        a.Saved();
        bool second = false;
        for (int i = 0; i < 600; ++i) {
            if (a.Tick(1.0f)) {
                second = true;
            }
        }
        verifier(4, "apres une sauvegarde, plus rien sans modification", premier && !second, echecs);
    }

    // 5. Apres une longue attente, une modification est sauvee tout de suite
    {
        NkRefAutosave a(60.0f);
        for (int i = 0; i < 600; ++i) {
            a.Tick(1.0f);
        }
        a.Touch();
        const bool ok = a.Tick(1.0f);
        verifier(5, "apres une longue attente, une modification est sauvee tout de suite", ok, echecs);
    }

    // 6. Saved() annule une sauvegarde en attente
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        a.Tick(30.0f);
        a.Saved();
        const bool ok = !a.Tick(60.0f);
        verifier(6, "Saved() annule une sauvegarde en attente", ok, echecs);
    }

    // 7. Le secours n'est pas le document
    {
        const NkString doc("D:/planches/perso.nkref");
        const NkString sec = NkRefAutosave::BackupPath(doc);
        verifier(7, "le secours n'est pas le document", sec != doc, echecs);
    }

    // 8. Le secours commence par le chemin du document
    {
        const NkString doc("D:/planches/perso.nkref");
        const NkString sec = NkRefAutosave::BackupPath(doc);
        verifier(8, "le secours commence par le chemin du document", sec.StartsWith(doc.CStr()), echecs);
    }

    // 9. Une planche sans nom a quand meme un secours
    {
        const NkString sec = NkRefAutosave::BackupPath(NkString(""));
        verifier(9, "une planche sans nom a quand meme un secours",
                 !sec.Empty() && sec == NkString("planche-sans-nom.nkref.auto"), echecs);
    }

    // 10. Un pas de temps negatif ne fait pas reculer l'horloge
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        a.Tick(50.0f);
        a.Tick(-30.0f);
        const bool ok = a.Tick(10.0f);
        verifier(10, "un pas de temps negatif ne fait pas reculer l'horloge", ok, echecs);
    }

    if (echecs == 0) {
        std::printf("TOUS LES TESTS PASSENT\n");
        return 0;
    }
    return 1;
}

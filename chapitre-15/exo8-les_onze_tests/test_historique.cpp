#include "NkRefHistorique.h"

#include <cmath>
#include <cstdio>

namespace {

bool Proche(nkentseu::float32 a, nkentseu::float32 b) {
    return std::fabs(static_cast<double>(a) - static_cast<double>(b)) < 1e-4;
}

bool ItemIdentique(const nkref::NkRefItem &a, const nkref::NkRefItem &b) {
    return a.id == b.id &&
           Proche(a.pos.x, b.pos.x) &&
           Proche(a.pos.y, b.pos.y) &&
           Proche(a.scale, b.scale) &&
           Proche(a.rotationDeg, b.rotationDeg) &&
           Proche(a.opacity, b.opacity) &&
           a.mirrorX == b.mirrorX &&
           a.mirrorY == b.mirrorY &&
           a.texW == b.texW &&
           a.texH == b.texH &&
           a.selected == b.selected &&
           a.sourcePath == b.sourcePath;
}

bool PlancheIdentique(const nkref::NkRefBoard &a, const nkref::NkRefBoard &b) {
    if (a.active != b.active || a.items.Size() != b.items.Size()) {
        return false;
    }
    for (nkentseu::usize i = 0; i < a.items.Size(); ++i) {
        if (!ItemIdentique(a.items[i], b.items[i])) {
            return false;
        }
    }
    return true;
}

bool Rapport(int numero, const char *libelle, bool ok, int &echecs) {
    std::printf("%d. %s : %s\n", numero, libelle, ok ? "OK" : "ECHEC");
    if (!ok) {
        ++echecs;
    }
    return ok;
}

} // namespace

int main() {
    int echecs = 0;

    // 1. Rien a annuler au depart
    {
        nkref::NkRefBoard planche;
        nkref::NkRefHistorique hist;
        const bool ok = !hist.PeutAnnuler() && !hist.PeutRefaire() &&
                        !hist.Annuler(planche) && !hist.Refaire(planche) &&
                        planche.items.Empty() && planche.active == -1;
        Rapport(1, "rien a annuler au depart", ok, echecs);
    }

    // 2. Une suppression retire l'element selectionne et empile un instantane
    nkref::NkRefBoard planche;
    nkref::NkRefHistorique hist;
    const nkentseu::uint32 id1 = planche.AddItem({10.0f, 20.0f}, 320, 240, nkentseu::NkString("ref1.png"));
    planche.Select(0, false);
    const nkref::NkRefItem copieAvant = planche.items[0];
    {
        hist.Avant(planche, 0);
        nkentseu::NkVector<nkref::int32> retires;
        planche.RemoveSelected(retires);
        const bool ok = retires.Size() == 1 && retires[0] == 0 &&
                        planche.items.Empty() && planche.active == -1 &&
                        hist.PeutAnnuler() && !hist.PeutRefaire();
        Rapport(2, "une suppression", ok, echecs);
    }

    // 3. Annuler la suppression restaure exactement l'element et l'actif
    {
        const bool annule = hist.Annuler(planche);
        const bool ok = annule && planche.items.Size() == 1 &&
                        planche.active == 0 && planche.items[0].id == id1 &&
                        ItemIdentique(planche.items[0], copieAvant) &&
                        !hist.PeutAnnuler();
        Rapport(3, "annulation de la suppression", ok, echecs);
    }

    // 4. Refaire applique a nouveau la suppression
    {
        const bool refait = hist.Refaire(planche);
        const bool ok = refait && planche.items.Empty() && planche.active == -1 &&
                        hist.PeutAnnuler() && !hist.PeutRefaire();
        Rapport(4, "refaire la suppression", ok, echecs);
    }

    // 5. Un futur existe apres une annulation
    {
        const bool annule = hist.Annuler(planche);
        const bool ok = annule && hist.PeutRefaire() && hist.TailleFutur() == 1 &&
                        planche.items.Size() == 1;
        Rapport(5, "un futur existe apres annulation", ok, echecs);
    }

    // 6. Une action nouvelle efface le futur
    {
        hist.Avant(planche, 0);
        planche.MoveSelected({5.0f, -3.0f});
        const bool ok = !hist.PeutRefaire() && hist.TailleFutur() == 0 &&
                        !hist.Refaire(planche) &&
                        Proche(planche.items[0].pos.x, 15.0f) &&
                        Proche(planche.items[0].pos.y, 17.0f);
        Rapport(6, "une action nouvelle efface le futur", ok, echecs);
    }

    // 7 et 8. Un glisser de cent pas tient en une annulation et rend la position de depart
    {
        nkref::NkRefBoard b;
        nkref::NkRefHistorique h;
        b.AddItem({40.0f, -12.0f}, 200, 150, nkentseu::NkString("glisser.png"));
        b.Select(0, false);

        for (int i = 0; i < 100; ++i) {
            h.Avant(b, 7);
            b.MoveSelected({1.5f, 0.25f});
        }
        h.FinDuGeste();

        const bool deplace = Proche(b.items[0].pos.x, 190.0f) &&
                             Proche(b.items[0].pos.y, 13.0f);
        const bool unePile = h.TaillePasse() == 1;
        const bool annule = h.Annuler(b);
        const bool plusRien = !h.PeutAnnuler();
        Rapport(7, "glisser de cent pas en une annulation", deplace && unePile && annule && plusRien, echecs);

        const bool posDepart = Proche(b.items[0].pos.x, 40.0f) &&
                               Proche(b.items[0].pos.y, -12.0f);
        Rapport(8, "position de depart rendue apres le glisser", posDepart, echecs);
    }

    // 9. Deux gestes distincts demandent deux annulations
    {
        nkref::NkRefBoard b;
        nkref::NkRefHistorique h;
        b.AddItem({0.0f, 0.0f}, 100, 100, nkentseu::NkString("deux.png"));
        b.Select(0, false);

        for (int i = 0; i < 5; ++i) {
            h.Avant(b, 1);
            b.MoveSelected({2.0f, 0.0f});
        }
        h.FinDuGeste();

        for (int i = 0; i < 4; ++i) {
            h.Avant(b, 1);
            b.MoveSelected({0.0f, 5.0f});
        }
        h.FinDuGeste();

        const bool deuxPiles = h.TaillePasse() == 2;
        const bool a1 = h.Annuler(b) && Proche(b.items[0].pos.x, 10.0f) && Proche(b.items[0].pos.y, 0.0f);
        const bool a2 = h.Annuler(b) && Proche(b.items[0].pos.x, 0.0f) && Proche(b.items[0].pos.y, 0.0f);
        const bool fin = !h.PeutAnnuler();
        Rapport(9, "deux gestes en deux annulations", deuxPiles && a1 && a2 && fin, echecs);
    }

    // 10. La pile bornee oublie les plus vieux instantanes
    {
        nkref::NkRefBoard b;
        nkref::NkRefHistorique h(3);
        b.AddItem({0.0f, 0.0f}, 64, 64, nkentseu::NkString("borne.png"));
        b.Select(0, false);

        for (int etape = 0; etape < 5; ++etape) {
            h.Avant(b, 0);
            b.MoveSelected({10.0f, 0.0f});
        }

        const bool tailleBornee = h.TaillePasse() == 3;
        const bool u1 = h.Annuler(b) && Proche(b.items[0].pos.x, 40.0f);
        const bool u2 = h.Annuler(b) && Proche(b.items[0].pos.x, 30.0f);
        const bool u3 = h.Annuler(b) && Proche(b.items[0].pos.x, 20.0f);
        const bool u4 = !h.Annuler(b) && Proche(b.items[0].pos.x, 20.0f);
        Rapport(10, "pile bornee oublie les plus vieux", tailleBornee && u1 && u2 && u3 && u4, echecs);
    }

    // 11. Annuler puis refaire redonne exactement l'etat
    {
        nkref::NkRefBoard b;
        nkref::NkRefHistorique h;
        b.AddItem({12.5f, -4.0f}, 512, 256, nkentseu::NkString("a.png"));
        b.AddItem({-30.0f, 80.0f}, 128, 128, nkentseu::NkString("b.png"));
        b.Select(1, false);

        h.Avant(b, 0);
        b.MoveSelected({25.0f, -15.0f});
        b.items[1].scale = 1.75f;
        b.items[1].rotationDeg = 30.0f;
        b.items[1].opacity = 0.6f;
        b.items[1].mirrorX = true;

        nkref::NkRefBoard attendu;
        attendu.items = b.items;
        attendu.active = b.active;

        const bool u = h.Annuler(b);
        const bool diff = !PlancheIdentique(b, attendu);
        const bool r = h.Refaire(b);
        const bool meme = PlancheIdentique(b, attendu);
        Rapport(11, "annuler puis refaire redonne exactement l'etat", u && diff && r && meme, echecs);
    }

    if (echecs == 0) {
        std::printf("TOUS LES TESTS PASSENT\n");
        return 0;
    }
    return 1;
}

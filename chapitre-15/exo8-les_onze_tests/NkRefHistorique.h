#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

class NkRefHistorique {
public:
    struct Instantane {
        NkVector<NkRefItem> items;
        int32 active = -1;
    };

    explicit NkRefHistorique(usize profondeurMax = 50)
        : mProfondeurMax(profondeurMax > 0 ? profondeurMax : 1) {}

    void Avant(const NkRefBoard &planche, int32 geste = 0) {
        if (geste != 0 && geste == mDernierGeste && !mPasses.Empty()) {
            return;
        }
        mDernierGeste = geste;
        mPasses.PushBack(Capturer(planche));
        mFuturs.Clear();
        while (mPasses.Size() > mProfondeurMax) {
            mPasses.RemoveAt(0);
        }
    }

    void FinDuGeste() {
        mDernierGeste = 0;
    }

    bool PeutAnnuler() const {
        return !mPasses.Empty();
    }

    bool PeutRefaire() const {
        return !mFuturs.Empty();
    }

    bool Annuler(NkRefBoard &planche) {
        if (mPasses.Empty()) {
            return false;
        }
        mFuturs.PushBack(Capturer(planche));
        const usize dernier = mPasses.Size() - 1;
        Restaurer(planche, mPasses[dernier]);
        mPasses.RemoveAt(dernier);
        mDernierGeste = 0;
        return true;
    }

    bool Refaire(NkRefBoard &planche) {
        if (mFuturs.Empty()) {
            return false;
        }
        mPasses.PushBack(Capturer(planche));
        const usize dernier = mFuturs.Size() - 1;
        Restaurer(planche, mFuturs[dernier]);
        mFuturs.RemoveAt(dernier);
        mDernierGeste = 0;
        return true;
    }

    void Vider() {
        mPasses.Clear();
        mFuturs.Clear();
        mDernierGeste = 0;
    }

    usize TaillePasse() const {
        return mPasses.Size();
    }

    usize TailleFutur() const {
        return mFuturs.Size();
    }

private:
    static Instantane Capturer(const NkRefBoard &planche) {
        Instantane etat;
        etat.items = planche.items;
        etat.active = planche.active;
        return etat;
    }

    static void Restaurer(NkRefBoard &planche, const Instantane &etat) {
        planche.items = etat.items;
        planche.active = etat.active;
    }

    NkVector<Instantane> mPasses;
    NkVector<Instantane> mFuturs;
    usize mProfondeurMax = 50;
    int32 mDernierGeste = 0;
};

} // namespace nkref

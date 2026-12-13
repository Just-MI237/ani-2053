#include "NKCanvas/App/NkCanvasApp.h"
#include "NKWindow/NKMain.h"
#include "NKCanvas/Renderer/Core/NkDrawable.h"
#include "NKCanvas/Renderer/Core/NkRenderStates.h"
#include "NKCanvas/Renderer/Core/NkTransform.h"
#include "NKCanvas/Renderer/Core/NkTransformable.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include "NKCanvas/Renderer/Resources/NkTexture.h"
#include "NKCanvas/Renderer/Targets/NkRenderTarget.h"
#include "NKMath/NkAngle.h"
#include <cstdio>
#include <cstring>

using nkentseu::NkEntryState;
using nkentseu::NkOptional;
using nkentseu::NkString;
using nkentseu::NkVector;
using nkentseu::math::NkAngle;
using nkentseu::math::NkVec2f;
using nkentseu::uint32;
using nkentseu::usize;
using nkentseu::renderer::NkCanvasApp;
using nkentseu::renderer::NkColor2D;
using nkentseu::renderer::NkDrawable;
using nkentseu::renderer::NkRenderStates;
using nkentseu::renderer::NkRenderTarget;
using nkentseu::renderer::NkRenderWindow;
using nkentseu::renderer::NkSprite;
using nkentseu::renderer::NkTexture;
using nkentseu::renderer::NkTransform;
using nkentseu::renderer::NkTransformable;

class NoeudComposite : public NkTransformable, public NkDrawable {
    public:
        void AjouterEnfant(const NkDrawable *enfant) {
            if (enfant) {
                mEnfants.PushBack(enfant);
            }
        }

        void Draw(NkRenderTarget &target, const NkRenderStates &states) const override {
            NkRenderStates local = states;
            local.transform *= GetTransform();
            for (usize i = 0; i < mEnfants.Size(); ++i) {
                target.Draw(*mEnfants[i], local);
            }
        }

    private:
        NkVector<const NkDrawable *> mEnfants;
};

class SondeCorrecte : public NkTransformable, public NkDrawable {
    public:
        void Draw(NkRenderTarget &target, const NkRenderStates &states) const override {
            (void)target;
            NkRenderStates local = states;
            local.transform *= GetTransform();
            mPositionMesuree = local.transform.TransformPoint({0.0f, 0.0f});
            mMesureFaite = true;
        }

        NkVec2f Position() const noexcept { return mPositionMesuree; }
        bool MesureFaite() const noexcept { return mMesureFaite; }

    private:
        mutable NkVec2f mPositionMesuree{0.0f, 0.0f};
        mutable bool mMesureFaite = false;
};

class SondeCassee : public NkTransformable, public NkDrawable {
    public:
        void Draw(NkRenderTarget &target, const NkRenderStates &states) const override {
            (void)target;
            (void)states; // Imite l'ancien defaut : jette l'etat recu du parent
            const NkTransform seul = GetTransform();
            mPositionMesuree = seul.TransformPoint({0.0f, 0.0f});
            mMesureFaite = true;
        }

        NkVec2f Position() const noexcept { return mPositionMesuree; }
        bool MesureFaite() const noexcept { return mMesureFaite; }

    private:
        mutable NkVec2f mPositionMesuree{0.0f, 0.0f};
        mutable bool mMesureFaite = false;
};

class AppComposite : public NkCanvasApp {
    public:
        AppComposite() {
            Config().title = "Composite a trois niveaux";
            Config().width = 500;
            Config().height = 400;
            Config().imagesParSeconde = 60;
        }

    protected:
        NkOptional<int> OnCommandLine(const NkVector<NkString> &args) override {
            for (usize i = 1; i < args.Size(); ++i) {
                if (std::strncmp(args[i].CStr(), "--out=", 6) == 0) {
                    mOutPath = args[i].CStr() + 6;
                }
            }
            return NkOptional<int>();
        }

        bool OnInit() override {
            mTexture.Create(*Target().GetRenderer(), 32u, 32u, NkColor2D{255, 200, 0, 255});

            // Niveau 1 (racine) : position (100, 50), rotation 0 deg
            mParent.SetPosition({100.0f, 50.0f});

            // Niveau 2 (milieu) : position (200, 100), rotation 90 deg
            mMilieu.SetPosition({200.0f, 100.0f});
            mMilieu.SetRotation(NkAngle(90.0f));

            // Niveau 3 (feuilles) : sprite place en (60, 20) et tourne de 30 deg,
            // plus les deux sondes exactement a la meme pose.
            mSprite.SetTexture(mTexture, true);
            mSprite.SetPosition({60.0f, 20.0f});
            mSprite.SetRotation(NkAngle(30.0f));

            mSondeOk.SetPosition({60.0f, 20.0f});
            mSondeOk.SetRotation(NkAngle(30.0f));

            mSondeCassee.SetPosition({60.0f, 20.0f});
            mSondeCassee.SetRotation(NkAngle(30.0f));

            mMilieu.AjouterEnfant(&mSprite);
            mMilieu.AjouterEnfant(&mSondeOk);
            mMilieu.AjouterEnfant(&mSondeCassee);
            mParent.AjouterEnfant(&mMilieu);
            return true;
        }

        void OnRender(NkRenderWindow &target) override {
            target.Draw(mParent);
            ++mFrames;
            if (!mEcrit && mSondeOk.MesureFaite() && mSondeCassee.MesureFaite()) {
                mEcrit = true;
                std::FILE *f = std::fopen(mOutPath.CStr(), "w");
                if (f) {
                    const NkVec2f okPos = mSondeOk.Position();
                    const NkVec2f badPos = mSondeCassee.Position();
                    std::fprintf(f, "sonde_composee : (%.4f, %.4f)\n",
                                 static_cast<double>(okPos.x), static_cast<double>(okPos.y));
                    std::fprintf(f, "sonde_cassee : (%.4f, %.4f)\n",
                                 static_cast<double>(badPos.x), static_cast<double>(badPos.y));
                    std::fclose(f);
                }
            }
            if (mFrames >= 12u) {
                Quit();
            }
        }

    private:
        NkTexture mTexture;
        NoeudComposite mParent;
        NoeudComposite mMilieu;
        NkSprite mSprite;
        SondeCorrecte mSondeOk;
        SondeCassee mSondeCassee;
        NkString mOutPath = "composite_mesures.txt";
        uint32 mFrames = 0u;
        bool mEcrit = false;
};

int nkmain(const NkEntryState &state) {
    return NkCanvasApp::Run<AppComposite>(state);
}

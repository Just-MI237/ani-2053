#include "NKCanvas/App/NkCanvasApp.h"
#include "NKWindow/NKMain.h"
#include <cstdio>
#include <cstring>

using nkentseu::NkEntryState;
using nkentseu::NkEvent;
using nkentseu::NkKeyPressEvent;
using nkentseu::NkOptional;
using nkentseu::NkPointer;
using nkentseu::NkString;
using nkentseu::NkVector;
using nkentseu::float32;
using nkentseu::uint32;
using nkentseu::usize;
using nkentseu::renderer::NkCanvasApp;
using nkentseu::renderer::NkLayoutInfo;
using nkentseu::renderer::NkRenderWindow;

class AppCrochets : public NkCanvasApp {
    public:
        AppCrochets() {
            Config().title = "Journal des crochets";
            Config().width = 480;
            Config().height = 320;
            Config().imagesParSeconde = 60;
        }

        ~AppCrochets() override {
            if (mJournal) {
                std::fclose(mJournal);
                mJournal = nullptr;
            }
        }

    protected:
        NkOptional<int> OnCommandLine(const NkVector<NkString> &args) override {
            for (usize i = 1; i < args.Size(); ++i) {
                if (std::strncmp(args[i].CStr(), "--log=", 6) == 0) {
                    mLogPath = args[i].CStr() + 6;
                }
            }
            mJournal = std::fopen(mLogPath.CStr(), "w");
            Noter("OnCommandLine");
            return NkOptional<int>();
        }

        bool OnInit() override {
            Noter("OnInit");
            return true;
        }

        void OnUpdate(float32 deltaTime) override {
            (void)deltaTime;
            ++mImage;
            if (mImage <= 4u) {
                Noter("OnUpdate");
            }
        }

        void OnRender(NkRenderWindow &target) override {
            (void)target;
            if (mImage <= 4u) {
                Noter("OnRender");
            }
            if (mImage >= 4u) {
                Quit();
            }
        }

        void OnShutdown() override {
            Noter("OnShutdown");
            if (mJournal) {
                std::fclose(mJournal);
                mJournal = nullptr;
            }
        }

        bool OnEvent(const NkEvent &event) override {
            (void)event;
            if (mEvenementsNotes < 12u) {
                ++mEvenementsNotes;
                Noter("OnEvent");
            }
            return false;
        }

        bool OnPointer(const NkPointer &pointer) override {
            (void)pointer;
            Noter("OnPointer");
            return false;
        }

        bool OnKeyPress(const NkKeyPressEvent &event) override {
            (void)event;
            Noter("OnKeyPress");
            return false;
        }

        void OnLayout(const NkLayoutInfo &layout) override {
            if (mJournal) {
                ++mOrdre;
                std::fprintf(mJournal, "%u OnLayout image=%u time=%.6f (%ux%u)\n",
                             mOrdre, mImage, static_cast<double>(Time()),
                             layout.width, layout.height);
                std::fflush(mJournal);
            }
        }

        bool OnCloseRequested() override {
            Noter("OnCloseRequested");
            return true;
        }

        void OnPause() override {
            Noter("OnPause");
        }

        void OnResume() override {
            Noter("OnResume");
        }

    private:
        void Noter(const char *nom) {
            if (!mJournal) {
                return;
            }
            ++mOrdre;
            std::fprintf(mJournal, "%u %s image=%u time=%.6f\n",
                         mOrdre, nom, mImage, static_cast<double>(Time()));
            std::fflush(mJournal);
        }

        NkString mLogPath = "crochets_journal.txt";
        std::FILE *mJournal = nullptr;
        uint32 mOrdre = 0u;
        uint32 mImage = 0u;
        uint32 mEvenementsNotes = 0u;
};

int nkmain(const NkEntryState &state) {
    return NkCanvasApp::Run<AppCrochets>(state);
}

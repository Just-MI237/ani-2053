#include "NKCanvas/App/NkCanvasApp.h"
#include "NKWindow/NKMain.h"
#include <cstdio>
#include <cstring>

using nkentseu::NkEntryState;
using nkentseu::NkOptional;
using nkentseu::NkString;
using nkentseu::NkVector;
using nkentseu::float32;
using nkentseu::int32;
using nkentseu::uint32;
using nkentseu::usize;
using nkentseu::renderer::NkCanvasApp;
using nkentseu::renderer::NkRenderWindow;

class AppSonde : public NkCanvasApp {
    public:
        AppSonde() {
            Config().title = "Sonde de cadence";
            Config().width = 400;
            Config().height = 300;
            Config().imagesParSeconde = 60;
        }

    protected:
        NkOptional<int> OnCommandLine(const NkVector<NkString> &args) override {
            for (usize i = 1; i < args.Size(); ++i) {
                if (std::strcmp(args[i].CStr(), "--fps=0") == 0) {
                    Config().imagesParSeconde = 0;
                } else if (std::strcmp(args[i].CStr(), "--fps=60") == 0) {
                    Config().imagesParSeconde = 60;
                } else if (std::strcmp(args[i].CStr(), "--sans-journal") == 0) {
                    mJournalActif = false;
                } else if (std::strncmp(args[i].CStr(), "--out=", 6) == 0) {
                    mOutPath = args[i].CStr() + 6;
                } else if (std::strncmp(args[i].CStr(), "--log=", 6) == 0) {
                    mLogPath = args[i].CStr() + 6;
                }
            }
            return NkOptional<int>();
        }

        bool OnInit() override {
            if (mJournalActif) {
                mLogFile = std::fopen(mLogPath.CStr(), "w");
            }
            return true;
        }

        void OnRender(NkRenderWindow &target) override {
            (void)target;
            ++mPassages;
            const float32 t = Time();
            if (mJournalActif && mLogFile) {
                std::fprintf(mLogFile, "passage %u time=%.6f\n", mPassages, static_cast<double>(t));
                std::fflush(mLogFile);
            }
            if (!mFini && t >= 10.0f) {
                mFini = true;
                std::FILE *out = std::fopen(mOutPath.CStr(), "w");
                if (out) {
                    std::fprintf(out, "plafond=%d journal=%d passages=%u duree=%.6f s\n",
                                 Config().imagesParSeconde,
                                 mJournalActif ? 1 : 0,
                                 mPassages,
                                 static_cast<double>(t));
                    std::fclose(out);
                }
                Quit();
            }
        }

        void OnShutdown() override {
            if (mLogFile) {
                std::fclose(mLogFile);
                mLogFile = nullptr;
            }
        }

    private:
        uint32 mPassages = 0u;
        bool mJournalActif = true;
        bool mFini = false;
        NkString mOutPath = "sonde_resultat.txt";
        NkString mLogPath = "sonde_journal.log";
        std::FILE *mLogFile = nullptr;
};

int nkmain(const NkEntryState &state) {
    return NkCanvasApp::Run<AppSonde>(state);
}

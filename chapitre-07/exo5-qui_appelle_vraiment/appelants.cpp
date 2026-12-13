#include "NKCanvas/App/NkCanvasApp.h"
#include "NKWindow/NKMain.h"
#include "NKCanvas/Renderer/Core/NkDrawable.h"
#include "NKCanvas/Renderer/Core/NkRenderStates.h"
#include "NKCanvas/Renderer/Targets/NkRenderTarget.h"
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"

using nkentseu::NkEntryState;
using nkentseu::uint32;
using nkentseu::renderer::NkCanvasApp;
using nkentseu::renderer::NkDrawable;
using nkentseu::renderer::NkPrimitiveType;
using nkentseu::renderer::NkRenderStates;
using nkentseu::renderer::NkRenderTarget;
using nkentseu::renderer::NkRenderWindow;
using nkentseu::renderer::NkVertex;

class CroixDrawable : public NkDrawable {
    public:
        void Draw(NkRenderTarget &target, const NkRenderStates &states) const override {
            const NkVertex sommets[4] = {
                {120.0f, 120.0f, 0.0f, 0.0f, 255, 220, 80, 255},
                {280.0f, 280.0f, 0.0f, 0.0f, 255, 220, 80, 255},
                {280.0f, 120.0f, 0.0f, 0.0f, 80, 200, 255, 255},
                {120.0f, 280.0f, 0.0f, 0.0f, 80, 200, 255, 255},
            };
            target.Draw(sommets, 4u, NkPrimitiveType::NK_LINES, states);
        }
};

class AppAppelants : public NkCanvasApp {
    public:
        AppAppelants() {
            Config().title = "Appelants NkDrawable::Draw";
            Config().width = 400;
            Config().height = 400;
            Config().imagesParSeconde = 60;
        }

    protected:
        void OnRender(NkRenderWindow &target) override {
            target.Draw(mCroix);
            ++mFrames;
            if (mFrames >= 5u) {
                Quit();
            }
        }

    private:
        CroixDrawable mCroix;
        uint32 mFrames = 0u;
};

int nkmain(const NkEntryState &state) {
    return NkCanvasApp::Run<AppAppelants>(state);
}

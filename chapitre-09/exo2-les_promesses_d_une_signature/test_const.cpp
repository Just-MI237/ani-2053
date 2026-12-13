#include "NkRef/NkRefView.h"
#include <cstdio>

int main() {
    const nkref::NkRefView vue{};
    const nkentseu::math::NkVec2f vp{800.0f, 600.0f};
    const nkentseu::math::NkVec2f monde = vue.PixelToWorld({450.0f, 320.0f}, vp);
    const nkentseu::float32 pas = vue.GridSpacing(24.0f);
    // vue.PanByPixels(1.0f, 0.0f);
    std::printf("monde : %.2f %.2f, pas : %.2f\n",
                static_cast<double>(monde.x),
                static_cast<double>(monde.y),
                static_cast<double>(pas));
    return 0;
}

#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include <cmath>
#include <cstdio>

using nkentseu::float32;
using nkentseu::renderer::NkView2D;

static float32 ProjeterEcartMax(const NkView2D &vue, int W, int H, long long &exacts, long long &total) {
    float32 m[16] = {};
    vue.ToProjectionMatrix(m);
    const float32 vx = 0.0f;
    const float32 vy = 0.0f;
    const float32 vw = static_cast<float32>(W);
    const float32 vh = static_cast<float32>(H);

    float32 ecartMax = 0.0f;
    exacts = 0;
    total = 0;
    for (int y = 0; y <= H; ++y) {
        const float32 fy = static_cast<float32>(y);
        for (int x = 0; x <= W; ++x) {
            const float32 fx = static_cast<float32>(x);
            const float32 nx = m[0] * fx + m[4] * fy + m[12];
            const float32 ny = m[1] * fx + m[5] * fy + m[13];
            const float32 px = vx + (nx + 1.0f) * 0.5f * vw;
            const float32 py = vy + (1.0f - ny) * 0.5f * vh;
            const float32 dx = std::fabs(px - fx);
            const float32 dy = std::fabs(py - fy);
            const float32 e = dx > dy ? dx : dy;
            if (e > ecartMax) {
                ecartMax = e;
            }
            if (e == 0.0f) {
                ++exacts;
            }
            ++total;
        }
    }
    return ecartMax;
}

int main() {
    const int tailles[4][2] = {{800, 600}, {1280, 720}, {1920, 1080}, {333, 217}};
    bool toutOk = true;

    for (int i = 0; i < 4; ++i) {
        const int W = tailles[i][0];
        const int H = tailles[i][1];
        NkView2D vue;
        vue.center = {static_cast<float32>(W) * 0.5f, static_cast<float32>(H) * 0.5f};
        vue.size = {static_cast<float32>(W), static_cast<float32>(H)};
        vue.rotation = 0.0f;

        long long exacts = 0;
        long long total = 0;
        const float32 ecartMax = ProjeterEcartMax(vue, W, H, exacts, total);
        const bool ok = ecartMax < 0.001f;
        if (!ok) {
            toutOk = false;
        }
        std::printf("identite %dx%d : ecart max %.9g pixel, %lld exacts sur %lld %s\n",
                    W, H, static_cast<double>(ecartMax), exacts, total, ok ? "OK" : "ECHEC");
    }

    NkView2D zoom;
    zoom.center = {400.0f, 300.0f};
    zoom.size = {400.0f, 300.0f};
    zoom.rotation = 0.0f;
    long long exactsZ = 0;
    long long totalZ = 0;
    const float32 ecartZoom = ProjeterEcartMax(zoom, 800, 600, exactsZ, totalZ);
    const bool zoomOk = ecartZoom > 1.0f;
    if (!zoomOk) {
        toutOk = false;
    }
    std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
                static_cast<double>(ecartZoom), zoomOk ? "OK" : "ECHEC");

    if (toutOk) {
        std::printf("TOUS LES TESTS PASSENT\n");
        return 0;
    }
    return 1;
}

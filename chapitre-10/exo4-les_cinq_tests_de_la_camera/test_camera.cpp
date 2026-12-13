#include "NkRef/NkRefView.h"
#include <cmath>
#include <cstdio>

using nkref::NkRefView;
using nkentseu::float32;
using nkentseu::math::NkVec2f;

static bool Proche(float32 a, float32 b, float32 tol = 0.001f) {
    return std::fabs(a - b) <= tol;
}

static bool aller_retour() {
    NkRefView v;
    v.center = {125.5f, -84.25f};
    v.zoom = 2.4f;
    const NkVec2f vp{1280.0f, 720.0f};
    const NkVec2f p{413.7f, 298.2f};
    const NkVec2f p2 = v.WorldToPixel(v.PixelToWorld(p, vp), vp);
    return Proche(p.x, p2.x) && Proche(p.y, p2.y);
}

static bool point_fixe() {
    NkRefView v;
    v.center = {30.0f, -20.0f};
    v.zoom = 1.5f;
    const NkVec2f vp{1000.0f, 600.0f};
    const NkVec2f p{720.0f, 180.0f};
    const NkVec2f avant = v.PixelToWorld(p, vp);
    v.ZoomAtPixel(2.2f, p, vp);
    const NkVec2f apres = v.PixelToWorld(p, vp);
    return Proche(avant.x, apres.x) && Proche(avant.y, apres.y);
}

static bool bornes() {
    NkRefView v;
    const NkVec2f vp{800.0f, 600.0f};
    const NkVec2f p{400.0f, 300.0f};
    v.ZoomAtPixel(1000.0f, p, vp);
    const bool haut = v.zoom >= NkRefView::kZoomMin && v.zoom <= NkRefView::kZoomMax;
    v.ZoomAtPixel(0.00001f, p, vp);
    const bool bas = v.zoom >= NkRefView::kZoomMin && v.zoom <= NkRefView::kZoomMax;
    return haut && bas;
}

static bool grille() {
    NkRefView v;
    v.zoom = 16.0f;
    float32 prev = v.GridSpacing(24.0f);
    for (int i = 0; i < 12; ++i) {
        v.zoom *= 0.5f;
        if (v.zoom < NkRefView::kZoomMin) {
            v.zoom = NkRefView::kZoomMin;
        }
        const float32 cur = v.GridSpacing(24.0f);
        if (cur < prev) {
            return false;
        }
        prev = cur;
    }
    return true;
}

static bool origine() {
    NkRefView v;
    const NkVec2f vp{800.0f, 600.0f};
    v.ZoomAtPixel(3.0f, {250.0f, 150.0f}, vp);
    v.PanByPixels(120.0f, -80.0f);
    v.Reset();
    return Proche(v.center.x, 0.0f) && Proche(v.center.y, 0.0f) && Proche(v.zoom, 1.0f);
}

int main() {
    struct Cas { const char *nom; bool (*fn)(); };
    const Cas tests[] = {
        {"aller_retour", aller_retour},
        {"point_fixe", point_fixe},
        {"bornes", bornes},
        {"grille", grille},
        {"origine", origine},
    };
    int echecs = 0;
    for (const Cas &t : tests) {
        const bool ok = t.fn();
        std::printf("TEST %s : %s\n", t.nom, ok ? "OK" : "ECHEC");
        if (!ok) {
            ++echecs;
        }
    }
    return echecs == 0 ? 0 : 1;
}

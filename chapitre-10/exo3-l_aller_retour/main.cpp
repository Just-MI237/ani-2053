#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>

namespace {

struct Point {
    double x;
    double y;
};

struct Camera {
    double cx = 0.0;
    double cy = 0.0;
    double zoom = 1.0;

    static constexpr double kZoomMin = 0.02;
    static constexpr double kZoomMax = 64.0;

    Point vers_monde(double px, double py, double w, double h) const {
        return {cx + (px - w * 0.5) / zoom, cy + (py - h * 0.5) / zoom};
    }

    Point vers_pixel(double mx, double my, double w, double h) const {
        return {(mx - cx) * zoom + w * 0.5, (my - cy) * zoom + h * 0.5};
    }

    void deplace(double dx, double dy) {
        cx -= dx / zoom;
        cy -= dy / zoom;
    }

    void zoom_au_pixel(double facteur, double px, double py, double w, double h) {
        const Point ancre = vers_monde(px, py, w, h);
        double z = zoom * facteur;
        if (z < kZoomMin) {
            z = kZoomMin;
        }
        if (z > kZoomMax) {
            z = kZoomMax;
        }
        zoom = z;
        cx = ancre.x - (px - w * 0.5) / zoom;
        cy = ancre.y - (py - h * 0.5) / zoom;
    }

    double pas_grille(double min_pixels) const {
        double s = 1.0;
        while (s * zoom < min_pixels) {
            s *= 2.0;
        }
        while (s * 0.5 * zoom >= min_pixels) {
            s *= 0.5;
        }
        return s;
    }

    void origine() {
        cx = 0.0;
        cy = 0.0;
        zoom = 1.0;
    }
};

std::string formater2(double valeur) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.2f", valeur);
    if (std::strcmp(buf, "-0.00") == 0) {
        return "0.00";
    }
    return buf;
}

std::string formater6(double valeur) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.6f", valeur);
    if (std::strcmp(buf, "-0.000000") == 0) {
        return "0.000000";
    }
    return buf;
}

} // namespace

int main() {
    double w = 0.0;
    double h = 0.0;
    if (!(std::cin >> w >> h)) {
        return 0;
    }

    Camera cam;
    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "VERS_MONDE") {
            double px = 0.0;
            double py = 0.0;
            std::cin >> px >> py;
            const Point p = cam.vers_monde(px, py, w, h);
            std::cout << "MONDE " << formater2(p.x) << ' ' << formater2(p.y) << '\n';
        } else if (cmd == "VERS_PIXEL") {
            double mx = 0.0;
            double my = 0.0;
            std::cin >> mx >> my;
            const Point p = cam.vers_pixel(mx, my, w, h);
            std::cout << "PIXEL " << formater2(p.x) << ' ' << formater2(p.y) << '\n';
        } else if (cmd == "DEPLACE") {
            double dx = 0.0;
            double dy = 0.0;
            std::cin >> dx >> dy;
            cam.deplace(dx, dy);
        } else if (cmd == "ZOOM") {
            double f = 1.0;
            double px = 0.0;
            double py = 0.0;
            std::cin >> f >> px >> py;
            cam.zoom_au_pixel(f, px, py, w, h);
        } else if (cmd == "GRILLE") {
            double m = 1.0;
            std::cin >> m;
            std::cout << "GRILLE " << formater6(cam.pas_grille(m)) << '\n';
        } else if (cmd == "ORIGINE") {
            cam.origine();
        }
    }

    std::cout << "CENTRE " << formater2(cam.cx) << ' ' << formater2(cam.cy) << '\n';
    std::cout << "ZOOM " << formater2(cam.zoom) << '\n';
    return 0;
}

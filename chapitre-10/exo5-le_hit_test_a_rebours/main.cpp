#include <cmath>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Image {
    std::string nom;
    double x = 0.0;
    double y = 0.0;
    double largeur = 0.0;
    double hauteur = 0.0;
    double echelle = 1.0;
};

bool touche(const Image &img, double px, double py) {
    const double demi_l = img.largeur * img.echelle * 0.5;
    const double demi_h = img.hauteur * img.echelle * 0.5;
    return std::fabs(px - img.x) <= demi_l + 1e-12 &&
           std::fabs(py - img.y) <= demi_h + 1e-12;
}

} // namespace

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Image> images;
    images.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        Image img;
        std::cin >> img.nom >> img.x >> img.y >> img.largeur >> img.hauteur >> img.echelle;
        images.push_back(img);
    }

    int q = 0;
    if (!(std::cin >> q)) {
        return 0;
    }

    int erreurs = 0;
    for (int k = 1; k <= q; ++k) {
        double px = 0.0;
        double py = 0.0;
        std::cin >> px >> py;

        std::string a = "AUCUN";
        for (int i = n - 1; i >= 0; --i) {
            if (touche(images[static_cast<std::size_t>(i)], px, py)) {
                a = images[static_cast<std::size_t>(i)].nom;
                break;
            }
        }

        std::string b = "AUCUN";
        for (int i = 0; i < n; ++i) {
            if (touche(images[static_cast<std::size_t>(i)], px, py)) {
                b = images[static_cast<std::size_t>(i)].nom;
                break;
            }
        }

        if (a != b) {
            ++erreurs;
        }
        std::cout << "CLIC " << k << ' ' << a << ' ' << b << '\n';
    }

    std::cout << "ERREURS " << erreurs << '\n';
    return 0;
}

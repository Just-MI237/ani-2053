#include <iostream>
#include <string>

int main() {
    std::string motFenetre;
    long long w = 0, h = 0;
    if (!(std::cin >> motFenetre >> w >> h)) {
        return 0;
    }

    std::string motVue, motZoom;
    long long cx = 0, cy = 0, z = 1;
    std::cin >> motVue >> cx >> cy >> motZoom >> z;

    auto projX = [&](long long x) -> long long {
        return (x - cx) * z + w / 2;
    };
    auto projY = [&](long long y) -> long long {
        return (y - cy) * z + h / 2;
    };

    int n = 0;
    std::cin >> n;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string genre;
        long long x = 0, y = 0;
        std::cin >> nom >> genre >> x >> y;

        long long donneX = 0, donneY = 0;
        long long vouluX = 0, vouluY = 0;

        if (genre == "MONDE") {
            donneX = x;
            donneY = y;
            vouluX = projX(x);
            vouluY = projY(y);
        } else if (genre == "MAIN") {
            donneX = projX(x);
            donneY = projY(y);
            vouluX = donneX;
            vouluY = donneY;
        } else {
            donneX = x;
            donneY = y;
            vouluX = x;
            vouluY = y;
        }

        long long avantX = donneX;
        long long avantY = donneY;
        long long apresX = projX(donneX);
        long long apresY = projY(donneY);

        bool justeAvant = (avantX == vouluX && avantY == vouluY);
        bool justeApres = (apresX == vouluX && apresY == vouluY);

        std::string statut;
        if (justeAvant && justeApres) {
            statut = "INTACT";
            ++intacts;
        } else if (!justeAvant && justeApres) {
            statut = "REPARE";
            ++repares;
        } else {
            statut = "CASSE";
            ++casses;
        }

        std::cout << nom << " AVANT " << avantX << ' ' << avantY
                  << " APRES " << apresX << ' ' << apresY
                  << ' ' << statut << '\n';
    }

    std::cout << "REPARES " << repares << '\n';
    std::cout << "CASSES " << casses << '\n';
    std::cout << "INTACTS " << intacts << '\n';

    return 0;
}

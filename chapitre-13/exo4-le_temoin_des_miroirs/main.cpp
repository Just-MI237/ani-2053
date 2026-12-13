#include <iostream>
#include <string>

int main() {
    std::string motMoteur;
    std::string mode;
    if (!(std::cin >> motMoteur >> mode)) {
        return 0;
    }

    bool avecCorrection = (mode == "AVEC_CORRECTION");

    int n = 0;
    std::cin >> n;

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long x = 0, y = 0, w = 0, h = 0;
        int fx = 0, fy = 0;
        std::cin >> nom >> x >> y >> w >> h >> fx >> fy;

        long long baseU0 = x;
        long long baseV0 = y;
        long long baseU1 = x + w;
        long long baseV1 = y + h;

        long long attenduU0 = (fx != 0) ? (x + w) : x;
        long long attenduU1 = (fx != 0) ? x : (x + w);
        long long attenduV0 = (fy != 0) ? (y + h) : y;
        long long attenduV1 = (fy != 0) ? y : (y + h);

        long long u0 = avecCorrection ? attenduU0 : baseU0;
        long long v0 = avecCorrection ? attenduV0 : baseV0;
        long long u1 = avecCorrection ? attenduU1 : baseU1;
        long long v1 = avecCorrection ? attenduV1 : baseV1;

        std::string verdict;
        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            ++aveugles;
        } else if (u0 == attenduU0 && v0 == attenduV0 && u1 == attenduU1 && v1 == attenduV1) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            ++echecs;
        }

        std::cout << nom << ' ' << u0 << ' ' << v0 << ' ' << u1 << ' ' << v1 << ' ' << verdict << '\n';
    }

    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';

    return 0;
}

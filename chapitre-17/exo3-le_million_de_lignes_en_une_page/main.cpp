#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Module {
    std::string nom;
    int couche;
    long long lignes;
};

int coucheIndex(const std::string& couche) {
    if (couche == "FONDATION") return 0;
    if (couche == "SYSTEME") return 1;
    if (couche == "EXECUTION") return 2;
    if (couche == "MOTEUR") return 3;
    if (couche == "APPLICATION") return 4;
    return -1;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    int k = 0;
    if (!(std::cin >> n >> k)) {
        return 0;
    }

    const std::array<std::string, 5> nomsCouches = {
        "FONDATION", "SYSTEME", "EXECUTION", "MOTEUR", "APPLICATION"
    };
    std::array<int, 5> modulesParCouche = {0, 0, 0, 0, 0};
    std::array<long long, 5> lignesParCouche = {0, 0, 0, 0, 0};

    std::vector<Module> modules;
    modules.reserve(static_cast<std::size_t>(n));
    std::unordered_map<std::string, int> coucheDuModule;

    long long totalLignes = 0;
    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string couche;
        long long lignes = 0;
        std::cin >> nom >> couche >> lignes;

        int idx = coucheIndex(couche);
        modules.push_back({nom, idx, lignes});
        coucheDuModule[nom] = idx;
        if (idx >= 0) {
            modulesParCouche[idx]++;
            lignesParCouche[idx] += lignes;
        }
        totalLignes += lignes;
    }

    int m = 0;
    std::cin >> m;
    std::vector<std::string> aRebours;
    int horsCarte = 0;

    for (int i = 0; i < m; ++i) {
        std::string a;
        std::string b;
        std::cin >> a >> b;

        auto itA = coucheDuModule.find(a);
        auto itB = coucheDuModule.find(b);
        if (itA == coucheDuModule.end() || itB == coucheDuModule.end()) {
            horsCarte++;
        } else if (itA->second < itB->second) {
            aRebours.push_back(a + ">" + b);
        }
    }

    std::sort(modules.begin(), modules.end(), [](const Module& x, const Module& y) {
        if (x.lignes != y.lignes) {
            return x.lignes > y.lignes;
        }
        return x.nom < y.nom;
    });

    int aMontrer = std::min(n, k);
    if (aMontrer < 0) {
        aMontrer = 0;
    }

    for (int i = 0; i < 5; ++i) {
        std::cout << nomsCouches[i] << ' ' << modulesParCouche[i] << ' '
                  << lignesParCouche[i] << '\n';
    }
    std::cout << "TOTAL " << n << ' ' << totalLignes << '\n';

    long long lignesMontrees = 0;
    std::cout << "PLUS_GROS";
    if (aMontrer == 0) {
        std::cout << " AUCUN";
    } else {
        for (int i = 0; i < aMontrer; ++i) {
            std::cout << ' ' << modules[static_cast<std::size_t>(i)].nom;
            lignesMontrees += modules[static_cast<std::size_t>(i)].lignes;
        }
    }
    std::cout << '\n';

    long long part = (totalLignes == 0) ? 0 : (lignesMontrees * 100 / totalLignes);
    std::cout << "PART " << part << '\n';

    std::cout << "A_REBOURS " << aRebours.size();
    for (const auto& dep : aRebours) {
        std::cout << ' ' << dep;
    }
    std::cout << '\n';

    std::cout << "HORS_CARTE " << horsCarte << '\n';

    return 0;
}

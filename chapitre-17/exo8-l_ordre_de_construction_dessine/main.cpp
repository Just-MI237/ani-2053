#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<std::string> noms(static_cast<std::size_t>(n));
    std::vector<std::vector<std::string>> rawDeps(static_cast<std::size_t>(n));
    std::unordered_map<std::string, int> idDe;

    for (int i = 0; i < n; ++i) {
        int k = 0;
        std::cin >> noms[static_cast<std::size_t>(i)] >> k;
        idDe[noms[static_cast<std::size_t>(i)]] = i;
        rawDeps[static_cast<std::size_t>(i)].resize(static_cast<std::size_t>(k));
        for (int j = 0; j < k; ++j) {
            std::cin >> rawDeps[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)];
        }
    }

    std::vector<std::vector<int>> deps(static_cast<std::size_t>(n));
    std::vector<std::vector<int>> dependents(static_cast<std::size_t>(n));
    std::vector<int> inDegree(static_cast<std::size_t>(n), 0);
    int externes = 0;

    for (int i = 0; i < n; ++i) {
        for (const auto& d : rawDeps[static_cast<std::size_t>(i)]) {
            auto it = idDe.find(d);
            if (it == idDe.end()) {
                externes++;
            } else {
                int depId = it->second;
                deps[static_cast<std::size_t>(i)].push_back(depId);
                dependents[static_cast<std::size_t>(depId)].push_back(i);
                inDegree[static_cast<std::size_t>(i)]++;
            }
        }
    }

    std::priority_queue<std::string, std::vector<std::string>, std::greater<std::string>> prets;
    for (int i = 0; i < n; ++i) {
        if (inDegree[static_cast<std::size_t>(i)] == 0) {
            prets.push(noms[static_cast<std::size_t>(i)]);
        }
    }

    std::vector<int> ordre;
    ordre.reserve(static_cast<std::size_t>(n));
    std::vector<bool> construit(static_cast<std::size_t>(n), false);

    while (!prets.empty()) {
        std::string curNom = prets.top();
        prets.pop();
        int u = idDe[curNom];
        construit[static_cast<std::size_t>(u)] = true;
        ordre.push_back(u);

        for (int v : dependents[static_cast<std::size_t>(u)]) {
            inDegree[static_cast<std::size_t>(v)]--;
            if (inDegree[static_cast<std::size_t>(v)] == 0) {
                prets.push(noms[static_cast<std::size_t>(v)]);
            }
        }
    }

    std::vector<std::string> socles;
    std::vector<std::string> sommets;
    std::vector<std::string> bloques;

    for (int i = 0; i < n; ++i) {
        if (deps[static_cast<std::size_t>(i)].empty()) {
            socles.push_back(noms[static_cast<std::size_t>(i)]);
        }
        if (dependents[static_cast<std::size_t>(i)].empty()) {
            sommets.push_back(noms[static_cast<std::size_t>(i)]);
        }
        if (!construit[static_cast<std::size_t>(i)]) {
            bloques.push_back(noms[static_cast<std::size_t>(i)]);
        }
    }

    std::sort(socles.begin(), socles.end());
    std::sort(sommets.begin(), sommets.end());
    std::sort(bloques.begin(), bloques.end());

    std::cout << "ORDRE";
    if (ordre.empty()) {
        std::cout << " AUCUN";
    } else {
        for (int u : ordre) {
            std::cout << ' ' << noms[static_cast<std::size_t>(u)];
        }
    }
    std::cout << '\n';

    if (n == 0) {
        std::cout << "CHAINE 0\n";
    } else if (!bloques.empty()) {
        std::cout << "CHAINE INDEFINIE\n";
    } else {
        std::vector<int> hauteur(static_cast<std::size_t>(n), 1);
        for (int u : ordre) {
            int maxDep = 0;
            for (int d : deps[static_cast<std::size_t>(u)]) {
                if (hauteur[static_cast<std::size_t>(d)] > maxDep) {
                    maxDep = hauteur[static_cast<std::size_t>(d)];
                }
            }
            hauteur[static_cast<std::size_t>(u)] = 1 + maxDep;
        }

        int cur = 0;
        for (int i = 1; i < n; ++i) {
            if (hauteur[static_cast<std::size_t>(i)] > hauteur[static_cast<std::size_t>(cur)] ||
                (hauteur[static_cast<std::size_t>(i)] == hauteur[static_cast<std::size_t>(cur)] &&
                 noms[static_cast<std::size_t>(i)] < noms[static_cast<std::size_t>(cur)])) {
                cur = i;
            }
        }

        std::vector<std::string> chaine;
        chaine.push_back(noms[static_cast<std::size_t>(cur)]);
        while (!deps[static_cast<std::size_t>(cur)].empty()) {
            int bestDep = deps[static_cast<std::size_t>(cur)][0];
            for (int d : deps[static_cast<std::size_t>(cur)]) {
                if (hauteur[static_cast<std::size_t>(d)] > hauteur[static_cast<std::size_t>(bestDep)] ||
                    (hauteur[static_cast<std::size_t>(d)] == hauteur[static_cast<std::size_t>(bestDep)] &&
                     noms[static_cast<std::size_t>(d)] < noms[static_cast<std::size_t>(bestDep)])) {
                    bestDep = d;
                }
            }
            cur = bestDep;
            chaine.push_back(noms[static_cast<std::size_t>(cur)]);
        }

        std::reverse(chaine.begin(), chaine.end());
        std::cout << "CHAINE " << chaine.size() << ' ';
        for (std::size_t i = 0; i < chaine.size(); ++i) {
            if (i > 0) {
                std::cout << '>';
            }
            std::cout << chaine[i];
        }
        std::cout << '\n';
    }

    auto afficherListe = [](const std::string& label, const std::vector<std::string>& liste) {
        std::cout << label;
        if (liste.empty()) {
            std::cout << " AUCUN";
        } else {
            for (const auto& s : liste) {
                std::cout << ' ' << s;
            }
        }
        std::cout << '\n';
    };

    afficherListe("SOCLES", socles);
    afficherListe("SOMMETS", sommets);
    std::cout << "EXTERNES " << externes << '\n';
    afficherListe("BLOQUES", bloques);

    return 0;
}

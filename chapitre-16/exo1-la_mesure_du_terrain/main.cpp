#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Fichier {
    std::string nom;
    std::string lieu;
    long long lignes = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    std::vector<Fichier> fichiers;
    fichiers.reserve(static_cast<std::size_t>(n));
    std::unordered_map<std::string, int> indexParNom;

    std::vector<std::string> ordreLieux;
    std::unordered_map<std::string, long long> lignesParLieu;

    long long total = 0;
    for (int i = 0; i < n; ++i) {
        Fichier f;
        std::cin >> f.nom >> f.lieu >> f.lignes;
        indexParNom[f.nom] = i;
        if (lignesParLieu.find(f.lieu) == lignesParLieu.end()) {
            ordreLieux.push_back(f.lieu);
            lignesParLieu[f.lieu] = 0;
        }
        lignesParLieu[f.lieu] += f.lignes;
        total += f.lignes;
        fichiers.push_back(f);
    }

    int m = 0;
    if (!(std::cin >> m)) {
        m = 0;
    }

    std::vector<std::vector<int>> adj(static_cast<std::size_t>(n));
    std::vector<int> degreEntrant(static_cast<std::size_t>(n), 0);

    for (int i = 0; i < m; ++i) {
        std::string a;
        std::string b;
        std::cin >> a >> b;
        const int ia = indexParNom[a];
        const int ib = indexParNom[b];
        adj[static_cast<std::size_t>(ia)].push_back(ib);
        degreEntrant[static_cast<std::size_t>(ib)] += 1;
    }

    long long entrees = 0;
    int meilleurIndex = -1;
    long long meilleurAvec = -1;

    std::vector<int> pile;
    std::vector<int> vu(static_cast<std::size_t>(n), 0);
    int marque = 0;

    for (int i = 0; i < n; ++i) {
        if (degreEntrant[static_cast<std::size_t>(i)] != 0) {
            continue;
        }
        ++marque;
        pile.clear();
        pile.push_back(i);
        vu[static_cast<std::size_t>(i)] = marque;

        long long avec = 0;
        while (!pile.empty()) {
            const int u = pile.back();
            pile.pop_back();
            avec += fichiers[static_cast<std::size_t>(u)].lignes;
            for (int v : adj[static_cast<std::size_t>(u)]) {
                if (vu[static_cast<std::size_t>(v)] != marque) {
                    vu[static_cast<std::size_t>(v)] = marque;
                    pile.push_back(v);
                }
            }
        }

        const long long seul = fichiers[static_cast<std::size_t>(i)].lignes;
        std::cout << fichiers[static_cast<std::size_t>(i)].nom
                  << " SEUL " << seul
                  << " AVEC " << avec << '\n';

        entrees += seul;
        if (meilleurIndex == -1 || avec > meilleurAvec) {
            meilleurIndex = i;
            meilleurAvec = avec;
        }
    }

    for (const std::string &lieu : ordreLieux) {
        std::cout << "LIEU " << lieu << ' ' << lignesParLieu[lieu] << '\n';
    }

    const long long cachees = total - entrees;
    std::cout << "TOTAL " << total << '\n';
    std::cout << "ENTREES " << entrees << '\n';
    std::cout << "CACHEES " << cachees << '\n';

    if (meilleurIndex == -1) {
        std::cout << "COMMENCER_PAR AUCUN\n";
        std::cout << "PART 0\n";
    } else {
        std::cout << "COMMENCER_PAR "
                  << fichiers[static_cast<std::size_t>(meilleurIndex)].nom << '\n';
        const long long part = (total > 0) ? (100LL * meilleurAvec / total) : 0LL;
        std::cout << "PART " << part << '\n';
    }

    return 0;
}

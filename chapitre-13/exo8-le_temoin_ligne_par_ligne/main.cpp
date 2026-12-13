#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct LigneCode {
    int numero = 0;
    std::string auteur;
    std::vector<int> deps;
    std::string texte;
};

static std::string lireLignePropre(std::istream& in, bool& ok) {
    std::string s;
    ok = static_cast<bool>(std::getline(in, s));
    if (ok && !s.empty() && s.back() == '\r') {
        s.pop_back();
    }
    return s;
}

int main() {
    bool ok = false;
    std::string premiere = lireLignePropre(std::cin, ok);
    if (!ok) {
        return 0;
    }

    std::vector<int> lignesDefaut;
    {
        std::istringstream iss(premiere);
        std::string motDefaut;
        int r = 0;
        iss >> motDefaut >> r;
        for (int i = 0; i < r; ++i) {
            int l = 0;
            iss >> l;
            lignesDefaut.push_back(l);
        }
    }

    std::string deuxieme = lireLignePropre(std::cin, ok);
    if (!ok) {
        return 0;
    }
    int n = 0;
    {
        std::istringstream iss(deuxieme);
        iss >> n;
    }

    std::vector<LigneCode> lignes(static_cast<std::size_t>(n) + 1);
    for (int i = 0; i < n; ++i) {
        std::string brute = lireLignePropre(std::cin, ok);
        std::istringstream iss(brute);
        LigneCode lc;
        int d = 0;
        iss >> lc.numero >> lc.auteur >> d;
        lc.deps.reserve(static_cast<std::size_t>(d));
        for (int j = 0; j < d; ++j) {
            int dep = 0;
            iss >> dep;
            lc.deps.push_back(dep);
        }
        if (iss.peek() == ' ') {
            iss.get();
        }
        std::getline(iss, lc.texte);
        if (lc.numero >= 1 && lc.numero <= n) {
            lignes[static_cast<std::size_t>(lc.numero)] = std::move(lc);
        }
    }

    std::vector<bool> gardee(static_cast<std::size_t>(n) + 1, true);
    int essais = 0;
    int refus = 0;
    std::vector<int> decisives;

    for (int k = n; k >= 1; --k) {
        ++essais;
        gardee[static_cast<std::size_t>(k)] = false;

        bool compile = true;
        for (int j = 1; j <= n && compile; ++j) {
            if (!gardee[static_cast<std::size_t>(j)]) {
                continue;
            }
            for (int dep : lignes[static_cast<std::size_t>(j)].deps) {
                if (dep >= 1 && dep <= n && !gardee[static_cast<std::size_t>(dep)]) {
                    compile = false;
                    break;
                }
            }
        }

        if (!compile) {
            gardee[static_cast<std::size_t>(k)] = true;
            ++refus;
            continue;
        }

        bool defautPresent = true;
        for (int l : lignesDefaut) {
            if (l >= 1 && l <= n && !gardee[static_cast<std::size_t>(l)]) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            gardee[static_cast<std::size_t>(k)] = true;
            decisives.push_back(k);
        }
    }

    std::sort(decisives.begin(), decisives.end());

    int nbGardees = 0;
    for (int k = 1; k <= n; ++k) {
        if (gardee[static_cast<std::size_t>(k)]) {
            ++nbGardees;
            std::cout << k << ' ' << lignes[static_cast<std::size_t>(k)].texte << '\n';
        }
    }

    std::cout << "LIGNES " << nbGardees << '\n';
    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "REFUS " << refus << '\n';
    std::cout << "DECISIVES";
    for (int k : decisives) {
        std::cout << ' ' << k;
    }
    std::cout << '\n';

    int premiereApp = -1;
    for (int k : decisives) {
        if (lignes[static_cast<std::size_t>(k)].auteur == "APP") {
            premiereApp = k;
            break;
        }
    }

    if (premiereApp != -1) {
        std::cout << "VERDICT REGARDEZ_LIGNE " << premiereApp << '\n';
    } else {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}

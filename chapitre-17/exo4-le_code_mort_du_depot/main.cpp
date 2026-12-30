#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

bool correspondMacro(const std::string& nom, const std::vector<std::string>& prefixes) {
    for (const auto& p : prefixes) {
        if (p.size() <= nom.size() && nom.compare(0, p.size(), p) == 0) {
            return true;
        }
    }
    return false;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> membres;
    std::unordered_map<std::string, int> lectures;
    std::unordered_map<std::string, int> ecritures;
    std::vector<std::string> macros;
    std::unordered_map<std::string, std::string> tris;

    std::string type;
    while (std::cin >> type) {
        if (type == "MEMBRE") {
            std::string nom;
            std::cin >> nom;
            membres.push_back(nom);
        } else if (type == "ECRIT") {
            std::string nom;
            std::string lieu;
            std::cin >> nom >> lieu;
            ecritures[nom]++;
        } else if (type == "LIT") {
            std::string nom;
            std::string lieu;
            std::cin >> nom >> lieu;
            lectures[nom]++;
        } else if (type == "MACRO") {
            std::string prefixe;
            std::cin >> prefixe;
            macros.push_back(prefixe);
        } else if (type == "TRI") {
            std::string nom;
            std::string verdict;
            std::cin >> nom >> verdict;
            tris[nom] = verdict;
        }
    }

    int lus = 0;
    int morts = 0;
    int douteux = 0;
    int tries = 0;
    int fauxPositifs = 0;
    int defauts = 0;
    int vraisPositifs = 0;

    for (const auto& nom : membres) {
        auto itLit = lectures.find(nom);
        if (itLit != lectures.end() && itLit->second > 0) {
            lus++;
            continue;
        }

        int e = 0;
        auto itEcrit = ecritures.find(nom);
        if (itEcrit != ecritures.end()) {
            e = itEcrit->second;
        }

        if (correspondMacro(nom, macros)) {
            douteux++;
            std::cout << nom << " DOUTEUX " << e << '\n';
        } else {
            morts++;
            auto itTri = tris.find(nom);
            if (itTri != tris.end()) {
                const std::string& verdict = itTri->second;
                std::cout << nom << " MORT " << e << ' ' << verdict << '\n';
                tries++;
                if (verdict == "FAUX_POSITIF") {
                    fauxPositifs++;
                } else if (verdict == "DEFAUT") {
                    defauts++;
                    vraisPositifs++;
                } else if (verdict == "RESTE") {
                    vraisPositifs++;
                }
            } else {
                std::cout << nom << " MORT " << e << '\n';
            }
        }
    }

    std::cout << "LUS " << lus << '\n';
    std::cout << "MORTS " << morts << '\n';
    std::cout << "DOUTEUX " << douteux << '\n';
    std::cout << "TRIES " << tries << '\n';
    std::cout << "FAUX_POSITIFS " << fauxPositifs << '\n';
    std::cout << "DEFAUTS " << defauts << '\n';
    if (tries == 0) {
        std::cout << "PRECISION NON_MESUREE\n";
    } else {
        std::cout << "PRECISION " << vraisPositifs << '/' << tries << '\n';
    }

    return 0;
}

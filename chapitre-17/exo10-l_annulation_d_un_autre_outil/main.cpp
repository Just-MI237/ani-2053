#include <cstddef>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

using Etat = std::map<std::string, std::string>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t profondeur = 0;
    if (!(std::cin >> profondeur)) {
        return 0;
    }

    Etat etat;
    std::deque<Etat> pileAnnule;
    std::vector<Etat> pileRefait;
    std::set<std::string> vivantes;
    long long liberees = 0;

    bool precGlisseAccepte = false;
    long long precGeste = -1;

    auto empilerAnnule = [&](const Etat& instantane) {
        pileAnnule.push_back(instantane);
        if (pileAnnule.size() > profondeur) {
            pileAnnule.pop_front();
        }
    };

    auto verifierLiberations = [&]() {
        std::unordered_set<std::string> citees;
        for (const auto& kv : etat) {
            citees.insert(kv.second);
        }
        for (const auto& inst : pileAnnule) {
            for (const auto& kv : inst) {
                citees.insert(kv.second);
            }
        }
        for (const auto& inst : pileRefait) {
            for (const auto& kv : inst) {
                citees.insert(kv.second);
            }
        }

        std::vector<std::string> aLiberer;
        for (const auto& res : vivantes) {
            if (citees.find(res) == citees.end()) {
                aLiberer.push_back(res);
            }
        }
        for (const auto& res : aLiberer) {
            std::cout << "LIBERE " << res << '\n';
            vivantes.erase(res);
            liberees++;
        }
    };

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "AJOUTE") {
            std::string elem;
            std::string res;
            std::cin >> elem >> res;
            if (etat.find(elem) == etat.end()) {
                empilerAnnule(etat);
                pileRefait.clear();
                etat[elem] = res;
                vivantes.insert(res);
            }
            precGlisseAccepte = false;
        } else if (cmd == "SUPPRIME") {
            std::string elem;
            std::cin >> elem;
            if (etat.find(elem) != etat.end()) {
                empilerAnnule(etat);
                pileRefait.clear();
                etat.erase(elem);
            }
            precGlisseAccepte = false;
        } else if (cmd == "GLISSE") {
            std::string elem;
            long long geste = 0;
            std::cin >> elem >> geste;
            if (etat.find(elem) != etat.end()) {
                if (!(precGlisseAccepte && precGeste == geste)) {
                    empilerAnnule(etat);
                    pileRefait.clear();
                }
                precGlisseAccepte = true;
                precGeste = geste;
            } else {
                precGlisseAccepte = false;
            }
        } else if (cmd == "ANNULE") {
            if (!pileAnnule.empty()) {
                pileRefait.push_back(etat);
                etat = std::move(pileAnnule.back());
                pileAnnule.pop_back();
            }
            precGlisseAccepte = false;
        } else if (cmd == "REFAIT") {
            if (!pileRefait.empty()) {
                empilerAnnule(etat);
                etat = std::move(pileRefait.back());
                pileRefait.pop_back();
            }
            precGlisseAccepte = false;
        }

        verifierLiberations();
    }

    std::cout << "ELEMENTS " << etat.size() << '\n';
    std::cout << "ANNULABLES " << pileAnnule.size() << '\n';
    std::cout << "REFAISABLES " << pileRefait.size() << '\n';
    std::cout << "VIVANTES " << vivantes.size() << '\n';
    std::cout << "LIBEREES " << liberees << '\n';

    return 0;
}

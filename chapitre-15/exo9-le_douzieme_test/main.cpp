#include <cstddef>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::size_t profondeur = 0;
    long long valeur = 0;
    if (!(std::cin >> profondeur >> valeur)) {
        return 0;
    }

    std::deque<long long> passes;
    std::vector<long long> futurs;
    long long dernier_geste = 0;
    long long empiles = 0;
    long long fusionnes = 0;
    long long oublies = 0;

    std::string ordre;
    while (std::cin >> ordre) {
        if (ordre == "AVANT") {
            long long g = 0;
            std::cin >> g;
            if (g != 0 && g == dernier_geste && !passes.empty()) {
                ++fusionnes;
            } else {
                dernier_geste = g;
                passes.push_back(valeur);
                ++empiles;
                futurs.clear();
                while (passes.size() > profondeur) {
                    passes.pop_front();
                    ++oublies;
                }
            }
        } else if (ordre == "POSER") {
            long long v = 0;
            std::cin >> v;
            valeur = v;
        } else if (ordre == "FIN") {
            dernier_geste = 0;
        } else if (ordre == "ANNULER") {
            if (passes.empty()) {
                std::cout << "ANNULER RIEN\n";
            } else {
                futurs.push_back(valeur);
                valeur = passes.back();
                passes.pop_back();
                dernier_geste = 0;
                std::cout << "ANNULER " << valeur << '\n';
            }
        } else if (ordre == "REFAIRE") {
            if (futurs.empty()) {
                std::cout << "REFAIRE RIEN\n";
            } else {
                passes.push_back(valeur);
                valeur = futurs.back();
                futurs.pop_back();
                dernier_geste = 0;
                std::cout << "REFAIRE " << valeur << '\n';
            }
        } else if (ordre == "VIDER") {
            passes.clear();
            futurs.clear();
            dernier_geste = 0;
        }
    }

    std::cout << "VALEUR " << valeur << '\n';
    std::cout << "PASSES " << passes.size() << '\n';
    std::cout << "FUTURS " << futurs.size() << '\n';
    std::cout << "EMPILES " << empiles << '\n';
    std::cout << "FUSIONNES " << fusionnes << '\n';
    std::cout << "OUBLIES " << oublies << '\n';

    return 0;
}

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> dossiers;
    int racine = 0;
    int fichiers = 0;
    std::string chemin;

    while (std::cin >> chemin) {
        ++fichiers;
        const std::size_t pos = chemin.find('/');
        if (pos == std::string::npos) {
            ++racine;
        } else {
            ++dossiers[chemin.substr(0, pos)];
        }
    }

    for (const auto &kv : dossiers) {
        std::cout << kv.first << " " << kv.second << "\n";
    }

    std::string deborde = "AUCUN";
    if (dossiers.size() >= 2) {
        std::string max_nom;
        int max_val = -1;
        int second_val = -1;
        for (const auto &kv : dossiers) {
            if (kv.second > max_val) {
                second_val = max_val;
                max_val = kv.second;
                max_nom = kv.first;
            } else if (kv.second > second_val) {
                second_val = kv.second;
            }
        }
        if (max_val >= 6 && max_val >= 3 * second_val) {
            deborde = max_nom;
        }
    }

    std::cout << "RACINE " << racine << "\n"
              << "DOSSIERS " << dossiers.size() << "\n"
              << "FICHIERS " << fichiers << "\n"
              << "DEBORDE " << deborde << "\n";
    return 0;
}

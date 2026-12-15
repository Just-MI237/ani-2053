#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::uint64_t binaires = 0;
    std::uint64_t textes = 0;
    std::uint64_t total_sommets = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream iss(ligne);
        std::string cmd;
        if (!(iss >> cmd)) {
            continue;
        }

        if (cmd == "FICHIER") {
            std::string nom;
            std::uint64_t taille = 0;
            std::uint64_t n = 0;
            if (!(iss >> nom >> taille >> n)) {
                continue;
            }
            if (taille >= 84ULL && taille == 84ULL + 50ULL * n) {
                const std::uint64_t sommets = 3ULL * n;
                std::cout << nom << " BINAIRE " << n << " TRIANGLES " << sommets << " SOMMETS\n";
                ++binaires;
                total_sommets += sommets;
            } else {
                std::cout << nom << " TEXTE\n";
                ++textes;
            }
        } else if (cmd == "EXPORT") {
            std::string nom;
            std::uint64_t t = 0;
            if (!(iss >> nom >> t)) {
                continue;
            }
            std::cout << nom << " TAILLE " << (84ULL + 50ULL * t) << '\n';
        } else if (cmd == "SOURCE") {
            std::vector<std::string> garde;
            std::vector<std::string> perdu;
            std::string prop;
            while (iss >> prop) {
                if (prop == "POSITION" || prop == "NORMALE") {
                    garde.push_back(prop);
                } else {
                    perdu.push_back(prop);
                }
            }

            std::cout << "GARDE";
            if (garde.empty()) {
                std::cout << " AUCUNE";
            } else {
                for (const std::string &p : garde) {
                    std::cout << ' ' << p;
                }
            }
            std::cout << '\n';

            std::cout << "PERDU";
            if (perdu.empty()) {
                std::cout << " AUCUNE";
            } else {
                for (const std::string &p : perdu) {
                    std::cout << ' ' << p;
                }
            }
            std::cout << '\n';
        }
    }

    std::cout << "BINAIRES " << binaires << '\n';
    std::cout << "TEXTES " << textes << '\n';
    std::cout << "SOMMETS " << total_sommets << '\n';

    return 0;
}

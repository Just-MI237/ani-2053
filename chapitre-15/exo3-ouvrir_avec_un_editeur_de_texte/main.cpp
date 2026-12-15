#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    long long sommets = 0;
    long long uv = 0;
    long long normales = 0;
    long long faces = 0;
    long long triangles = 0;
    bool uv_utilisees = false;
    std::vector<std::string> objets;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream iss(ligne);
        std::string mot;
        if (!(iss >> mot)) {
            continue;
        }

        if (mot == "v") {
            ++sommets;
        } else if (mot == "vt") {
            ++uv;
        } else if (mot == "vn") {
            ++normales;
        } else if (mot == "o") {
            std::string nom;
            if (iss >> nom) {
                objets.push_back(nom);
            }
        } else if (mot == "f") {
            long long coins = 0;
            std::string coin;
            while (iss >> coin) {
                if (coin[0] == '#') {
                    break;
                }
                ++coins;
                const std::size_t s1 = coin.find('/');
                if (s1 != std::string::npos) {
                    const std::size_t s2 = coin.find('/', s1 + 1);
                    const std::size_t len = (s2 == std::string::npos)
                                                ? (coin.size() - s1 - 1)
                                                : (s2 - s1 - 1);
                    if (len > 0) {
                        uv_utilisees = true;
                    }
                }
            }
            ++faces;
            if (coins >= 3) {
                triangles += (coins - 2);
            }
        }
    }

    std::cout << "SOMMETS " << sommets << '\n';
    std::cout << "UV " << uv << '\n';
    std::cout << "NORMALES " << normales << '\n';
    std::cout << "FACES " << faces << '\n';
    std::cout << "TRIANGLES " << triangles << '\n';
    std::cout << "UV_UTILISEES " << (uv_utilisees ? "OUI" : "NON") << '\n';
    std::cout << "OBJETS " << objets.size();
    for (const std::string &nom : objets) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';

    return 0;
}

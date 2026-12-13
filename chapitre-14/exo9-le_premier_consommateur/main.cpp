#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::set<std::string> offres;
    std::vector<std::string> ordre;
    std::map<std::string, int> calculs;
    int appels = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream iss(ligne);
        std::string premier;
        if (!(iss >> premier)) {
            continue;
        }
        if (premier == "OFFRE") {
            std::string nom;
            if (iss >> nom) {
                offres.insert(nom);
            }
        } else {
            std::string action;
            std::string nom;
            if (iss >> action >> nom) {
                if (action == "CALCULE") {
                    if (calculs.find(nom) == calculs.end()) {
                        ordre.push_back(nom);
                    }
                    ++calculs[nom];
                } else if (action == "APPELLE") {
                    ++appels;
                }
            }
        }
    }

    int manques = 0;
    int doublons = 0;
    std::string premier_manque = "AUCUN";
    int max_manque = 0;

    for (const std::string &nom : ordre) {
        const int k = calculs[nom];
        if (offres.count(nom) > 0) {
            std::cout << nom << " DOUBLON " << k << "\n";
            ++doublons;
        } else {
            std::cout << nom << " MANQUE " << k << "\n";
            ++manques;
            if (k > max_manque) {
                max_manque = k;
                premier_manque = nom;
            }
        }
    }

    std::cout << "APPELS " << appels << "\n"
              << "MANQUES " << manques << "\n"
              << "DOUBLONS " << doublons << "\n"
              << "PREMIER_MANQUE " << premier_manque << "\n";
    return 0;
}

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Patch {
    std::string nom;
    long long lignes = 0;
    long long contacts = 0;
    long long touchees = 0;
};

int main() {
    std::vector<Patch> patches;
    bool a_patch = false;
    bool existant = false;
    bool dans_bloc = false;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        if (ligne.empty()) {
            continue;
        }
        if (ligne.rfind("PATCH ", 0) == 0) {
            std::istringstream iss(ligne);
            std::string mot;
            std::string nom;
            iss >> mot >> nom;
            patches.push_back({nom, 0, 0, 0});
            a_patch = true;
            existant = false;
            dans_bloc = false;
        } else if (ligne.rfind("FICHIER ", 0) == 0) {
            std::istringstream iss(ligne);
            std::string mot;
            std::string nom_fichier;
            std::string genre;
            iss >> mot >> nom_fichier >> genre;
            existant = (genre == "EXISTANT");
            dans_bloc = false;
        } else if (a_patch) {
            const char c = ligne[0];
            if (c == '+') {
                ++patches.back().lignes;
                if (existant && !dans_bloc) {
                    ++patches.back().contacts;
                    dans_bloc = true;
                }
            } else if (c == '-') {
                ++patches.back().lignes;
                if (existant) {
                    ++patches.back().touchees;
                    if (!dans_bloc) {
                        ++patches.back().contacts;
                        dans_bloc = true;
                    }
                }
            } else if (c == '=') {
                dans_bloc = false;
            }
        }
    }

    if (patches.empty()) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::size_t idx_sur = 0;
    std::size_t idx_court = 0;
    for (std::size_t i = 0; i < patches.size(); ++i) {
        const Patch &p = patches[i];
        const long long risque = p.contacts + p.touchees;
        const std::string verdict = (p.touchees == 0) ? "AJOUT" : "MODIFICATION";
        std::cout << p.nom << " LIGNES " << p.lignes
                  << " CONTACTS " << p.contacts
                  << " TOUCHEES " << p.touchees
                  << " RISQUE " << risque
                  << " VERDICT " << verdict << "\n";

        if (risque < patches[idx_sur].contacts + patches[idx_sur].touchees) {
            idx_sur = i;
        }
        if (p.lignes < patches[idx_court].lignes) {
            idx_court = i;
        }
    }

    std::cout << "LE_PLUS_SUR " << patches[idx_sur].nom << "\n"
              << "LE_PLUS_COURT " << patches[idx_court].nom << "\n";
    return 0;
}

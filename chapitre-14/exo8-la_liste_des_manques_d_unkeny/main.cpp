#include <iostream>
#include <string>
#include <vector>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<std::string> maintenant;
    std::vector<std::string> decouper;
    std::vector<std::string> en_passant;
    std::vector<std::string> jamais;

    int offerts = 0;
    int dettes = 0;
    int ecartes = 0;

    for (int i = 0; i < n; ++i) {
        std::string genre;
        if (!(std::cin >> genre)) {
            break;
        }
        if (genre == "QUESTION") {
            std::string nom;
            std::string reponse;
            std::string valeur;
            std::string cout;
            std::cin >> nom >> reponse >> valeur >> cout;
            if (reponse == "OUI") {
                ++offerts;
            } else if (reponse == "NON") {
                if (valeur == "FORTE" && cout == "FAIBLE") {
                    maintenant.push_back(nom);
                } else if (valeur == "FORTE" && cout == "ELEVE") {
                    decouper.push_back(nom);
                } else if (valeur == "FAIBLE" && cout == "FAIBLE") {
                    en_passant.push_back(nom);
                } else {
                    jamais.push_back(nom);
                }
            }
        } else if (genre == "DETTE") {
            std::string nom;
            std::cin >> nom;
            ++dettes;
        } else {
            std::string nom;
            std::cin >> nom;
            ++ecartes;
        }
    }

    for (const std::string &nom : maintenant) {
        std::cout << nom << " MAINTENANT\n";
    }
    for (const std::string &nom : decouper) {
        std::cout << nom << " DECOUPER\n";
    }
    for (const std::string &nom : en_passant) {
        std::cout << nom << " EN_PASSANT\n";
    }
    for (const std::string &nom : jamais) {
        std::cout << nom << " JAMAIS\n";
    }

    const int manques = static_cast<int>(maintenant.size() + decouper.size() +
                                         en_passant.size() + jamais.size());
    std::string liste;
    if (manques == 0) {
        liste = "VIDE";
    } else if (manques >= 3 && jamais.empty()) {
        liste = "SANS_REFUS";
    } else {
        liste = "DECIDEE";
    }

    std::cout << "OFFERTS " << offerts << "\n"
              << "MANQUES " << manques << "\n"
              << "DETTES " << dettes << "\n"
              << "ECARTES " << ecartes << "\n"
              << "LISTE " << liste << "\n";
    return 0;
}

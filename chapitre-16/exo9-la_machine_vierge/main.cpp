#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::pair<std::string, std::string>> besoins;
    std::unordered_set<std::string> dossier;
    std::vector<std::string> actions;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream iss(ligne);
        std::string motCle;
        if (!(iss >> motCle)) {
            continue;
        }
        if (motCle == "BESOIN") {
            std::string nom;
            std::string moment;
            if (iss >> nom >> moment) {
                besoins.push_back({nom, moment});
            }
        } else if (motCle == "LIVRE") {
            std::string nom;
            if (iss >> nom) {
                dossier.insert(nom);
            }
        } else if (motCle == "SEANCE") {
            std::string act;
            while (iss >> act) {
                actions.push_back(act);
            }
        }
    }

    std::vector<std::string> moments;
    moments.reserve(1 + actions.size());
    moments.push_back("LANCEMENT");
    for (const std::string &act : actions) {
        moments.push_back(act);
    }

    std::unordered_set<std::string> momentsEssayes(moments.begin(), moments.end());

    int essais = 0;
    int ajoutes = 0;

    while (true) {
        essais += 1;
        bool trouveManque = false;
        for (const std::string &m : moments) {
            for (const auto &b : besoins) {
                if (b.second == m && dossier.find(b.first) == dossier.end()) {
                    std::cout << "ESSAI " << essais << ' ' << m << " MANQUE " << b.first << '\n';
                    dossier.insert(b.first);
                    ajoutes += 1;
                    trouveManque = true;
                    break;
                }
            }
            if (trouveManque) {
                break;
            }
        }
        if (!trouveManque) {
            std::cout << "ESSAI " << essais << " OK\n";
            break;
        }
    }

    std::vector<std::string> risques;
    std::unordered_set<std::string> dejaRisque;
    for (const auto &b : besoins) {
        if (momentsEssayes.find(b.second) == momentsEssayes.end() &&
            dossier.find(b.first) == dossier.end()) {
            if (dejaRisque.insert(b.first).second) {
                risques.push_back(b.first);
            }
        }
    }

    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "AJOUTES " << ajoutes << '\n';
    std::cout << "RISQUES";
    if (risques.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string &r : risques) {
            std::cout << ' ' << r;
        }
        std::cout << '\n';
    }

    return 0;
}

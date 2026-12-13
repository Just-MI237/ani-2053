#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> membres;
    std::set<std::string> membres_vus;
    std::vector<std::string> methodes_publiques;
    std::set<std::string> methodes_vues;
    std::set<std::string> appelants;
    std::set<std::string> applications;
    bool moteur = false;
    long long corps_evites = 0;

    std::string genre;
    while (std::cin >> genre) {
        if (genre == "MEMBRE") {
            std::string nom;
            std::cin >> nom;
            if (membres_vus.insert(nom).second) {
                membres.push_back(nom);
            }
        } else if (genre == "METHODE") {
            std::string nom;
            std::string acces;
            std::cin >> nom >> acces;
            if (acces == "PUBLIQUE" && methodes_vues.insert(nom).second) {
                methodes_publiques.push_back(nom);
            }
        } else if (genre == "CORPS") {
            std::string nom;
            long long lignes = 0;
            std::cin >> nom >> lignes;
            corps_evites += lignes;
        } else if (genre == "APPEL") {
            std::string chemin;
            std::cin >> chemin;
            appelants.insert(chemin);
            if (chemin.rfind("Engine/", 0) == 0 || chemin.rfind("Kernel/", 0) == 0) {
                moteur = true;
            } else if (chemin.rfind("Applications/", 0) == 0) {
                const std::size_t debut = 13;
                const std::size_t fin = chemin.find('/', debut);
                if (fin == std::string::npos) {
                    applications.insert(chemin.substr(debut));
                } else {
                    applications.insert(chemin.substr(debut, fin - debut));
                }
            }
        }
    }

    std::cout << "POSSEDE " << membres.size();
    for (const std::string &m : membres) {
        std::cout << " " << m;
    }
    std::cout << "\n";

    std::cout << "APPELE_PAR ";
    if (appelants.empty()) {
        std::cout << "PERSONNE";
    } else if (moteur) {
        std::cout << "MOTEUR";
    } else if (applications.size() == 1) {
        std::cout << "UNE_APPLICATION " << *applications.begin();
    } else {
        std::cout << "APPLICATIONS " << applications.size();
    }
    std::cout << "\n";

    std::cout << "APPELANTS " << appelants.size() << "\n";

    std::cout << "PROMET " << methodes_publiques.size();
    for (const std::string &p : methodes_publiques) {
        std::cout << " " << p;
    }
    std::cout << "\n";

    std::cout << "CORPS_EVITES " << corps_evites << "\n";
    std::cout << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << "\n";
    return 0;
}

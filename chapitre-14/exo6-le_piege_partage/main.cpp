#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct InfoPiege {
    std::set<std::string> apps;
    int commentaires = 0;
    bool a_correction = false;
    std::string endroit;
    long long appelants = 0;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<std::string> ordre;
    std::map<std::string, InfoPiege> pieges;

    for (int i = 0; i < n; ++i) {
        std::string app;
        std::string lieu;
        std::string etiquette;
        std::cin >> app >> lieu >> etiquette;
        if (pieges.find(etiquette) == pieges.end()) {
            ordre.push_back(etiquette);
        }
        pieges[etiquette].apps.insert(app);
        ++pieges[etiquette].commentaires;
    }

    int m = 0;
    if (std::cin >> m) {
        for (int i = 0; i < m; ++i) {
            std::string etiquette;
            std::string endroit;
            long long appelants = 0;
            std::cin >> etiquette >> endroit >> appelants;
            auto it = pieges.find(etiquette);
            if (it == pieges.end()) {
                continue;
            }
            if (!it->second.a_correction || appelants < it->second.appelants) {
                it->second.a_correction = true;
                it->second.endroit = endroit;
                it->second.appelants = appelants;
            }
        }
    }

    int nb_biblio = 0;
    int nb_locaux = 0;
    int commentaires_evites = 0;
    long long casse_total = 0;

    for (const std::string &etiquette : ordre) {
        const InfoPiege &info = pieges[etiquette];
        const int k = static_cast<int>(info.apps.size());
        if (k >= 2) {
            ++nb_biblio;
            commentaires_evites += info.commentaires;
            if (info.a_correction) {
                std::cout << etiquette << " BIBLIOTHEQUE " << k
                          << " CORRIGER " << info.endroit
                          << " CASSE " << info.appelants << "\n";
                casse_total += info.appelants;
            } else {
                std::cout << etiquette << " BIBLIOTHEQUE " << k << " CORRIGER AUCUN\n";
            }
        } else {
            ++nb_locaux;
            std::cout << etiquette << " LOCAL " << k << "\n";
        }
    }

    std::cout << "BIBLIOTHEQUE " << nb_biblio << "\n"
              << "LOCAUX " << nb_locaux << "\n"
              << "COMMENTAIRES_EVITES " << commentaires_evites << "\n"
              << "CASSE_TOTAL " << casse_total << "\n";
    return 0;
}

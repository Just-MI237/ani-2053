#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

bool EstGlue(const std::string &besoin) {
    return besoin == "FENETRE" || besoin == "SOURIS" || besoin == "CLAVIER" || besoin == "GPU";
}

bool EstDecouper(const std::string &besoin) {
    return besoin == "DISQUE" || besoin == "HORLOGE" || besoin == "RESEAU";
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string motCle;
    int nbIntouchables = 0;
    if (!(std::cin >> motCle >> nbIntouchables)) {
        return 0;
    }

    std::unordered_set<std::string> intouchables;
    for (int i = 0; i < nbIntouchables; ++i) {
        std::string partie;
        std::cin >> partie;
        intouchables.insert(partie);
    }

    int nbComposants = 0;
    std::cin >> nbComposants;

    int nbPurs = 0;
    int nbARevoir = 0;
    int nbFiletsAPoser = 0;
    std::vector<std::string> prets;

    for (int i = 0; i < nbComposants; ++i) {
        std::string nom;
        int nbBesoins = 0;
        std::cin >> nom >> nbBesoins;

        bool aGlue = false;
        bool aDecouper = false;
        for (int j = 0; j < nbBesoins; ++j) {
            std::string besoin;
            std::cin >> besoin;
            if (EstGlue(besoin)) {
                aGlue = true;
            } else if (EstDecouper(besoin)) {
                aDecouper = true;
            }
        }

        int nbTouches = 0;
        std::cin >> nbTouches;
        std::string premiereIntouchable;
        for (int j = 0; j < nbTouches; ++j) {
            std::string partie;
            std::cin >> partie;
            if (premiereIntouchable.empty() && intouchables.count(partie) > 0) {
                premiereIntouchable = partie;
            }
        }

        int nbTestsExistants = 0;
        std::cin >> nbTestsExistants;

        std::string lieu;
        if (aGlue) {
            lieu = "GLUE";
        } else if (aDecouper) {
            lieu = "DECOUPER";
        } else {
            lieu = "FICHIER_PUR";
            ++nbPurs;
        }

        bool intact = premiereIntouchable.empty();
        if (!intact) {
            ++nbARevoir;
        }

        bool filetExistant = (nbTestsExistants > 0);
        if (!filetExistant) {
            ++nbFiletsAPoser;
        }

        if (intact && filetExistant) {
            prets.push_back(nom);
        }

        std::cout << nom << ' ' << lieu << ' ';
        if (intact) {
            std::cout << "INTACT ";
        } else {
            std::cout << "REVOIR " << premiereIntouchable << ' ';
        }
        std::cout << (filetExistant ? "FILET_EXISTANT" : "FILET_D_ABORD") << '\n';
    }

    std::cout << "PURS " << nbPurs << '\n';
    std::cout << "A_REVOIR " << nbARevoir << '\n';
    std::cout << "FILETS_A_POSER " << nbFiletsAPoser << '\n';
    std::cout << "PRETS";
    if (prets.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string &nom : prets) {
            std::cout << ' ' << nom;
        }
        std::cout << '\n';
    }

    return 0;
}

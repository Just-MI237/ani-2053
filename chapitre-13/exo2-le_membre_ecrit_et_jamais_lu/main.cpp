#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
    std::vector<std::string> ordreDeclares;
    std::unordered_set<std::string> dejaDeclares;
    std::unordered_map<std::string, std::string> premiereEcriture;
    std::unordered_set<std::string> lusDirectement;
    std::unordered_map<std::string, std::vector<std::string>> gettersDuMembre;
    std::unordered_set<std::string> gettersAppeles;

    int ignores = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        std::istringstream iss(ligne);
        std::string lieu;
        std::string genre;
        if (!(iss >> lieu >> genre)) {
            continue;
        }

        if (genre == "COMMENTE") {
            ++ignores;
        } else if (genre == "DECL") {
            std::string membre;
            if (iss >> membre) {
                if (dejaDeclares.insert(membre).second) {
                    ordreDeclares.push_back(membre);
                }
            }
        } else if (genre == "ECRIT") {
            std::string membre;
            if (iss >> membre) {
                if (premiereEcriture.find(membre) == premiereEcriture.end()) {
                    premiereEcriture[membre] = lieu;
                }
            }
        } else if (genre == "LU") {
            std::string membre;
            if (iss >> membre) {
                lusDirectement.insert(membre);
            }
        } else if (genre == "GETTER") {
            std::string getter;
            std::string membre;
            if (iss >> getter >> membre) {
                gettersDuMembre[membre].push_back(getter);
            }
        } else if (genre == "APPEL") {
            std::string getter;
            if (iss >> getter) {
                gettersAppeles.insert(getter);
            }
        }
    }

    int morts = 0;
    for (const std::string& membre : ordreDeclares) {
        auto itEcriture = premiereEcriture.find(membre);
        if (itEcriture == premiereEcriture.end()) {
            std::cout << membre << " JAMAIS_ECRIT\n";
            continue;
        }

        bool estLu = (lusDirectement.find(membre) != lusDirectement.end());
        if (!estLu) {
            auto itGetters = gettersDuMembre.find(membre);
            if (itGetters != gettersDuMembre.end()) {
                for (const std::string& getter : itGetters->second) {
                    if (gettersAppeles.find(getter) != gettersAppeles.end()) {
                        estLu = true;
                        break;
                    }
                }
            }
        }

        if (estLu) {
            std::cout << membre << " VIVANT\n";
        } else {
            ++morts;
            std::cout << membre << " MORT " << itEcriture->second << '\n';
        }
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "IGNORES " << ignores << '\n';

    return 0;
}

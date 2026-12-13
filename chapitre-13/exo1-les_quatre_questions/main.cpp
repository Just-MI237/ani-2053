#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string motCouts;
    long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;
    if (!(std::cin >> motCouts >> c1 >> c2 >> c3 >> c4)) {
        return 0;
    }

    int n = 0;
    std::cin >> n;

    int nbChezVous = 0;
    int nbEnDessous = 0;
    long long totalMinutes = 0;
    std::vector<std::string> plusDUneHeure;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string tagArrive, arrive;
        std::string tagLu, lu;
        std::string tagAilleurs, ailleurs;
        std::string tagTemoin, temoin;

        std::cin >> nom
                 >> tagArrive >> arrive
                 >> tagLu >> lu
                 >> tagAilleurs >> ailleurs
                 >> tagTemoin >> temoin;

        std::string etage;
        int questions = 0;
        long long minutes = 0;

        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
            questions = 1;
            minutes = c1;
        } else if (lu == "NON") {
            etage = "EN_DESSOUS";
            questions = 2;
            minutes = c1 + c2;
        } else if (ailleurs == "ECHOUE") {
            etage = "EN_DESSOUS";
            questions = 3;
            minutes = c1 + c2 + c3;
        } else {
            questions = 4;
            minutes = c1 + c2 + c3 + c4;
            if (temoin == "REPRODUIT") {
                etage = "EN_DESSOUS";
            } else {
                etage = "CHEZ_VOUS";
            }
        }

        if (etage == "CHEZ_VOUS") {
            ++nbChezVous;
        } else {
            ++nbEnDessous;
        }

        totalMinutes += minutes;
        if (minutes > 60) {
            plusDUneHeure.push_back(nom);
        }

        std::cout << nom << ' ' << etage << ' ' << questions << ' ' << minutes << '\n';
    }

    std::cout << "CHEZ_VOUS " << nbChezVous << '\n';
    std::cout << "EN_DESSOUS " << nbEnDessous << '\n';
    std::cout << "MINUTES " << totalMinutes << '\n';
    std::cout << "PLUS_D_UNE_HEURE";
    if (plusDUneHeure.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string& nom : plusDUneHeure) {
            std::cout << ' ' << nom;
        }
        std::cout << '\n';
    }

    return 0;
}

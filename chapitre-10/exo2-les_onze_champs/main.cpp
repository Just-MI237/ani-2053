#include <iostream>
#include <string>
#include <vector>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int restent = 0;
    int changes = 0;

    for (int k = 1; k <= n; ++k) {
        long long id = 0;
        double x = 0.0;
        double y = 0.0;
        double echelle = 0.0;
        double rotation = 0.0;
        double opacite = 0.0;
        int miroir_x = 0;
        int miroir_y = 0;
        long long largeur = 0;
        long long hauteur = 0;
        int selectionne = 0;
        std::string chemin;
        unsigned long long octets = 0;

        if (!(std::cin >> id >> x >> y >> echelle >> rotation >> opacite
                       >> miroir_x >> miroir_y >> largeur >> hauteur
                       >> selectionne >> chemin >> octets)) {
            break;
        }

        if (octets == 0) {
            std::cout << "ITEM " << k << " SAUTE\n";
            continue;
        }

        ++restent;
        std::vector<std::string> modifies;
        if (id != 0) {
            modifies.push_back("id");
        }
        if (selectionne != 0) {
            modifies.push_back("selected");
        }
        if (chemin != "-") {
            modifies.push_back("sourcePath");
        }

        std::cout << "ITEM " << k << ' ' << restent;
        if (modifies.empty()) {
            std::cout << " AUCUN";
        } else {
            for (const std::string &champ : modifies) {
                std::cout << ' ' << champ;
            }
            changes += static_cast<int>(modifies.size());
        }
        std::cout << '\n';
    }

    std::cout << "RESTENT " << restent << '\n';
    std::cout << "CHANGES " << changes << '\n';
    return 0;
}

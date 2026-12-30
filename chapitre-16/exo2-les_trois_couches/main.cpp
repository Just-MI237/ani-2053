#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Action {
    std::string kind;
    std::string a;
    std::string b;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::unordered_map<std::string, int> coucheParNom;
    int compteCouche[4] = {0, 0, 0, 0};
    std::vector<Action> actions;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream iss(ligne);
        std::string motCle;
        if (!(iss >> motCle)) {
            continue;
        }
        if (motCle == "COMPOSANT") {
            std::string nom;
            int couche = 0;
            if (iss >> nom >> couche) {
                coucheParNom[nom] = couche;
                if (couche >= 1 && couche <= 3) {
                    compteCouche[couche] += 1;
                }
            }
        } else if (motCle == "UTILISE" || motCle == "TESTE") {
            Action act;
            act.kind = motCle;
            if (iss >> act.a >> act.b) {
                actions.push_back(act);
            }
        }
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;
    std::vector<std::string> aRevoir;
    std::unordered_set<std::string> dejaFautif;

    auto ajouterFautif = [&](const std::string &nom) {
        if (dejaFautif.insert(nom).second) {
            aRevoir.push_back(nom);
        }
    };

    for (const Action &act : actions) {
        if (act.kind == "UTILISE") {
            auto itA = coucheParNom.find(act.a);
            auto itB = coucheParNom.find(act.b);
            std::string verdict;
            if (itA == coucheParNom.end() || itB == coucheParNom.end()) {
                verdict = "INCONNU";
                inconnus += 1;
            } else if (itA->second < itB->second) {
                verdict = "MONTEE";
                montees += 1;
                ajouterFautif(act.a);
            } else {
                verdict = "OK";
            }
            std::cout << "UTILISE " << act.a << ' ' << act.b << ' ' << verdict << '\n';
        } else {
            auto itA = coucheParNom.find(act.a);
            std::string verdict;
            if (itA == coucheParNom.end()) {
                verdict = "INCONNU";
                inconnus += 1;
            } else if (itA->second == 1 || itA->second == 2) {
                verdict = "GARDE_FOU";
                gardeFou += 1;
                ajouterFautif(act.a);
            } else {
                verdict = "OK";
            }
            std::cout << "TESTE " << act.a << ' ' << act.b << ' ' << verdict << '\n';
        }
    }

    std::cout << "COUCHE1 " << compteCouche[1] << '\n';
    std::cout << "COUCHE2 " << compteCouche[2] << '\n';
    std::cout << "COUCHE3 " << compteCouche[3] << '\n';
    std::cout << "MONTEES " << montees << '\n';
    std::cout << "GARDE_FOU " << gardeFou << '\n';
    std::cout << "INCONNUS " << inconnus << '\n';
    std::cout << "A_REVOIR";
    if (aRevoir.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string &nom : aRevoir) {
            std::cout << ' ' << nom;
        }
        std::cout << '\n';
    }

    return 0;
}

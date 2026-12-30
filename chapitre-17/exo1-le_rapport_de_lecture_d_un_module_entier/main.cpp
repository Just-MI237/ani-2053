#include <array>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

struct Affirmation {
    std::string id;
    bool verifiee;
};

int rubriqueIndex(const std::string& rubrique) {
    if (rubrique == "FAIT") return 0;
    if (rubrique == "POSSEDE") return 1;
    if (rubrique == "ENTREES") return 2;
    if (rubrique == "PIEGES") return 3;
    if (rubrique == "DETTES") return 4;
    return -1;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const std::array<std::string, 5> noms = {
        "FAIT", "POSSEDE", "ENTREES", "PIEGES", "DETTES"
    };
    std::array<int, 5> comptes = {0, 0, 0, 0, 0};
    std::array<bool, 5> questionnee = {false, false, false, false, false};

    std::vector<Affirmation> affirmations;
    std::unordered_set<std::string> listees;
    int nbQuestions = 0;

    std::string type;
    while (std::cin >> type) {
        if (type == "AFFIRMATION") {
            std::string rubrique;
            std::string id;
            std::string nature;
            std::string preuve;
            std::cin >> rubrique >> id >> nature >> preuve;

            int idx = rubriqueIndex(rubrique);
            if (idx >= 0) {
                comptes[idx]++;
            }

            bool verifiee = (preuve == "MESURE") ||
                            (preuve == "LU" && nature == "PHRASE");
            affirmations.push_back({id, verifiee});
        } else if (type == "LISTE") {
            std::string id;
            std::cin >> id;
            listees.insert(id);
        } else if (type == "QUESTION") {
            std::string rubrique;
            std::cin >> rubrique;
            nbQuestions++;
            int idx = rubriqueIndex(rubrique);
            if (idx >= 0) {
                questionnee[idx] = true;
            }
        }
    }

    int verifiees = 0;
    std::vector<std::string> nonVerifiees;
    std::vector<std::string> oubliees;

    for (const auto& aff : affirmations) {
        if (aff.verifiee) {
            verifiees++;
        } else {
            nonVerifiees.push_back(aff.id);
            if (listees.find(aff.id) == listees.end()) {
                oubliees.push_back(aff.id);
            }
        }
    }

    bool incomplet = false;
    for (int i = 0; i < 5; ++i) {
        std::cout << noms[i] << ' ' << comptes[i] << '\n';
        if (comptes[i] == 0) {
            incomplet = true;
        }
    }

    std::cout << "VERIFIEES " << verifiees << '\n';

    std::cout << "NON_VERIFIEES " << nonVerifiees.size();
    for (const auto& id : nonVerifiees) {
        std::cout << ' ' << id;
    }
    std::cout << '\n';

    std::cout << "OUBLIEES " << oubliees.size();
    for (const auto& id : oubliees) {
        std::cout << ' ' << id;
    }
    std::cout << '\n';

    std::cout << "QUESTIONS " << nbQuestions << '\n';

    std::cout << "A_REPRENDRE";
    bool aReprendre = false;
    for (int i = 0; i < 5; ++i) {
        if (questionnee[i]) {
            std::cout << ' ' << noms[i];
            aReprendre = true;
        }
    }
    if (!aReprendre) {
        std::cout << " AUCUNE";
    }
    std::cout << '\n';

    std::string verdict;
    if (incomplet) {
        verdict = "INCOMPLET";
    } else if (!oubliees.empty()) {
        verdict = "OUBLIS";
    } else if (nbQuestions > 0) {
        verdict = "A_CORRIGER";
    } else {
        verdict = "UTILISABLE";
    }
    std::cout << "VERDICT " << verdict << '\n';

    return 0;
}

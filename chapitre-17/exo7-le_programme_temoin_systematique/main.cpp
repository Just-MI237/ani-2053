#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::unordered_set<std::string> classesVues;
    int serie = 0;
    int agit = 0;
    int negatifsConfirmes = 0;
    int selonLeCas = 0;
    int aReprendre = 0;

    for (int i = 0; i < n; ++i) {
        std::string classe;
        std::string propriete;
        long long lignes = 0;
        long long controle = 0;
        long long diff = 0;
        std::string diff2Str;
        std::cin >> classe >> propriete >> lignes >> controle >> diff >> diff2Str;

        std::string verdict;
        if (classesVues.find(classe) != classesVues.end()) {
            verdict = "HORS_SERIE";
        } else {
            classesVues.insert(classe);
            serie++;
            if (lignes > 50) {
                verdict = "TROP_LONG";
                aReprendre++;
            } else if (controle == 0) {
                verdict = "TEMOIN_A_REVOIR";
                aReprendre++;
            } else if (diff > 0) {
                verdict = "AGIT";
                agit++;
            } else if (diff2Str == "-") {
                verdict = "A_CONFIRMER";
                aReprendre++;
            } else {
                long long diff2 = std::stoll(diff2Str);
                if (diff2 > 0) {
                    verdict = "SELON_LE_CAS";
                    selonLeCas++;
                } else {
                    verdict = "NEGATIF_CONFIRME";
                    negatifsConfirmes++;
                }
            }
        }

        std::cout << classe << '.' << propriete << ' ' << verdict << '\n';
    }

    std::cout << "SERIE " << serie << '\n';
    std::cout << "AGIT " << agit << '\n';
    std::cout << "NEGATIFS_CONFIRMES " << negatifsConfirmes << '\n';
    std::cout << "SELON_LE_CAS " << selonLeCas << '\n';
    std::cout << "A_REPRENDRE " << aReprendre << '\n';
    if (serie >= 5 && aReprendre == 0) {
        std::cout << "BILAN COMPLET\n";
    } else {
        std::cout << "BILAN INCOMPLET\n";
    }

    return 0;
}

#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long c_format = 0;
    long long c_exportateur = 0;
    long long c_chargeur = 0;
    long long c_inexplique = 0;
    long long c_a_verifier = 0;
    long long total_questions = 0;
    long long chargeur_hors_de_cause = 0;

    for (int i = 0; i < n; ++i) {
        std::string propriete;
        std::string r1;
        std::string r2;
        std::string r3;
        if (!(std::cin >> propriete >> r1 >> r2 >> r3)) {
            break;
        }

        std::string cause;
        std::string action;
        int q = 0;

        if (r1 == "NON") {
            cause = "FORMAT";
            action = "CHANGER_DE_FORMAT";
            q = 1;
            ++c_format;
            ++chargeur_hors_de_cause;
        } else if (r1 == "?") {
            cause = "A_VERIFIER";
            action = "LIRE_LA_NORME";
            q = 1;
            ++c_a_verifier;
        } else if (r2 == "NON") {
            cause = "EXPORTATEUR";
            action = "PARLER_A_L_ARTISTE";
            q = 2;
            ++c_exportateur;
            ++chargeur_hors_de_cause;
        } else if (r2 == "?") {
            cause = "A_VERIFIER";
            action = "OUVRIR_LES_OCTETS";
            q = 2;
            ++c_a_verifier;
        } else if (r3 == "NON") {
            cause = "CHARGEUR";
            action = "CORRIGER_LE_CHARGEUR";
            q = 3;
            ++c_chargeur;
        } else if (r3 == "?") {
            cause = "A_VERIFIER";
            action = "LIRE_LE_CHARGEUR";
            q = 3;
            ++c_a_verifier;
        } else {
            cause = "INEXPLIQUE";
            action = "CHERCHER_AILLEURS";
            q = 3;
            ++c_inexplique;
        }

        total_questions += q;
        std::cout << propriete << ' ' << cause << ' ' << action << ' ' << q << '\n';
    }

    std::cout << "FORMAT " << c_format << '\n';
    std::cout << "EXPORTATEUR " << c_exportateur << '\n';
    std::cout << "CHARGEUR " << c_chargeur << '\n';
    std::cout << "INEXPLIQUE " << c_inexplique << '\n';
    std::cout << "A_VERIFIER " << c_a_verifier << '\n';
    std::cout << "QUESTIONS " << total_questions << '\n';
    std::cout << "CHARGEUR_HORS_DE_CAUSE " << chargeur_hors_de_cause << '\n';

    return 0;
}

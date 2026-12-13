#include <iostream>
#include <set>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int fichiers = 0;
    long long regles = 0;
    long long glue = 0;
    std::set<std::string> dossiers;

    for (int i = 0; i < n; ++i) {
        std::string chemin;
        long long lignes = 0;
        std::string genre;
        if (!(std::cin >> chemin >> lignes >> genre)) {
            break;
        }
        if (genre == "PROJET") {
            continue;
        }

        ++fichiers;
        if (genre == "REGLES") {
            regles += lignes;
        } else if (genre == "GLUE") {
            glue += lignes;
        }

        const std::size_t pos = chemin.rfind('/');
        if (pos == std::string::npos) {
            dossiers.insert(".");
        } else {
            dossiers.insert(chemin.substr(0, pos));
        }
    }

    const long long total_lignes = regles + glue;
    std::string rapport;
    if (regles == 0 && glue == 0) {
        rapport = "AUCUN";
    } else if (regles == 0) {
        rapport = "SANS_REGLES";
    } else if (glue == 0) {
        rapport = "SANS_GLUE";
    } else if (glue >= regles) {
        const long long k = (2 * glue + regles) / (2 * regles);
        rapport = "1:" + std::to_string(k);
    } else {
        const long long k = (2 * regles + glue) / (2 * glue);
        rapport = std::to_string(k) + ":1";
    }

    const int nb_dossiers = static_cast<int>(dossiers.size());
    std::string lecture;
    if (fichiers == 0) {
        lecture = "AUCUNE";
    } else if (nb_dossiers >= 2) {
        lecture = "PAR_DOSSIERS";
    } else {
        lecture = "BOUT_EN_BOUT";
    }

    std::cout << "FICHIERS " << fichiers << "\n"
              << "LIGNES " << total_lignes << "\n"
              << "REGLES " << regles << "\n"
              << "GLUE " << glue << "\n"
              << "RAPPORT " << rapport << "\n"
              << "DOSSIERS " << nb_dossiers << "\n"
              << "LECTURE " << lecture << "\n";
    return 0;
}

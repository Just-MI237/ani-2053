#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::map<std::pair<std::string, std::string>, std::string> contrat;
    for (int i = 0; i < n; ++i) {
        std::string format;
        std::string propriete;
        std::string etat;
        if (!(std::cin >> format >> propriete >> etat)) {
            break;
        }
        contrat[{format, propriete}] = etat;
    }

    int m = 0;
    std::cin >> m;

    long long portees = 0;
    long long definitives = 0;
    long long revisables = 0;
    long long muettes = 0;
    std::set<std::string> vus_muets;
    std::vector<std::string> a_documenter;

    for (int i = 0; i < m; ++i) {
        std::string format;
        std::string propriete;
        if (!(std::cin >> format >> propriete)) {
            break;
        }

        const auto it = contrat.find({format, propriete});
        std::string verdict;
        if (it == contrat.end()) {
            verdict = "MUET";
            ++muettes;
            if (vus_muets.insert(format).second) {
                a_documenter.push_back(format);
            }
        } else if (it->second == "LU") {
            verdict = "PORTE";
            ++portees;
        } else if (it->second == "FORMAT_NON") {
            verdict = "PERDU_DEFINITIF";
            ++definitives;
        } else {
            verdict = "PERDU_REVISABLE";
            ++revisables;
        }

        std::cout << format << ' ' << propriete << ' ' << verdict << '\n';
    }

    std::cout << "PORTEES " << portees << '\n';
    std::cout << "DEFINITIVES " << definitives << '\n';
    std::cout << "REVISABLES " << revisables << '\n';
    std::cout << "MUETTES " << muettes << '\n';
    std::cout << "A_DOCUMENTER";
    if (a_documenter.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &f : a_documenter) {
            std::cout << ' ' << f;
        }
    }
    std::cout << '\n';

    return 0;
}

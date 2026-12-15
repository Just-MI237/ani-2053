#include <iostream>
#include <set>
#include <string>

int main() {
    long long n = 0;
    long long taille = 0;
    if (!(std::cin >> n >> taille)) {
        return 0;
    }

    int m = 0;
    std::cin >> m;

    long long total_inverse = 0;
    long long total_instantane = 0;
    long long plus_cheres = 0;
    std::set<std::string> genres;

    for (int i = 0; i < m; ++i) {
        std::string op;
        if (!(std::cin >> op)) {
            break;
        }
        genres.insert(op);

        const long long instantane = n * taille;
        long long inverse = 0;

        if (op == "REORDONNER") {
            inverse = 8;
        } else {
            long long k = 0;
            std::cin >> k;
            if (op == "DEPLACER") {
                inverse = 8 + 4 * k;
            } else if (op == "TOURNER") {
                inverse = 4 + 4 * k;
            } else if (op == "SUPPRIMER") {
                inverse = k * (taille + 4);
                n -= k;
            } else if (op == "RANGER") {
                inverse = 12 * k;
            } else if (op == "AJOUTER") {
                inverse = 4 * k;
                n += k;
            }
        }

        const bool retient_inverse = (inverse < instantane);
        if (!retient_inverse) {
            ++plus_cheres;
        }

        total_inverse += inverse;
        total_instantane += instantane;

        std::cout << op << " INVERSE " << inverse << " INSTANTANE " << instantane
                  << " RETENU " << (retient_inverse ? "INVERSE" : "INSTANTANE") << '\n';
    }

    std::cout << "TOTAL_INVERSE " << total_inverse << '\n';
    std::cout << "TOTAL_INSTANTANE " << total_instantane << '\n';
    std::cout << "INVERSES_A_ECRIRE " << genres.size() << '\n';
    std::cout << "PLUS_CHERES " << plus_cheres << '\n';
    std::cout << "ELEMENTS " << n << '\n';

    return 0;
}

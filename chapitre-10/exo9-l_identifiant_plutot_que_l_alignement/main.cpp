#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<int> planche;
    int prochain_id = 1;
    long long occasions = 0;
    long long repercutes = 0;
    long long recherches = 0;

    for (int op_idx = 0; op_idx < n; ++op_idx) {
        std::string op;
        if (!(std::cin >> op)) {
            break;
        }
        if (op == "AJOUTE") {
            planche.push_back(prochain_id++);
        } else if (op == "SUPPRIME") {
            int c = 0;
            std::cin >> c;
            std::vector<int> indices(static_cast<std::size_t>(c));
            for (int k = 0; k < c; ++k) {
                std::cin >> indices[static_cast<std::size_t>(k)];
            }
            for (int k = c - 1; k >= 0; --k) {
                const int idx = indices[static_cast<std::size_t>(k)];
                if (idx >= 0 && static_cast<std::size_t>(idx) < planche.size()) {
                    planche.erase(planche.begin() + idx);
                }
            }
            ++occasions;
            repercutes += 2LL * c;
        } else if (op == "MONTE") {
            int idx = 0;
            std::cin >> idx;
            if (idx >= 0 && static_cast<std::size_t>(idx + 1) < planche.size()) {
                std::swap(planche[static_cast<std::size_t>(idx)],
                          planche[static_cast<std::size_t>(idx + 1)]);
                ++occasions;
                repercutes += 2;
            }
        } else if (op == "DESCEND") {
            int idx = 0;
            std::cin >> idx;
            if (idx > 0 && static_cast<std::size_t>(idx) < planche.size()) {
                std::swap(planche[static_cast<std::size_t>(idx)],
                          planche[static_cast<std::size_t>(idx - 1)]);
                ++occasions;
                repercutes += 2;
            }
        } else if (op == "DESSINE") {
            recherches += static_cast<long long>(planche.size());
        }
    }

    std::cout << "ORDRE ";
    if (planche.empty()) {
        std::cout << "AUCUN";
    } else {
        for (std::size_t i = 0; i < planche.size(); ++i) {
            if (i > 0) {
                std::cout << " ";
            }
            std::cout << planche[i];
        }
    }
    std::cout << "\n"
              << "OCCASIONS " << occasions << "\n"
              << "REPERCUTES " << repercutes << "\n"
              << "RECHERCHES " << recherches << "\n";
    return 0;
}

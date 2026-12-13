#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
    int h = 0;
    if (!(std::cin >> h)) {
        return 0;
    }

    std::vector<std::string> hashes(static_cast<std::size_t>(h));
    std::unordered_map<std::string, int> hash_to_idx;
    hash_to_idx.reserve(static_cast<std::size_t>(h) * 2 + 1);

    // For each function: (last commit index where its presence changed, current presence)
    std::unordered_map<std::string, std::pair<int, bool>> state;

    for (int i = 0; i < h; ++i) {
        std::string hash;
        std::string action;
        int k = 0;
        std::cin >> hash >> action >> k;
        hashes[static_cast<std::size_t>(i)] = hash;
        hash_to_idx[hash] = i;

        const bool target_present = (action == "AJOUTE");
        for (int j = 0; j < k; ++j) {
            std::string fn;
            std::cin >> fn;
            auto it = state.find(fn);
            if (it == state.end()) {
                if (target_present) {
                    state.emplace(fn, std::make_pair(i, true));
                }
            } else if (it->second.second != target_present) {
                it->second = std::make_pair(i, target_present);
            }
        }
    }

    int a = 0;
    std::cin >> a;
    int mensonges = 0;

    for (int i = 1; i <= a; ++i) {
        std::string hash;
        std::string etat;
        std::string fn;
        std::cin >> hash >> etat >> fn;

        const int write_idx = hash_to_idx[hash];
        auto it = state.find(fn);
        const bool present_now = (it != state.end()) ? it->second.second : false;
        const bool is_true_now = (etat == "A_VENIR") ? !present_now : present_now;

        if (is_true_now) {
            std::cout << "ANNONCE " << i << " VRAI\n";
        } else {
            const int last_change_idx = (it != state.end()) ? it->second.first : 0;
            const int since_idx = std::max(write_idx, last_change_idx);
            std::cout << "ANNONCE " << i << " MENT "
                      << hashes[static_cast<std::size_t>(since_idx)] << '\n';
            ++mensonges;
        }
    }

    std::cout << "MENSONGES " << mensonges << '\n';

    return 0;
}

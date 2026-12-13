#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

long long parse_mmss(const std::string& token) {
    std::size_t colon = token.find(':');
    long long minutes = std::stoll(token.substr(0, colon));
    long long seconds = std::stoll(token.substr(colon + 1));
    return minutes * 60 + seconds;
}

struct ObsEntry {
    std::string name;
    long long count = 0;
    long long first_time = 0;
    int first_order = 0;
    bool said = false;
};

} // namespace

int main() {
    std::string tag;
    int n_obs = 0;
    if (!(std::cin >> tag >> n_obs)) {
        return 0;
    }

    constexpr long long kSessionLimitSec = 20 * 60;
    long long hors_seance = 0;

    std::vector<ObsEntry> entries;
    std::unordered_map<std::string, std::size_t> name_to_idx;

    for (int i = 0; i < n_obs; ++i) {
        std::string time_str;
        std::string name;
        std::cin >> time_str >> name;
        long long sec = parse_mmss(time_str);
        if (sec > kSessionLimitSec) {
            ++hors_seance;
            continue;
        }
        auto it = name_to_idx.find(name);
        if (it == name_to_idx.end()) {
            std::size_t idx = entries.size();
            name_to_idx.emplace(name, idx);
            entries.push_back(ObsEntry{name, 1, sec, i, false});
        } else {
            ObsEntry& e = entries[it->second];
            ++e.count;
            if (sec < e.first_time) {
                e.first_time = sec;
            }
        }
    }

    int m_dit = 0;
    std::cin >> tag >> m_dit;
    std::vector<std::string> dit_list;
    dit_list.reserve(static_cast<std::size_t>(m_dit));
    std::unordered_set<std::string> dit_set;
    for (int i = 0; i < m_dit; ++i) {
        std::string name;
        std::cin >> name;
        dit_list.push_back(name);
        dit_set.insert(name);
    }

    for (ObsEntry& e : entries) {
        e.said = (dit_set.find(e.name) != dit_set.end());
    }

    std::sort(entries.begin(), entries.end(), [](const ObsEntry& a, const ObsEntry& b) {
        if (a.count != b.count) {
            return a.count > b.count;
        }
        if (a.first_time != b.first_time) {
            return a.first_time < b.first_time;
        }
        return a.first_order < b.first_order;
    });

    long long non_dits = 0;
    long long total_fois = 0;
    long long non_dit_fois = 0;

    for (const ObsEntry& e : entries) {
        std::cout << e.name << ' ' << e.count << ' ' << (e.said ? "DIT" : "NON_DIT") << '\n';
        total_fois += e.count;
        if (!e.said) {
            ++non_dits;
            non_dit_fois += e.count;
        }
    }

    long long part_non_dite = 0;
    if (total_fois > 0) {
        part_non_dite = (100LL * non_dit_fois) / total_fois;
    }

    std::cout << "NON_DITS " << non_dits << '\n';
    std::cout << "PART_NON_DITE " << part_non_dite << '\n';

    std::vector<std::string> dit_sans_vu;
    for (const std::string& name : dit_list) {
        if (name_to_idx.find(name) == name_to_idx.end()) {
            dit_sans_vu.push_back(name);
        }
    }

    std::cout << "DIT_SANS_VU";
    if (dit_sans_vu.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string& name : dit_sans_vu) {
            std::cout << ' ' << name;
        }
        std::cout << '\n';
    }

    std::cout << "HORS_SEANCE " << hors_seance << '\n';

    return 0;
}

#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

int main() {
    std::string tag;
    int n_avant = 0;
    if (!(std::cin >> tag >> n_avant)) {
        return 0;
    }

    std::vector<std::string> avant;
    avant.reserve(static_cast<std::size_t>(n_avant));
    std::unordered_set<std::string> avant_set;
    for (int i = 0; i < n_avant; ++i) {
        std::string key;
        std::cin >> key;
        avant.push_back(key);
        avant_set.insert(key);
    }

    int n_corrige = 0;
    std::cin >> tag >> n_corrige;
    std::unordered_set<std::string> corrige;
    for (int i = 0; i < n_corrige; ++i) {
        std::string key;
        std::cin >> key;
        corrige.insert(key);
    }

    int n_apres = 0;
    std::cin >> tag >> n_apres;
    std::unordered_set<std::string> apres;
    long long nouvelles = 0;
    for (int i = 0; i < n_apres; ++i) {
        std::string key;
        std::cin >> key;
        apres.insert(key);
        if (avant_set.find(key) == avant_set.end()) {
            ++nouvelles;
        }
    }

    long long vraies = 0;
    long long fausses = 0;
    long long oubliees = 0;

    for (int i = 0; i < n_avant; ++i) {
        const std::string& key = avant[static_cast<std::size_t>(i)];
        std::string cat;
        if (corrige.find(key) != corrige.end()) {
            cat = "DEVENUE_FAUSSE";
            ++fausses;
        } else if (apres.find(key) != apres.end()) {
            cat = "ENCORE_VRAIE";
            ++vraies;
        } else {
            cat = "OUBLIEE";
            ++oubliees;
        }
        std::cout << (i + 1) << ' ' << key << ' ' << cat << '\n';
    }

    long long part_oubliee = 0;
    if (vraies + oubliees > 0) {
        part_oubliee = (100LL * oubliees) / (vraies + oubliees);
    }

    std::cout << "VRAIES " << vraies << '\n';
    std::cout << "FAUSSES " << fausses << '\n';
    std::cout << "OUBLIEES " << oubliees << '\n';
    std::cout << "NOUVELLES " << nouvelles << '\n';
    std::cout << "PART_OUBLIEE " << part_oubliee << '\n';

    return 0;
}

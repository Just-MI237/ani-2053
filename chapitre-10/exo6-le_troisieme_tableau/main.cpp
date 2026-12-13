#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

void lire_regle(const std::string &ligne, bool &tex, bool &src) {
    std::istringstream iss(ligne);
    std::string mot;
    iss >> mot;
    while (iss >> mot) {
        if (mot == "textures") {
            tex = true;
        } else if (mot == "sources") {
            src = true;
        }
    }
}

void supprimer_indices(std::vector<std::string> &tab, const std::vector<int> &indices_desc) {
    for (int idx : indices_desc) {
        if (idx >= 0 && static_cast<std::size_t>(idx) < tab.size()) {
            tab.erase(tab.begin() + idx);
        }
    }
}

void echanger_si_valide(std::vector<std::string> &tab, int a, int b) {
    if (a >= 0 && b >= 0 &&
        static_cast<std::size_t>(a) < tab.size() &&
        static_cast<std::size_t>(b) < tab.size()) {
        std::swap(tab[static_cast<std::size_t>(a)], tab[static_cast<std::size_t>(b)]);
    }
}

} // namespace

int main() {
    bool ajoute_tex = false;
    bool ajoute_src = false;
    bool supprime_tex = false;
    bool supprime_src = false;
    bool echange_tex = false;
    bool echange_src = false;

    for (int r = 0; r < 3; ++r) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            return 0;
        }
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        std::istringstream iss(ligne);
        std::string op;
        iss >> op;
        if (op == "AJOUTE") {
            lire_regle(ligne, ajoute_tex, ajoute_src);
        } else if (op == "SUPPRIME") {
            lire_regle(ligne, supprime_tex, supprime_src);
        } else if (op == "ECHANGE") {
            lire_regle(ligne, echange_tex, echange_src);
        }
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<std::string> modele;
    std::vector<std::string> textures;
    std::vector<std::string> sources;

    for (int op_idx = 0; op_idx < n; ++op_idx) {
        std::string cmd;
        if (!(std::cin >> cmd)) {
            break;
        }

        if (cmd == "AJOUTE") {
            std::string nom;
            std::cin >> nom;
            modele.push_back(nom);
            if (ajoute_tex) {
                textures.push_back(nom);
            }
            if (ajoute_src) {
                sources.push_back(nom);
            }
        } else if (cmd == "SUPPRIME") {
            int c = 0;
            std::cin >> c;
            std::vector<int> indices;
            indices.reserve(static_cast<std::size_t>(c));
            for (int j = 0; j < c; ++j) {
                int idx = 0;
                std::cin >> idx;
                indices.push_back(idx);
            }
            std::sort(indices.begin(), indices.end(), std::greater<int>());
            supprimer_indices(modele, indices);
            if (supprime_tex) {
                supprimer_indices(textures, indices);
            }
            if (supprime_src) {
                supprimer_indices(sources, indices);
            }
        } else if (cmd == "MONTE") {
            int i = 0;
            std::cin >> i;
            const int j = i + 1;
            if (i >= 0 && static_cast<std::size_t>(j) < modele.size()) {
                std::swap(modele[static_cast<std::size_t>(i)], modele[static_cast<std::size_t>(j)]);
                if (echange_tex) {
                    echanger_si_valide(textures, i, j);
                }
                if (echange_src) {
                    echanger_si_valide(sources, i, j);
                }
            }
        } else if (cmd == "DESCEND") {
            int i = 0;
            std::cin >> i;
            const int j = i - 1;
            if (j >= 0 && static_cast<std::size_t>(i) < modele.size()) {
                std::swap(modele[static_cast<std::size_t>(i)], modele[static_cast<std::size_t>(j)]);
                if (echange_tex) {
                    echanger_si_valide(textures, i, j);
                }
                if (echange_src) {
                    echanger_si_valide(sources, i, j);
                }
            }
        }
    }

    const std::size_t len = std::max(modele.size(), std::max(textures.size(), sources.size()));
    std::size_t decales = 0;

    static const std::string kVide = "-";
    for (std::size_t i = 0; i < len; ++i) {
        const std::string &m = (i < modele.size()) ? modele[i] : kVide;
        const std::string &t = (i < textures.size()) ? textures[i] : kVide;
        const std::string &s = (i < sources.size()) ? sources[i] : kVide;

        std::cout << i << ' ' << m << ' ' << t << ' ' << s << '\n';
        if (i >= modele.size() || i >= textures.size() || i >= sources.size() || m != t || m != s) {
            ++decales;
        }
    }

    std::cout << "DECALES " << decales << '\n';
    return 0;
}

#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct RawEntry {
    std::string nom;
    int valeur = 0;
    int cout = 0;
    std::string etiquette;
    std::string genre;
    std::string cible;
    int input_idx = 0;
};

struct KeptEntry {
    std::string nom;
    int eff_valeur = 0;
    int cout = 0;
    std::string etiquette;
    int quad_rank = 0;
    int etiq_rank = 0;
    int input_idx = 0;
};

struct ExcludedEntry {
    std::string nom;
    std::string raison;
};

int etiquette_rank(const std::string& e) {
    if (e == "MESUREE") {
        return 0;
    }
    if (e == "OBSERVEE") {
        return 1;
    }
    return 2;
}

int quadrant_rank(int val, int cout) {
    const bool strong_val = (val >= 3);
    const bool high_cost = (cout >= 3);
    if (strong_val && !high_cost) {
        return 0; // MAINTENANT
    }
    if (strong_val && high_cost) {
        return 1; // DECOUPER
    }
    if (!strong_val && !high_cost) {
        return 2; // EN_PASSANT
    }
    return 3; // ON_NE_LE_FAIT_PAS
}

const char* quadrant_name(int rank) {
    switch (rank) {
        case 0: return "MAINTENANT";
        case 1: return "DECOUPER";
        case 2: return "EN_PASSANT";
        default: return "ON_NE_LE_FAIT_PAS";
    }
}

} // namespace

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<RawEntry> raw;
    raw.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        RawEntry e;
        e.input_idx = i;
        std::cin >> e.nom >> e.valeur >> e.cout >> e.etiquette >> e.genre;
        if (e.genre == "SOCLE") {
            std::cin >> e.cible;
        }
        raw.push_back(e);
    }

    std::vector<RawEntry> kept_raw;
    std::vector<ExcludedEntry> excluded;
    std::unordered_map<std::string, int> kept_manque_val;

    for (const RawEntry& e : raw) {
        if (e.genre == "REECRITURE") {
            excluded.push_back(ExcludedEntry{e.nom, "reecriture"});
        } else if (e.genre == "CHOIX") {
            excluded.push_back(ExcludedEntry{e.nom, "choix"});
        } else if (e.etiquette == "-") {
            excluded.push_back(ExcludedEntry{e.nom, "sans_etiquette"});
        } else {
            kept_raw.push_back(e);
            if (e.genre == "MANQUE") {
                kept_manque_val[e.nom] = e.valeur;
            }
        }
    }

    std::vector<KeptEntry> kept;
    kept.reserve(kept_raw.size());
    bool has_refused = false;

    for (const RawEntry& e : kept_raw) {
        int eff_val = e.valeur;
        if (e.genre == "SOCLE") {
            auto it = kept_manque_val.find(e.cible);
            if (it != kept_manque_val.end()) {
                eff_val = std::max(eff_val, it->second);
            }
        }
        int q = quadrant_rank(eff_val, e.cout);
        if (q == 3) {
            has_refused = true;
        }
        kept.push_back(KeptEntry{
            e.nom,
            eff_val,
            e.cout,
            e.etiquette,
            q,
            etiquette_rank(e.etiquette),
            e.input_idx
        });
    }

    std::sort(kept.begin(), kept.end(), [](const KeptEntry& a, const KeptEntry& b) {
        if (a.quad_rank != b.quad_rank) {
            return a.quad_rank < b.quad_rank;
        }
        if (a.etiq_rank != b.etiq_rank) {
            return a.etiq_rank < b.etiq_rank;
        }
        if (a.eff_valeur != b.eff_valeur) {
            return a.eff_valeur > b.eff_valeur;
        }
        if (a.cout != b.cout) {
            return a.cout < b.cout;
        }
        return a.input_idx < b.input_idx;
    });

    for (const KeptEntry& e : kept) {
        std::cout << quadrant_name(e.quad_rank) << ' ' << e.nom << ' ' << e.etiquette << '\n';
    }
    for (const ExcludedEntry& e : excluded) {
        std::cout << "HORS_LISTE " << e.nom << ' ' << e.raison << '\n';
    }
    std::cout << "VERDICT " << (has_refused ? "HONNETE" : "COMPLAISANT") << '\n';

    return 0;
}

#include <iostream>
#include <string>
#include <vector>

struct Evenement {
    long long s;
    std::string quoi;
};

int main() {
    std::string mot;
    std::string mode;
    long long intervalle = 1;
    std::string doc_depart;

    if (!(std::cin >> mot >> mode)) {
        return 0;
    }
    std::cin >> mot >> intervalle;
    std::cin >> mot >> doc_depart;

    std::vector<Evenement> events;
    long long s = 0;
    std::string quoi;
    while (std::cin >> s >> quoi) {
        events.push_back({s, quoi});
        if (quoi == "FIN") {
            break;
        }
    }

    std::string chemin_courant = doc_depart;
    long long doc_changes = 0;
    long long total_changes = 0;
    bool etoile = false;
    bool change = false;
    long long e = 0;
    long long fin_s = 0;

    auto declencher_secours = [&](long long sec) {
        const std::string secours = chemin_courant + ".auto";
        std::cout << sec << " AUTO " << secours << " " << total_changes << "\n";
        change = false;
        e = 0;
        if (mode == "NAIF") {
            chemin_courant = secours;
            etoile = false;
        }
    };

    auto avancer_ticks_entre = [&](long long s_prev, long long s_next) {
        const long long dt = (s_next - 1) - s_prev;
        if (dt <= 0) {
            return;
        }
        if (change) {
            const long long besoin = (e >= intervalle) ? 1 : (intervalle - e);
            if (besoin <= dt) {
                declencher_secours(s_prev + besoin);
                e += (dt - besoin);
            } else {
                e += dt;
            }
        } else {
            e += dt;
        }
    };

    long long s_prev = 0;
    std::size_t idx = 0;
    bool termine = false;

    while (idx < events.size() && !termine) {
        const long long s_cur = events[idx].s;
        if (s_cur > s_prev) {
            avancer_ticks_entre(s_prev, s_cur);
        }

        while (idx < events.size() && events[idx].s == s_cur) {
            const std::string &q = events[idx].quoi;
            ++idx;
            if (q == "FIN") {
                fin_s = s_cur;
                termine = true;
                break;
            } else if (q == "CHANGE") {
                ++total_changes;
                change = true;
                etoile = true;
            } else if (q == "CTRL_S") {
                std::cout << s_cur << " MANUEL " << chemin_courant << " " << total_changes << "\n";
                if (chemin_courant == doc_depart) {
                    doc_changes = total_changes;
                }
                etoile = false;
                change = false;
                e = 0;
            }
        }

        if (termine) {
            break;
        }

        if (s_cur >= 1) {
            ++e;
            if (change && e >= intervalle) {
                declencher_secours(s_cur);
            }
        }
        s_prev = s_cur;
    }

    std::cout << "FIN " << fin_s << "\n"
              << "CHEMIN_COURANT " << chemin_courant << "\n"
              << "ETOILE " << (etoile ? "OUI" : "NON") << "\n"
              << "DOCUMENT " << doc_changes << " SUR " << total_changes << "\n"
              << "HORS_DOCUMENT " << (total_changes - doc_changes) << "\n";
    return 0;
}

#include <iostream>
#include <string>
#include <vector>

struct Evenement {
    long long minute;
    std::string action;
};

int main() {
    std::vector<Evenement> events;
    long long minute = 0;
    std::string action;

    while (std::cin >> minute >> action) {
        events.push_back({minute, action});
        if (action == "FIN") {
            break;
        }
    }

    long long t_mesure = 0;
    long long t_carte = 0;
    long long t_liste = 0;
    long long t_proposition = 0;
    long long t_source = 0;
    long long source_avant_carte = 0;

    int first_mesure = -1;
    int first_carte = -1;
    int first_liste = -1;
    int first_proposition = -1;

    for (std::size_t i = 0; i + 1 < events.size(); ++i) {
        const long long duree = events[i + 1].minute - events[i].minute;
        const std::string &act = events[i].action;
        const int idx = static_cast<int>(i);

        if (act == "MESURE") {
            t_mesure += duree;
            if (first_mesure == -1) {
                first_mesure = idx;
            }
        } else if (act == "CARTE") {
            t_carte += duree;
            if (first_carte == -1) {
                first_carte = idx;
            }
        } else if (act == "LISTE") {
            t_liste += duree;
            if (first_liste == -1) {
                first_liste = idx;
            }
        } else if (act == "PROPOSITION") {
            t_proposition += duree;
            if (first_proposition == -1) {
                first_proposition = idx;
            }
        } else if (act == "SOURCE") {
            t_source += duree;
            if (first_carte == -1) {
                source_avant_carte += duree;
            }
        }
    }

    const int livrables = (first_mesure != -1 ? 1 : 0) +
                          (first_carte != -1 ? 1 : 0) +
                          (first_liste != -1 ? 1 : 0) +
                          (first_proposition != -1 ? 1 : 0);

    const long long temps = events.empty() ? 0 : (events.back().minute - events.front().minute);

    std::string verdict;
    if (livrables < 4) {
        verdict = "INCOMPLET";
    } else if (!(first_mesure < first_carte && first_carte < first_liste && first_liste < first_proposition)) {
        verdict = "DESORDRE";
    } else if (source_avant_carte > 0) {
        verdict = "SOURCE_TROP_TOT";
    } else if (temps > 120) {
        verdict = "HORS_TEMPS";
    } else {
        verdict = "METHODE_TENUE";
    }

    std::cout << "MESURE " << t_mesure << "\n"
              << "CARTE " << t_carte << "\n"
              << "LISTE " << t_liste << "\n"
              << "PROPOSITION " << t_proposition << "\n"
              << "SOURCE " << t_source << "\n"
              << "SOURCE_AVANT_CARTE " << source_avant_carte << "\n"
              << "LIVRABLES " << livrables << "\n"
              << "TEMPS " << temps << "\n"
              << "VERDICT " << verdict << "\n";
    return 0;
}

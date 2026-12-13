#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string mot;
    long long warn_avant = 0;
    long long warn_apres = 0;
    if (!(std::cin >> mot >> warn_avant >> warn_apres)) {
        return 0;
    }

    long long tests_total = 0;
    long long tests_echecs = 0;
    std::cin >> mot >> tests_total >> tests_echecs;

    int h = 0;
    int w = 0;
    std::cin >> mot >> h >> w;

    std::vector<std::string> cap_avant(static_cast<std::size_t>(h));
    std::vector<std::string> cap_apres(static_cast<std::size_t>(h));
    for (int r = 0; r < h; ++r) {
        std::cin >> cap_avant[static_cast<std::size_t>(r)];
    }
    for (int r = 0; r < h; ++r) {
        std::cin >> cap_apres[static_cast<std::size_t>(r)];
    }

    std::string usage_etat;
    std::cin >> mot >> usage_etat;

    long long cout_total = 0;
    int casse = 0;

    // Preuve 1 : COMPILATION (30 s)
    cout_total += 30;
    if (warn_apres <= warn_avant) {
        std::cout << "1 COMPILATION OK\n";
    } else {
        std::cout << "1 COMPILATION ECHEC +" << (warn_apres - warn_avant) << "\n";
        casse = 1;
    }

    // Preuve 2 : TESTS (60 s)
    if (casse != 0) {
        std::cout << "2 TESTS NON_JOUEE\n";
    } else {
        cout_total += 60;
        if (tests_total == 0) {
            std::cout << "2 TESTS ECHEC AUCUN_TEST\n";
            casse = 2;
        } else if (tests_echecs > 0) {
            std::cout << "2 TESTS ECHEC " << tests_echecs << "\n";
            casse = 2;
        } else {
            std::cout << "2 TESTS OK " << tests_total << "\n";
        }
    }

    // Preuve 3 : CAPTURES (180 s)
    if (casse != 0) {
        std::cout << "3 CAPTURES NON_JOUEE\n";
    } else {
        cout_total += 180;
        long long diffs = 0;
        int first_l = 0;
        int first_c = 0;
        for (int r = 0; r < h; ++r) {
            for (int c = 0; c < w; ++c) {
                if (cap_avant[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] !=
                    cap_apres[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]) {
                    if (diffs == 0) {
                        first_l = r + 1;
                        first_c = c + 1;
                    }
                    ++diffs;
                }
            }
        }
        if (diffs == 0) {
            std::cout << "3 CAPTURES OK\n";
        } else {
            std::cout << "3 CAPTURES ECHEC " << diffs << " " << first_l << " " << first_c << "\n";
            casse = 3;
        }
    }

    // Preuve 4 : USAGE (600 s)
    if (casse != 0) {
        std::cout << "4 USAGE NON_JOUEE\n";
    } else {
        cout_total += 600;
        if (usage_etat == "RAS") {
            std::cout << "4 USAGE OK\n";
        } else {
            std::cout << "4 USAGE ECHEC\n";
            casse = 4;
        }
    }

    std::cout << "COUT " << cout_total << "\n";
    if (casse == 0) {
        std::cout << "VERDICT RIEN_CASSE\n";
    } else {
        std::cout << "VERDICT CASSE " << casse << "\n";
    }
    return 0;
}

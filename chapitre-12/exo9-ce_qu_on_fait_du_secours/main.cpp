#include <iostream>
#include <string>

int main() {
    std::string nom;
    std::string mot_doc;
    std::string d_str;
    std::string mot_sec;
    std::string b_str;
    std::string mot_ver;
    std::string v;

    long long proposes = 0;
    long long effaces = 0;
    long long lecture_seule = 0;

    while (std::cin >> nom >> mot_doc >> d_str >> mot_sec >> b_str >> mot_ver >> v) {
        if (v == "PRIS") {
            std::cout << nom << " LECTURE_SEULE\n";
            ++lecture_seule;
        } else if (b_str == "-") {
            if (d_str != "-") {
                std::cout << nom << " OUVRIR_DOCUMENT\n";
            } else {
                std::cout << nom << " PLANCHE_VIDE\n";
            }
        } else if (d_str == "-") {
            std::cout << nom << " PROPOSER SANS_NOM\n";
            ++proposes;
        } else {
            const long long d = std::stoll(d_str);
            const long long b = std::stoll(b_str);
            if (b <= d) {
                std::cout << nom << " EFFACER_SECOURS\n";
                ++effaces;
            } else {
                const long long diff = b - d;
                const long long mins = diff / 60;
                const long long secs = diff % 60;
                std::cout << nom << " PROPOSER " << mins << ":"
                          << (secs < 10 ? "0" : "") << secs << "\n";
                ++proposes;
            }
        }
    }

    std::cout << "PROPOSES " << proposes << "\n"
              << "EFFACES " << effaces << "\n"
              << "LECTURE_SEULE " << lecture_seule << "\n";
    return 0;
}

#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

static bool seTerminePar(const std::string &s, const std::string &suffixe) {
    if (s.size() < suffixe.size()) {
        return false;
    }
    return s.compare(s.size() - suffixe.size(), suffixe.size(), suffixe) == 0;
}

static std::string enMinusculesAscii(const std::string &s) {
    std::string out = s;
    for (char &c : out) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

static bool estDansDossierSrc(const std::string &chemin) {
    std::size_t debut = 0;
    while (true) {
        const std::size_t slash = chemin.find('/', debut);
        if (slash == std::string::npos) {
            break;
        }
        if (chemin.compare(debut, slash - debut, "src") == 0) {
            return true;
        }
        debut = slash + 1;
    }
    return false;
}

static bool estFichierSource(const std::string &chemin) {
    if (estDansDossierSrc(chemin)) {
        return true;
    }
    return seTerminePar(chemin, ".cpp") ||
           seTerminePar(chemin, ".h") ||
           seTerminePar(chemin, ".hpp") ||
           seTerminePar(chemin, ".inl");
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    std::vector<std::pair<std::string, long long>> fichiers;
    fichiers.reserve(static_cast<std::size_t>(n));
    std::unordered_map<std::string, long long> lignesParChemin;

    for (int i = 0; i < n; ++i) {
        std::string chemin;
        long long lignes = 0;
        std::cin >> chemin >> lignes;
        fichiers.push_back({chemin, lignes});
        lignesParChemin[chemin] = lignes;
    }

    int m = 0;
    if (!(std::cin >> m)) {
        m = 0;
    }

    std::vector<std::string> besoins(static_cast<std::size_t>(m));
    for (int i = 0; i < m; ++i) {
        std::cin >> besoins[static_cast<std::size_t>(i)];
    }

    std::string progEtat = "MANQUE";
    std::string progNom;
    for (const auto &f : fichiers) {
        const std::string &chemin = f.first;
        if (chemin.find('/') == std::string::npos && seTerminePar(chemin, ".exe")) {
            progNom = chemin;
            const std::string minNom = enMinusculesAscii(chemin);
            if (chemin == "a.exe" || minNom.find("debug") != std::string::npos) {
                progEtat = "DOUTEUX";
            } else {
                progEtat = "OK";
            }
            break;
        }
    }

    std::vector<std::string> besoinsManquants;
    for (const std::string &b : besoins) {
        if (lignesParChemin.find(b) == lignesParChemin.end()) {
            besoinsManquants.push_back(b);
        }
    }

    bool exempleOk = false;
    for (const auto &f : fichiers) {
        const std::string &chemin = f.first;
        const std::string prefixe = "exemples/";
        if (chemin.size() > prefixe.size() &&
            chemin.compare(0, prefixe.size(), prefixe) == 0 &&
            chemin.back() != '/') {
            exempleOk = true;
            break;
        }
    }

    std::string modeEtat = "MANQUE";
    auto itLisez = lignesParChemin.find("LISEZMOI.txt");
    if (itLisez != lignesParChemin.end() && itLisez->second > 0) {
        modeEtat = (itLisez->second > 11) ? "TROP_LONG" : "OK";
    }

    bool manquesOk = false;
    auto itManques = lignesParChemin.find("MANQUES.txt");
    if (itManques != lignesParChemin.end() && itManques->second >= 1) {
        manquesOk = true;
    }

    bool contactOk = false;
    auto itContact = lignesParChemin.find("CONTACT.txt");
    if (itContact != lignesParChemin.end() && itContact->second >= 1) {
        contactOk = true;
    }

    std::vector<std::string> sources;
    for (const auto &f : fichiers) {
        if (estFichierSource(f.first)) {
            sources.push_back(f.first);
        }
    }

    if (progEtat == "MANQUE") {
        std::cout << "PROGRAMME MANQUE\n";
    } else {
        std::cout << "PROGRAMME " << progEtat << ' ' << progNom << '\n';
    }

    if (besoinsManquants.empty()) {
        std::cout << "BESOINS OK\n";
    } else {
        std::cout << "BESOINS MANQUE";
        for (const std::string &b : besoinsManquants) {
            std::cout << ' ' << b;
        }
        std::cout << '\n';
    }

    std::cout << "EXEMPLE " << (exempleOk ? "OK" : "MANQUE") << '\n';
    std::cout << "MODE_D_EMPLOI " << modeEtat << '\n';
    std::cout << "MANQUES " << (manquesOk ? "OK" : "MANQUE") << '\n';
    std::cout << "CONTACT " << (contactOk ? "OK" : "MANQUE") << '\n';
    std::cout << "SOURCES " << sources.size() << '\n';
    std::cout << "A_RETIRER";
    if (sources.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string &s : sources) {
            std::cout << ' ' << s;
        }
        std::cout << '\n';
    }

    const bool livrable = (progEtat == "OK") &&
                          besoinsManquants.empty() &&
                          exempleOk &&
                          (modeEtat == "OK") &&
                          manquesOk &&
                          contactOk &&
                          sources.empty();
    std::cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << '\n';

    return 0;
}

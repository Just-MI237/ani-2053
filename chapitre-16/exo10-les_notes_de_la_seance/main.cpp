#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Correction {
    std::string nom;
    int valeur = 0;
    int cout = 0;
    int place = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int notes = 0;
    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int nonEssayes = 0;
    int abandons = 0;
    int annulations = 0;

    std::string premiereAnnulation = "AUCUNE";
    std::vector<std::string> lePlusGrave;

    std::vector<Correction> corrections;
    std::unordered_map<std::string, std::size_t> indexCorrection;

    std::string heure;
    std::string genre;
    int secondes = 0;
    int valeur = 0;
    int cout = 0;
    std::string nom;

    while (std::cin >> heure >> genre >> secondes >> valeur >> cout >> nom) {
        if (genre == "HESITATION" && secondes < 3) {
            continue;
        }

        const int place = notes;
        notes += 1;

        if (genre == "HESITATION") {
            hesitations += 1;
        } else if (genre == "QUESTION") {
            questions += 1;
        } else if (genre == "CONTOURNEMENT") {
            contournements += 1;
        } else if (genre == "NON_ESSAYE") {
            nonEssayes += 1;
        } else if (genre == "ABANDON") {
            abandons += 1;
            lePlusGrave.push_back(nom);
        } else if (genre == "ANNULATION") {
            if (annulations == 0) {
                premiereAnnulation = heure;
            }
            annulations += 1;
        }

        auto it = indexCorrection.find(nom);
        if (it == indexCorrection.end()) {
            indexCorrection[nom] = corrections.size();
            Correction c;
            c.nom = nom;
            c.valeur = valeur;
            c.cout = cout;
            c.place = place;
            corrections.push_back(c);
        } else {
            Correction &c = corrections[it->second];
            if (valeur > c.valeur) {
                c.valeur = valeur;
            }
        }
    }

    std::vector<Correction> jourMeme;
    std::vector<Correction> ensuite;
    for (const Correction &c : corrections) {
        if (c.cout <= 5) {
            jourMeme.push_back(c);
        } else {
            ensuite.push_back(c);
        }
    }

    std::sort(ensuite.begin(), ensuite.end(), [](const Correction &a, const Correction &b) {
        if (a.valeur != b.valeur) {
            return a.valeur > b.valeur;
        }
        if (a.cout != b.cout) {
            return a.cout < b.cout;
        }
        return a.place < b.place;
    });

    std::cout << "NOTES " << notes << '\n';
    std::cout << "HESITATIONS " << hesitations << '\n';
    std::cout << "QUESTIONS " << questions << '\n';
    std::cout << "CONTOURNEMENTS " << contournements << '\n';
    std::cout << "NON_ESSAYES " << nonEssayes << '\n';
    std::cout << "ABANDONS " << abandons << '\n';
    std::cout << "ANNULATIONS " << annulations << '\n';
    std::cout << "PREMIERE_ANNULATION " << premiereAnnulation << '\n';

    std::cout << "LE_PLUS_GRAVE";
    if (lePlusGrave.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string &s : lePlusGrave) {
            std::cout << ' ' << s;
        }
        std::cout << '\n';
    }

    std::cout << "JOUR_MEME";
    if (jourMeme.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const Correction &c : jourMeme) {
            std::cout << ' ' << c.nom;
        }
        std::cout << '\n';
    }

    std::cout << "ENSUITE";
    if (ensuite.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const Correction &c : ensuite) {
            std::cout << ' ' << c.nom;
        }
        std::cout << '\n';
    }

    return 0;
}

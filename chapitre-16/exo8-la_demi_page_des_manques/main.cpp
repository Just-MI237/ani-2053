#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_set>

static std::uint32_t lireCodepointUtf8(const std::string &s, std::size_t &i) {
    const unsigned char b0 = static_cast<unsigned char>(s[i]);
    if (b0 < 0x80u) {
        ++i;
        return b0;
    }
    if ((b0 & 0xE0u) == 0xC0u && i + 1 < s.size()) {
        const unsigned char b1 = static_cast<unsigned char>(s[i + 1]);
        if ((b1 & 0xC0u) == 0x80u) {
            i += 2;
            return (static_cast<std::uint32_t>(b0 & 0x1Fu) << 6) |
                   static_cast<std::uint32_t>(b1 & 0x3Fu);
        }
    }
    if ((b0 & 0xF0u) == 0xE0u && i + 2 < s.size()) {
        const unsigned char b1 = static_cast<unsigned char>(s[i + 1]);
        const unsigned char b2 = static_cast<unsigned char>(s[i + 2]);
        if ((b1 & 0xC0u) == 0x80u && (b2 & 0xC0u) == 0x80u) {
            i += 3;
            return (static_cast<std::uint32_t>(b0 & 0x0Fu) << 12) |
                   (static_cast<std::uint32_t>(b1 & 0x3Fu) << 6) |
                   static_cast<std::uint32_t>(b2 & 0x3Fu);
        }
    }
    if ((b0 & 0xF8u) == 0xF0u && i + 3 < s.size()) {
        const unsigned char b1 = static_cast<unsigned char>(s[i + 1]);
        const unsigned char b2 = static_cast<unsigned char>(s[i + 2]);
        const unsigned char b3 = static_cast<unsigned char>(s[i + 3]);
        if ((b1 & 0xC0u) == 0x80u && (b2 & 0xC0u) == 0x80u && (b3 & 0xC0u) == 0x80u) {
            i += 4;
            return (static_cast<std::uint32_t>(b0 & 0x07u) << 18) |
                   (static_cast<std::uint32_t>(b1 & 0x3Fu) << 12) |
                   (static_cast<std::uint32_t>(b2 & 0x3Fu) << 6) |
                   static_cast<std::uint32_t>(b3 & 0x3Fu);
        }
    }
    ++i;
    return b0;
}

static void ajouterUtf8(std::string &out, std::uint32_t cp) {
    if (cp < 0x80u) {
        out.push_back(static_cast<char>(cp));
    } else if (cp < 0x800u) {
        out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    } else if (cp < 0x10000u) {
        out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
        out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    } else {
        out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
        out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
        out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    }
}

static bool estEspace(std::uint32_t cp) {
    return cp == ' ' || cp == '\t' || cp == '\r' || cp == '\v' || cp == '\f' ||
           cp == 0x00A0u || cp == 0x202Fu;
}

static bool estLettreOuChiffreEtMinuscule(std::uint32_t &cp) {
    if (cp >= '0' && cp <= '9') {
        return true;
    }
    if (cp >= 'a' && cp <= 'z') {
        return true;
    }
    if (cp >= 'A' && cp <= 'Z') {
        cp += 32u;
        return true;
    }
    if ((cp >= 0x00C0u && cp <= 0x00D6u) || (cp >= 0x00D8u && cp <= 0x00DEu)) {
        cp += 0x20u;
        return true;
    }
    if ((cp >= 0x00DFu && cp <= 0x00F6u) || (cp >= 0x00F8u && cp <= 0x00FFu)) {
        return true;
    }
    if (cp == 0x0152u) {
        cp = 0x0153u;
        return true;
    }
    if (cp == 0x0178u) {
        cp = 0x00FFu;
        return true;
    }
    if (cp >= 0x0100u && cp <= 0x017Fu) {
        return true;
    }
    return false;
}

static bool estAnnee20xx(const std::string &mot) {
    if (mot.size() != 4) {
        return false;
    }
    if (mot[0] != '2' || mot[1] != '0') {
        return false;
    }
    return (mot[2] >= '0' && mot[2] <= '9') && (mot[3] >= '0' && mot[3] <= '9');
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const std::unordered_set<std::string> excuses = {
        "d\xC3\xA9sol\xC3\xA9",
        "d\xC3\xA9sol\xC3\xA9""e",
        "d\xC3\xA9sol\xC3\xA9s",
        "malheureusement",
        "pardon",
        "excusez",
        "h\xC3\xA9las"
    };

    const std::unordered_set<std::string> promesses = {
        "bient\xC3\xB4t",
        "prochaine",
        "prochainement",
        "futur",
        "future",
        "ult\xC3\xA9rieurement"
    };

    const std::unordered_set<std::string> jargons = {
        "texture",
        "s\xC3\xA9rialiser",
        "s\xC3\xA9rialisation",
        "importer",
        "instance",
        "compiler",
        "pointeur",
        "m\xC3\xA9moire",
        "biblioth\xC3\xA8que",
        "shader"
    };

    int nbLignes = 0;
    int nbExcuses = 0;
    int nbPromesses = 0;
    int nbJargons = 0;
    bool uneFaute = false;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        bool nonVide = false;
        std::size_t p = 0;
        while (p < ligne.size()) {
            const std::uint32_t cp = lireCodepointUtf8(ligne, p);
            if (!estEspace(cp)) {
                nonVide = true;
                break;
            }
        }
        if (!nonVide) {
            continue;
        }

        nbLignes += 1;
        bool aExcuse = false;
        bool aPromesse = false;
        bool aJargon = false;

        auto traiterMot = [&](const std::string &mot) {
            if (mot.empty()) {
                return;
            }
            if (excuses.find(mot) != excuses.end()) {
                aExcuse = true;
            }
            if (promesses.find(mot) != promesses.end() || estAnnee20xx(mot)) {
                aPromesse = true;
            }
            if (jargons.find(mot) != jargons.end()) {
                aJargon = true;
            }
        };

        std::string courant;
        std::size_t i = 0;
        while (i < ligne.size()) {
            std::uint32_t cp = lireCodepointUtf8(ligne, i);
            if (estLettreOuChiffreEtMinuscule(cp)) {
                ajouterUtf8(courant, cp);
            } else {
                traiterMot(courant);
                courant.clear();
            }
        }
        traiterMot(courant);

        std::cout << nbLignes;
        if (!aExcuse && !aPromesse && !aJargon) {
            std::cout << " OK\n";
        } else {
            uneFaute = true;
            if (aExcuse) {
                std::cout << " EXCUSE";
                nbExcuses += 1;
            }
            if (aPromesse) {
                std::cout << " PROMESSE";
                nbPromesses += 1;
            }
            if (aJargon) {
                std::cout << " JARGON";
                nbJargons += 1;
            }
            std::cout << '\n';
        }
    }

    const bool tropLong = (nbLignes > 20);
    std::cout << "LIGNES " << nbLignes << '\n';
    std::cout << "EXCUSES " << nbExcuses << '\n';
    std::cout << "PROMESSES " << nbPromesses << '\n';
    std::cout << "JARGONS " << nbJargons << '\n';
    std::cout << "LONGUEUR " << (tropLong ? "TROP_LONG" : "OK") << '\n';

    if (nbLignes == 0) {
        std::cout << "VERDICT VIDE\n";
    } else if (!uneFaute && !tropLong) {
        std::cout << "VERDICT HONNETE\n";
    } else {
        std::cout << "VERDICT A_RECRIRE\n";
    }

    return 0;
}

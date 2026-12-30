#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Triangle {
    long long a;
    long long b;
    long long c;
};

struct Objet {
    std::string nom;
    bool ouvertParO;
    std::vector<Triangle> triangles;
};

std::string nomSansExtension(const std::string& fichier) {
    std::size_t pos = fichier.rfind('.');
    if (pos == std::string::npos) {
        return fichier;
    }
    return fichier.substr(0, pos);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string nomFichier;
    if (!std::getline(std::cin, nomFichier)) {
        return 0;
    }
    if (!nomFichier.empty() && nomFichier.back() == '\r') {
        nomFichier.pop_back();
    }

    std::vector<std::string> sommets;
    std::vector<Objet> objets;
    objets.push_back({nomSansExtension(nomFichier), false, {}});
    std::size_t objetCourant = 0;

    std::vector<std::string> ordrePertes;
    std::unordered_map<std::string, int> comptePertes;

    long long totalTriangles = 0;
    long long facesTriangulees = 0;

    std::string ligne;
    long long numLigne = 0;
    while (std::getline(std::cin, ligne)) {
        numLigne++;
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        std::istringstream iss(ligne);
        std::string mot;
        if (!(iss >> mot)) {
            continue;
        }
        if (mot[0] == '#') {
            continue;
        }

        if (mot == "v") {
            std::string x;
            std::string y;
            std::string z;
            iss >> x >> y >> z;
            sommets.push_back(x + " " + y + " " + z);
        } else if (mot == "o") {
            std::string nom;
            iss >> nom;
            objets.push_back({nom, true, {}});
            objetCourant = objets.size() - 1;
        } else if (mot == "f") {
            std::vector<std::string> elements;
            std::string elem;
            while (iss >> elem) {
                elements.push_back(elem);
            }

            if (elements.size() < 3) {
                std::cout << "REFUS ligne " << numLigne << " objet "
                          << objets[objetCourant].nom << " FACE_TROP_COURTE\n";
                return 0;
            }

            std::vector<long long> indices;
            indices.reserve(elements.size());
            long long nbSommets = static_cast<long long>(sommets.size());
            for (const auto& e : elements) {
                std::size_t slash = e.find('/');
                std::string numStr = (slash == std::string::npos) ? e : e.substr(0, slash);
                long long idx = std::stoll(numStr);
                if (idx < 1 || idx > nbSommets) {
                    std::cout << "REFUS ligne " << numLigne << " objet "
                              << objets[objetCourant].nom << " SOMMET_ABSENT " << idx << '\n';
                    return 0;
                }
                indices.push_back(idx);
            }

            if (indices.size() > 3) {
                facesTriangulees++;
            }
            for (std::size_t i = 1; i + 1 < indices.size(); ++i) {
                objets[objetCourant].triangles.push_back({indices[0], indices[i], indices[i + 1]});
                totalTriangles++;
            }
        } else {
            if (comptePertes.find(mot) == comptePertes.end()) {
                ordrePertes.push_back(mot);
            }
            comptePertes[mot]++;
        }
    }

    int objetsVides = 0;
    for (const auto& obj : objets) {
        if (!obj.triangles.empty()) {
            std::cout << "solid " << obj.nom << '\n';
            for (const auto& t : obj.triangles) {
                std::cout << "facet " << sommets[static_cast<std::size_t>(t.a - 1)]
                          << " | " << sommets[static_cast<std::size_t>(t.b - 1)]
                          << " | " << sommets[static_cast<std::size_t>(t.c - 1)] << '\n';
            }
            std::cout << "endsolid " << obj.nom << '\n';
        } else if (obj.ouvertParO) {
            objetsVides++;
        }
    }

    std::cout << "TRIANGLES " << totalTriangles << '\n';
    std::cout << "TRIANGULEES " << facesTriangulees << '\n';

    if (ordrePertes.empty() && objetsVides == 0) {
        std::cout << "PERD RIEN\n";
    } else {
        for (const auto& mot : ordrePertes) {
            std::cout << "PERD " << mot << ' ' << comptePertes[mot] << '\n';
        }
        if (objetsVides > 0) {
            std::cout << "PERD objet_vide " << objetsVides << '\n';
        }
    }

    return 0;
}

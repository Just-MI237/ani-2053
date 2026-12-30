#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Noeud {
    std::string nom;
    std::unordered_map<std::string, std::string> entrees;
    std::unordered_map<std::string, std::string> sorties;
};

struct Lien {
    int de = -1;
    std::string sortie;
    int vers = -1;
    std::string entree;
    bool fautif = false;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string politique;
    if (!(std::cin >> politique)) {
        return 0;
    }

    std::vector<Noeud> noeuds;
    std::unordered_map<std::string, int> indexNoeud;
    std::set<std::pair<std::string, std::string>> conversions;
    std::vector<Lien> liens;

    auto existeChemin = [&](int depart, int cible) -> bool {
        if (depart == cible) {
            return true;
        }
        std::vector<char> vu(noeuds.size(), 0);
        std::vector<int> pile;
        pile.push_back(depart);
        vu[static_cast<std::size_t>(depart)] = 1;
        while (!pile.empty()) {
            const int u = pile.back();
            pile.pop_back();
            if (u == cible) {
                return true;
            }
            for (const Lien &l : liens) {
                if (l.de == u && !vu[static_cast<std::size_t>(l.vers)]) {
                    vu[static_cast<std::size_t>(l.vers)] = 1;
                    pile.push_back(l.vers);
                }
            }
        }
        return false;
    };

    std::string ligne;
    std::getline(std::cin, ligne);
    while (std::getline(std::cin, ligne)) {
        std::istringstream iss(ligne);
        std::string cmd;
        if (!(iss >> cmd)) {
            continue;
        }
        if (cmd == "NOEUD") {
            std::string nom;
            if (iss >> nom) {
                const int idx = static_cast<int>(noeuds.size());
                indexNoeud[nom] = idx;
                Noeud n;
                n.nom = nom;
                noeuds.push_back(n);
            }
        } else if (cmd == "ENTREE") {
            std::string n;
            std::string prise;
            std::string type;
            if (iss >> n >> prise >> type) {
                auto it = indexNoeud.find(n);
                if (it != indexNoeud.end()) {
                    noeuds[static_cast<std::size_t>(it->second)].entrees[prise] = type;
                }
            }
        } else if (cmd == "SORTIE") {
            std::string n;
            std::string prise;
            std::string type;
            if (iss >> n >> prise >> type) {
                auto it = indexNoeud.find(n);
                if (it != indexNoeud.end()) {
                    noeuds[static_cast<std::size_t>(it->second)].sorties[prise] = type;
                }
            }
        } else if (cmd == "CONVERSION") {
            std::string de;
            std::string vers;
            if (iss >> de >> vers) {
                conversions.insert({de, vers});
            }
        } else if (cmd == "LIER") {
            std::string a;
            std::string sortie;
            std::string b;
            std::string entree;
            if (!(iss >> a >> sortie >> b >> entree)) {
                continue;
            }
            const std::string prefixe = "LIER " + a + " " + sortie + " " + b + " " + entree + " ";
            auto itA = indexNoeud.find(a);
            auto itB = indexNoeud.find(b);
            if (itA == indexNoeud.end() || itB == indexNoeud.end()) {
                std::cout << prefixe << "REFUSE NOEUD_INCONNU\n";
                continue;
            }
            const int ia = itA->second;
            const int ib = itB->second;
            if (ia == ib) {
                std::cout << prefixe << "REFUSE MEME_NOEUD\n";
                continue;
            }
            const Noeud &na = noeuds[static_cast<std::size_t>(ia)];
            const Noeud &nb = noeuds[static_cast<std::size_t>(ib)];
            auto itOut = na.sorties.find(sortie);
            auto itIn = nb.entrees.find(entree);
            if (itOut == na.sorties.end() || itIn == nb.entrees.end()) {
                const bool aEstEntree = (itOut == na.sorties.end()) && (na.entrees.find(sortie) != na.entrees.end());
                const bool bEstSortie = (itIn == nb.entrees.end()) && (nb.sorties.find(entree) != nb.sorties.end());
                if (aEstEntree || bEstSortie) {
                    std::cout << prefixe << "REFUSE SENS\n";
                } else {
                    std::cout << prefixe << "REFUSE PRISE_INCONNUE\n";
                }
                continue;
            }
            const std::string &typeSortie = itOut->second;
            const std::string &typeEntree = itIn->second;
            const bool compatible = (typeSortie == typeEntree) ||
                                    (conversions.find({typeSortie, typeEntree}) != conversions.end());
            const bool fauteType = !compatible;
            if (fauteType && politique == "EMPECHER") {
                std::cout << prefixe << "REFUSE TYPE\n";
                continue;
            }
            if (existeChemin(ib, ia)) {
                std::cout << prefixe << "REFUSE BOUCLE\n";
                continue;
            }

            bool remplace = false;
            for (std::size_t i = 0; i < liens.size(); ++i) {
                if (liens[i].vers == ib && liens[i].entree == entree) {
                    liens.erase(liens.begin() + static_cast<std::ptrdiff_t>(i));
                    remplace = true;
                    break;
                }
            }

            Lien nouveau;
            nouveau.de = ia;
            nouveau.sortie = sortie;
            nouveau.vers = ib;
            nouveau.entree = entree;
            nouveau.fautif = fauteType;
            liens.push_back(nouveau);

            std::string resultat = (fauteType && politique == "SIGNALER") ? "ROUGE" : "ACCEPTE";
            if (remplace) {
                resultat += " REMPLACE";
            }
            std::cout << prefixe << resultat << '\n';
        }
    }

    int fautifs = 0;
    for (const Lien &l : liens) {
        if (l.fautif) {
            fautifs += 1;
        }
    }
    const int signales = (politique == "SIGNALER") ? fautifs : 0;

    std::vector<char> ecrit(noeuds.size(), 0);
    std::vector<int> ordre;
    ordre.reserve(noeuds.size());
    while (ordre.size() < noeuds.size()) {
        for (std::size_t i = 0; i < noeuds.size(); ++i) {
            if (ecrit[i]) {
                continue;
            }
            bool pret = true;
            for (const Lien &l : liens) {
                if (l.vers == static_cast<int>(i) && !ecrit[static_cast<std::size_t>(l.de)]) {
                    pret = false;
                    break;
                }
            }
            if (pret) {
                ecrit[i] = 1;
                ordre.push_back(static_cast<int>(i));
            }
        }
    }

    std::cout << "LIENS " << liens.size() << '\n';
    std::cout << "FAUTIFS " << fautifs << '\n';
    std::cout << "SIGNALES " << signales << '\n';
    std::cout << "ORDRE";
    if (ordre.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (int idx : ordre) {
            std::cout << ' ' << noeuds[static_cast<std::size_t>(idx)].nom;
        }
        std::cout << '\n';
    }
    std::cout << "EXECUTION " << (fautifs == 0 ? "OK" : "ECHEC") << '\n';

    return 0;
}

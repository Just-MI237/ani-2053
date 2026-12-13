#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct EtatDansItem {
    std::vector<std::string> noms;
    std::vector<bool> sel;

    void Ajoute(const std::string &nom) {
        noms.push_back(nom);
        sel.push_back(false);
    }
    void Clic(int i) {
        for (std::size_t k = 0; k < sel.size(); ++k) {
            sel[k] = false;
        }
        if (i >= 0 && static_cast<std::size_t>(i) < sel.size()) {
            sel[static_cast<std::size_t>(i)] = true;
        }
    }
    void AjouteSel(int i) {
        if (i >= 0 && static_cast<std::size_t>(i) < sel.size()) {
            sel[static_cast<std::size_t>(i)] = true;
        }
    }
    void Echange(int i, int j) {
        if (i >= 0 && j >= 0 &&
            static_cast<std::size_t>(i) < noms.size() &&
            static_cast<std::size_t>(j) < noms.size()) {
            std::swap(noms[static_cast<std::size_t>(i)], noms[static_cast<std::size_t>(j)]);
            const bool tmp = sel[static_cast<std::size_t>(i)];
            sel[static_cast<std::size_t>(i)] = sel[static_cast<std::size_t>(j)];
            sel[static_cast<std::size_t>(j)] = tmp;
        }
    }
    void Retire(int i) {
        if (i >= 0 && static_cast<std::size_t>(i) < noms.size()) {
            noms.erase(noms.begin() + i);
            sel.erase(sel.begin() + i);
        }
    }
    void Supprime() {
        std::vector<std::string> nouveaux_noms;
        for (std::size_t k = 0; k < noms.size(); ++k) {
            if (!sel[k]) {
                nouveaux_noms.push_back(noms[k]);
            }
        }
        noms = std::move(nouveaux_noms);
        sel.assign(noms.size(), false);
    }
    std::vector<std::string> Selection() const {
        std::vector<std::string> res;
        for (std::size_t k = 0; k < noms.size(); ++k) {
            if (sel[k]) {
                res.push_back(noms[k]);
            }
        }
        return res;
    }
};

struct EtatParIndex {
    std::vector<std::string> noms;
    std::set<int> sel;

    void Ajoute(const std::string &nom) {
        noms.push_back(nom);
    }
    void Clic(int i) {
        sel.clear();
        if (i >= 0 && static_cast<std::size_t>(i) < noms.size()) {
            sel.insert(i);
        }
    }
    void AjouteSel(int i) {
        if (i >= 0 && static_cast<std::size_t>(i) < noms.size()) {
            sel.insert(i);
        }
    }
    void Echange(int i, int j) {
        if (i >= 0 && j >= 0 &&
            static_cast<std::size_t>(i) < noms.size() &&
            static_cast<std::size_t>(j) < noms.size()) {
            std::swap(noms[static_cast<std::size_t>(i)], noms[static_cast<std::size_t>(j)]);
        }
    }
    void Retire(int i) {
        if (i >= 0 && static_cast<std::size_t>(i) < noms.size()) {
            noms.erase(noms.begin() + i);
        }
    }
    void Supprime() {
        std::vector<std::string> nouveaux_noms;
        for (std::size_t k = 0; k < noms.size(); ++k) {
            if (sel.count(static_cast<int>(k)) == 0) {
                nouveaux_noms.push_back(noms[k]);
            }
        }
        noms = std::move(nouveaux_noms);
        sel.clear();
    }
    std::vector<std::string> Selection() const {
        std::vector<std::string> res;
        for (std::size_t k = 0; k < noms.size(); ++k) {
            if (sel.count(static_cast<int>(k)) > 0) {
                res.push_back(noms[k]);
            }
        }
        return res;
    }
};

struct EtatParId {
    std::vector<std::string> noms;
    std::set<std::string> sel;

    void Ajoute(const std::string &nom) {
        noms.push_back(nom);
    }
    void Clic(int i) {
        sel.clear();
        if (i >= 0 && static_cast<std::size_t>(i) < noms.size()) {
            sel.insert(noms[static_cast<std::size_t>(i)]);
        }
    }
    void AjouteSel(int i) {
        if (i >= 0 && static_cast<std::size_t>(i) < noms.size()) {
            sel.insert(noms[static_cast<std::size_t>(i)]);
        }
    }
    void Echange(int i, int j) {
        if (i >= 0 && j >= 0 &&
            static_cast<std::size_t>(i) < noms.size() &&
            static_cast<std::size_t>(j) < noms.size()) {
            std::swap(noms[static_cast<std::size_t>(i)], noms[static_cast<std::size_t>(j)]);
        }
    }
    void Retire(int i) {
        if (i >= 0 && static_cast<std::size_t>(i) < noms.size()) {
            noms.erase(noms.begin() + i);
        }
    }
    void Supprime() {
        std::vector<std::string> nouveaux_noms;
        for (const std::string &nom : noms) {
            if (sel.count(nom) == 0) {
                nouveaux_noms.push_back(nom);
            }
        }
        noms = std::move(nouveaux_noms);
        sel.clear();
    }
    std::vector<std::string> Selection() const {
        std::vector<std::string> res;
        for (const std::string &nom : noms) {
            if (sel.count(nom) > 0) {
                res.push_back(nom);
            }
        }
        return res;
    }
};

static void AfficherListe(const std::string &prefixe, const std::vector<std::string> &liste) {
    std::cout << prefixe << " ";
    if (liste.empty()) {
        std::cout << "AUCUN";
    } else {
        for (std::size_t i = 0; i < liste.size(); ++i) {
            if (i > 0) {
                std::cout << " ";
            }
            std::cout << liste[i];
        }
    }
    std::cout << "\n";
}

int main() {
    EtatDansItem dans_item;
    EtatParIndex par_index;
    EtatParId par_id;

    std::string op;
    while (std::cin >> op) {
        if (op == "AJOUTE") {
            std::string nom;
            std::cin >> nom;
            dans_item.Ajoute(nom);
            par_index.Ajoute(nom);
            par_id.Ajoute(nom);
        } else if (op == "CLIC") {
            int i = 0;
            std::cin >> i;
            dans_item.Clic(i);
            par_index.Clic(i);
            par_id.Clic(i);
        } else if (op == "AJOUTE_SEL") {
            int i = 0;
            std::cin >> i;
            dans_item.AjouteSel(i);
            par_index.AjouteSel(i);
            par_id.AjouteSel(i);
        } else if (op == "ECHANGE") {
            int i = 0;
            int j = 0;
            std::cin >> i >> j;
            dans_item.Echange(i, j);
            par_index.Echange(i, j);
            par_id.Echange(i, j);
        } else if (op == "RETIRE") {
            int i = 0;
            std::cin >> i;
            dans_item.Retire(i);
            par_index.Retire(i);
            par_id.Retire(i);
        } else if (op == "SUPPRIME") {
            dans_item.Supprime();
            par_index.Supprime();
            par_id.Supprime();
        }
    }

    const std::vector<std::string> sel_item = dans_item.Selection();
    const std::vector<std::string> sel_index = par_index.Selection();
    const std::vector<std::string> sel_id = par_id.Selection();

    AfficherListe("DANS_ITEM PLANCHE", dans_item.noms);
    AfficherListe("DANS_ITEM SELECTION", sel_item);
    AfficherListe("PAR_INDEX PLANCHE", par_index.noms);
    AfficherListe("PAR_INDEX SELECTION", sel_index);
    AfficherListe("PAR_ID PLANCHE", par_id.noms);
    AfficherListe("PAR_ID SELECTION", sel_id);

    std::vector<std::string> faux;
    if (par_index.noms != dans_item.noms || sel_index != sel_item) {
        faux.push_back("PAR_INDEX");
    }
    if (par_id.noms != dans_item.noms || sel_id != sel_item) {
        faux.push_back("PAR_ID");
    }
    AfficherListe("FAUX", faux);
    return 0;
}

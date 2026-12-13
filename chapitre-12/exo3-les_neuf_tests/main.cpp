#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct Fautes {
    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;
    bool secoursEstDoc = false;
    bool secoursFixe = false;
    bool sansNomVide = false;
};

class VarianteAutosave {
  public:
    VarianteAutosave(int intervalle, const Fautes &fautes)
        : mIntervalle(intervalle), mEcoule(0), mChange(false), mFautes(fautes) {}

    void Touch() {
        mChange = true;
        if (mFautes.depuisModif) {
            mEcoule = 0;
        }
    }

    bool Tick(int d) {
        if (mFautes.zeroIgnore && d <= 0) {
            return false;
        }
        if (d > 0 || mFautes.negatifCompte) {
            mEcoule += d;
        }
        const bool saleteOk = mFautes.sansSalete ? true : mChange;
        const bool tempsOk = mFautes.strict ? (mEcoule > mIntervalle) : (mEcoule >= mIntervalle);
        return saleteOk && tempsOk;
    }

    void Saved() {
        if (!mFautes.savedGardeSalete) {
            mChange = false;
        }
        if (!mFautes.savedGardeTemps) {
            mEcoule = 0;
        }
    }

    std::string Secours(const std::string &doc) const {
        if (mFautes.secoursFixe) {
            return "secours.nkref.auto";
        }
        if (mFautes.secoursEstDoc) {
            return doc;
        }
        if (doc.empty()) {
            return mFautes.sansNomVide ? "" : "planche-sans-nom.nkref.auto";
        }
        return doc + ".auto";
    }

  private:
    int mIntervalle;
    int mEcoule;
    bool mChange;
    Fautes mFautes;
};

std::vector<int> ExecuterNeufTests(const Fautes &fautes) {
    std::vector<int> echecs;

    // Test 1: I = 60, 3600 fois Tick(1) ne repond jamais vrai
    {
        VarianteAutosave c(60, fautes);
        bool aReponduVrai = false;
        for (int i = 0; i < 3600; ++i) {
            if (c.Tick(1)) {
                aReponduVrai = true;
            }
        }
        if (aReponduVrai) {
            echecs.push_back(1);
        }
    }

    // Tests 2 et 3 sur le meme composant
    {
        VarianteAutosave c(60, fautes);
        c.Touch();
        bool aReponduVrai = false;
        for (int i = 0; i < 59; ++i) {
            if (c.Tick(1)) {
                aReponduVrai = true;
            }
        }
        if (aReponduVrai) {
            echecs.push_back(2);
        }
        if (!c.Tick(1)) {
            echecs.push_back(3);
        }
    }

    // Tests 4 et 5 sur le meme composant
    {
        VarianteAutosave c(60, fautes);
        c.Touch();
        for (int i = 0; i < 60; ++i) {
            c.Tick(1);
        }
        c.Saved();

        bool aReponduVrai = false;
        for (int i = 0; i < 120; ++i) {
            if (c.Tick(1)) {
                aReponduVrai = true;
            }
        }
        if (aReponduVrai) {
            echecs.push_back(4);
        }

        c.Touch();
        if (!c.Tick(0)) {
            echecs.push_back(5);
        }
    }

    // Test 6: I = 10, Touch(), Saved(), 100 fois Tick(1) ne repond jamais vrai
    {
        VarianteAutosave c(10, fautes);
        c.Touch();
        c.Saved();
        bool aReponduVrai = false;
        for (int i = 0; i < 100; ++i) {
            if (c.Tick(1)) {
                aReponduVrai = true;
            }
        }
        if (aReponduVrai) {
            echecs.push_back(6);
        }
    }

    // Tests 7, 8, 9: nom du fichier de secours
    {
        VarianteAutosave c(60, fautes);
        const std::string doc = "D:/planches/personnages.nkref";
        const std::string secours = c.Secours(doc);

        if (secours == doc) {
            echecs.push_back(7);
        }
        if (secours.size() < doc.size() || secours.compare(0, doc.size(), doc) != 0) {
            echecs.push_back(8);
        }
        if (c.Secours("").empty()) {
            echecs.push_back(9);
        }
    }

    return echecs;
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int detectes = 0;
    int nonDetectes = 0;
    std::vector<std::string> anglesMorts;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(ligne);
        std::string nom;
        if (!(flux >> nom)) {
            continue;
        }

        Fautes fautes;
        bool estFautive = false;
        std::string jeton;
        while (flux >> jeton) {
            if (jeton == "AUCUN") {
                continue;
            }
            estFautive = true;
            if (jeton == "SANS_SALETE") {
                fautes.sansSalete = true;
            } else if (jeton == "DEPUIS_MODIF") {
                fautes.depuisModif = true;
            } else if (jeton == "SAVED_GARDE_TEMPS") {
                fautes.savedGardeTemps = true;
            } else if (jeton == "SAVED_GARDE_SALETE") {
                fautes.savedGardeSalete = true;
            } else if (jeton == "STRICT") {
                fautes.strict = true;
            } else if (jeton == "ZERO_IGNORE") {
                fautes.zeroIgnore = true;
            } else if (jeton == "NEGATIF_COMPTE") {
                fautes.negatifCompte = true;
            } else if (jeton == "SECOURS_EST_DOC") {
                fautes.secoursEstDoc = true;
            } else if (jeton == "SECOURS_FIXE") {
                fautes.secoursFixe = true;
            } else if (jeton == "SANS_NOM_VIDE") {
                fautes.sansNomVide = true;
            }
        }

        const std::vector<int> echecs = ExecuterNeufTests(fautes);
        if (echecs.empty()) {
            std::cout << nom << " PASSE\n";
            if (estFautive) {
                ++nonDetectes;
                anglesMorts.push_back(nom);
            }
        } else {
            std::cout << nom << " ECHOUE";
            for (int num : echecs) {
                std::cout << ' ' << num;
            }
            std::cout << '\n';
            if (estFautive) {
                ++detectes;
            }
        }
    }

    std::cout << "DETECTES " << detectes << '\n';
    std::cout << "NON_DETECTES " << nonDetectes << '\n';
    std::cout << "ANGLE_MORT";
    if (anglesMorts.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string &nom : anglesMorts) {
            std::cout << ' ' << nom;
        }
        std::cout << '\n';
    }

    return 0;
}

#include <iostream>
#include <string>

namespace {

class ComposantSauvegarde {
  public:
    explicit ComposantSauvegarde(long long intervalle)
        : mIntervalle(intervalle), mEcoule(0), mChange(false) {}

    void Touch() {
        mChange = true;
    }

    bool Tick(long long d) {
        if (d > 0) {
            mEcoule += d;
        }
        return mChange && mEcoule >= mIntervalle;
    }

    void Saved() {
        mChange = false;
        mEcoule = 0;
    }

    bool EnAttente() const {
        return mChange;
    }

    static std::string NomSecours(const std::string &document) {
        if (document == "-") {
            return "planche-sans-nom.nkref.auto";
        }
        return document + ".auto";
    }

  private:
    long long mIntervalle;
    long long mEcoule;
    bool mChange;
};

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string motIntervalle;
    long long intervalle = 0;
    std::string motDocument;
    std::string document;
    if (!(std::cin >> motIntervalle >> intervalle >> motDocument >> document)) {
        return 0;
    }

    ComposantSauvegarde autosave(intervalle);
    long long instant = 0;
    bool disqueOk = true;
    long long nbSauvegardes = 0;
    long long nbEchecs = 0;

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "TOUCH") {
            autosave.Touch();
        } else if (cmd == "TICK") {
            long long d = 0;
            std::cin >> d;
            if (d > 0) {
                instant += d;
            }
            if (autosave.Tick(d)) {
                if (disqueOk) {
                    std::cout << instant << " SECOURS\n";
                    autosave.Saved();
                    ++nbSauvegardes;
                } else {
                    std::cout << instant << " ECHEC\n";
                    ++nbEchecs;
                }
            }
        } else if (cmd == "CTRL_S") {
            if (disqueOk) {
                std::cout << instant << " MANUELLE\n";
                autosave.Saved();
            } else {
                std::cout << instant << " MANUELLE_ECHEC\n";
                ++nbEchecs;
            }
        } else if (cmd == "DISQUE") {
            std::string etat;
            std::cin >> etat;
            disqueOk = (etat == "OK");
        }
    }

    std::cout << "SAUVEGARDES " << nbSauvegardes << '\n';
    std::cout << "ECHECS " << nbEchecs << '\n';
    std::cout << "EN_ATTENTE " << (autosave.EnAttente() ? "OUI" : "NON") << '\n';
    std::cout << "SECOURS_NOM " << ComposantSauvegarde::NomSecours(document) << '\n';

    return 0;
}

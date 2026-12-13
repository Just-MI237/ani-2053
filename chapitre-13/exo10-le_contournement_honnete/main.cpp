#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int nbDescendre = 0;
    int nbContourner = 0;
    int nbChercher = 0;
    int nbHonnetes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string tDroit, droit;
        std::string tTemoin, temoin;
        std::string tGenre, genre;
        std::string tCorr;
        long long corr = 0;
        std::string tLivr;
        long long livr = 0;
        std::string tFich;
        long long fich = 0;
        std::string tComm, comm;
        std::string tRev, rev;
        std::string tRet, ret;

        std::cin >> nom
                 >> tDroit >> droit
                 >> tTemoin >> temoin
                 >> tGenre >> genre
                 >> tCorr >> corr
                 >> tLivr >> livr
                 >> tFich >> fich
                 >> tComm >> comm
                 >> tRev >> rev
                 >> tRet >> ret;

        std::string decision;
        bool estContournement = false;

        if (droit == "NON") {
            decision = "CONTOURNER";
            estContournement = true;
            ++nbContourner;
        } else if (temoin == "NON") {
            decision = "CHERCHER";
            ++nbChercher;
        } else if (corr > livr) {
            decision = "CONTOURNER_ET_TICKET";
            estContournement = true;
            ++nbContourner;
        } else {
            decision = "DESCENDRE";
            ++nbDescendre;
        }

        std::cout << nom << ' ' << decision;

        if (estContournement) {
            std::string qualite;
            if (comm == "NON") {
                qualite = "SILENCIEUX";
            } else if (fich > 1 || rev == "NON") {
                qualite = "DEUXIEME_COUCHE";
            } else if (ret == "NON") {
                qualite = "SANS_RETRAIT";
            } else {
                qualite = "HONNETE";
                ++nbHonnetes;
            }
            std::cout << ' ' << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER") {
            std::cout << " ANNONCER";
        }

        std::cout << '\n';
    }

    std::cout << "DESCENDRE " << nbDescendre << '\n';
    std::cout << "CONTOURNER " << nbContourner << '\n';
    std::cout << "CHERCHER " << nbChercher << '\n';
    std::cout << "HONNETES " << nbHonnetes << '\n';

    return 0;
}

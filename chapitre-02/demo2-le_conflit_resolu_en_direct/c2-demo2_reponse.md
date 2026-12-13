DEMONSTRATION 2 : LE CONFLIT RESOLU EN DIRECT

Environnement et datation :
git version 2.34.1
Compilateur : clang++ 14.0.0 (-std=c++17 -Wall -Wextra -Werror)
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Mise en place dans /tmp/s02_d2 :
Commit racine 5095a3c : vitesse.cpp fixe const float vitesse = 100.0f;.
Branche branche-rapide (ac38216) : passe la meme ligne a 250.0f.
Branche main (170d87a) : passe la meme ligne a 180.0f.
Le depot est duplique dans /tmp/s02_d2_copie avant la fusion pour tester le cas des marqueurs oublies.

1. Sortie brute de git merge branche-rapide qui annonce le conflit :
Auto-merging vitesse.cpp
CONFLICT (content): Merge conflict in vitesse.cpp
Automatic merge failed; fix conflicts and then commit the result.

2. Contenu brut de vitesse.cpp avec ses marqueurs :
#include <cstdio>
int main() {
<<<<<<< HEAD
    const float vitesse = 180.0f;
=======
    const float vitesse = 250.0f;
>>>>>>> branche-rapide
    std::printf("vitesse = %.1f\n", vitesse);
    return 0;
}

3. Decision prise et justification :
Je garde const float vitesse = 180.0f; (la version de main), car la valeur 250.0f de branche-rapide etait un reglage rapide d'essai alors que 180.0f correspond au reglage retenu sur la branche principale. Les trois lignes de marqueurs (<<<<<<<, =======, >>>>>>>) et la ligne 250.0f sont supprimees.

4. Fichier reconstruit, compilation et execution de verification :
Contenu final de vitesse.cpp :
#include <cstdio>
int main() {
    const float vitesse = 180.0f;
    std::printf("vitesse = %.1f\n", vitesse);
    return 0;
}

Commande : clang++ -std=c++17 -Wall -Wextra -Werror vitesse.cpp -o /tmp/s02_d2_bin && /tmp/s02_d2_bin
Sortie brute :
vitesse = 180.0
(0 avertissement, code de sortie 0)

5. Validation de la fusion (git add vitesse.cpp && git commit) :
[main 1154f80] Resout le conflit en gardant vitesse = 180.0f

Graphe final (git log --graph --oneline --all) :
*   1154f80 Resout le conflit en gardant vitesse = 180.0f
|\  
| * ac38216 Passe vitesse a 250.0f
* | 170d87a Passe vitesse a 180.0f
|/  
* 5095a3c Version initiale vitesse = 100.0f

6. Question : que se passe-t-il si on valide SANS retirer les marqueurs ? (essai sur /tmp/s02_d2_copie)
Commandes executees sur la copie apres le meme conflit :
git add vitesse.cpp
git commit -m "Validation erronee avec marqueurs laisses dans vitesse.cpp"
clang++ -std=c++17 -Wall vitesse.cpp -o /tmp/s02_d2_bad_bin

Sorties brutes :
Auto-merging vitesse.cpp
CONFLICT (content): Merge conflict in vitesse.cpp
Automatic merge failed; fix conflicts and then commit the result.
[main a9ab144] Validation erronee avec marqueurs laisses dans vitesse.cpp
vitesse.cpp:3:1: error: version control conflict marker in file
<<<<<<< HEAD
^
1 error generated.

Constat :
Git ne verifie pas le contenu du fichier apres git add : il accepte sans broncher de creer le commit de fusion a9ab144 avec les marqueurs <<<<<<<, ======= et >>>>>>> graves a l'interieur du code source. C'est le compilateur (clang++) qui bloque ensuite la construction avec "error: version control conflict marker in file". Un conflit n'est donc jamais resolu tant qu'on n'a pas recompile et relance les tests avant git commit.

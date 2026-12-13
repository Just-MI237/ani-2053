EXERCICE 5 : LA BRANCHE, MESUREE

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Protocole dans /tmp/s02_e5 :
Creation d'un depot contenant cinq fichiers binaires aleatoires de 40 Ko chacun (soit 200 Ko de donnees incompressibles dans le premier commit 03f9d18), mesure de .git avec du -sb, creation de la branche feature-test, nouvelle mesure, puis trois commits ajoutant note1.txt, note2.txt et note3.txt sur feature-test et mesure finale.

Sorties brutes :
[main (root-commit) 03f9d18] Importe cinq fichiers initiaux de 40 Ko
 5 files changed, 0 insertions(+), 0 deletions(-)
 create mode 100644 base_1.bin
 create mode 100644 base_2.bin
 create mode 100644 base_3.bin
 create mode 100644 base_4.bin
 create mode 100644 base_5.bin

Avant creation de branche (du -sb .git) :
312034	.git

Apres git branch feature-test (du -sb .git, ls -la et cat) :
312232	.git
-rw-r--r-- 1 justmaxit justmaxit 41 Dec 13 22:51 .git/refs/heads/feature-test
03f9d186894fe6f21a36b19c88ef78a431baf732

Apres trois commits sur feature-test (7f278c1, f568e60, 67c7332) :
351776	.git
484K	.git

Explication du resultat :
1. Creer la branche feature-test n'a ajoute que 198 octets en taille logique (dont exactement 41 octets pour .git/refs/heads/feature-test : les 40 caracteres hexadecimaux du commit 03f9d18 plus le saut de ligne, plus l'entree de reflog). Les cinq fichiers binaires de 200 Ko ne sont jamais copies : une branche est un simple pointeur nomme vers un commit.
2. Les trois commits suivants n'ont ajoute que 39 544 octets (de 312 232 a 351 776 octets), ce qui correspond uniquement aux petits objets nouveaux (3 blobs de texte, 3 arbres, 3 commits et les entrees de reflog/repertoires d'objets). Chaque nouvel arbre reutilise directement les empreintes des cinq blobs binaires deja stockes dans .git/objects, sans dupliquer les 200 Ko existants.

EXERCICE 7 : LE CONFLIT QUI N'EN EST PAS UN

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Protocole :
Depot nu /tmp/s02_e7_remote.git et deux clones /tmp/s02_e7_a (Alice) et /tmp/s02_e7_b (Bob).
Commit initial dd6d716 : fichier parametres.txt de 25 lignes (ligne 01 = valeur_01 a ligne 25 = valeur_25).
Alice modifie la ligne 02 (d2038c3) et pousse.
Bob modifie la ligne 24 du meme fichier (6fbf52f), puis rapatrie et fusionne origin/main.

Sorties brutes :
[main d2038c3] Modifie la ligne 02
 1 file changed, 1 insertion(+), 1 deletion(-)
To /tmp/s02_e7_remote.git
   dd6d716..d2038c3  main -> main
[main 6fbf52f] Modifie la ligne 24
 1 file changed, 1 insertion(+), 1 deletion(-)

Rapatriement et fusion chez Bob (git fetch origin puis git merge --no-edit origin/main) :
From /tmp/s02_e7_remote
   dd6d716..d2038c3  main       -> origin/main
Auto-merging parametres.txt
Merge made by the 'ort' strategy.
 parametres.txt | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)

Verification des lignes 1 a 3 et 23 a 25 de parametres.txt apres fusion :
ligne 01 = valeur_01
ligne 02 = valeur_alice
ligne 03 = valeur_03
ligne 23 = valeur_23
ligne 24 = valeur_bob
ligne 25 = valeur_25

Constat :
Bien que les deux personnes aient modifie le meme fichier parametres.txt sur des historiques divergents, git fusionne automatiquement sans demander d'intervention humaine (Merge made by the 'ort' strategy). Un conflit ne survient pas a l'echelle du fichier mais a l'echelle de zones de lignes qui se chevauchent ou se touchent : ici la ligne 02 et la ligne 24 sont independantes, donc les deux changements sont assembles proprement.

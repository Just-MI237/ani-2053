EXERCICE 1 : LE DEPOT D'ESSAI

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Commandes executees dans un depot vide (/tmp/s02_e1) :
git init -b main
echo "alpha" > a.txt && git add a.txt && git commit -m "Ajoute le fichier a.txt"
echo "beta" > b.txt && git add b.txt && git commit -m "Ajoute le fichier b.txt"
echo "gamma" > c.txt && git add c.txt && git commit -m "Ajoute le fichier c.txt"

Sortie brute de la creation et des trois commits :
Initialized empty Git repository in /tmp/s02_e1/.git/
[main (root-commit) cfe9a57] Ajoute le fichier a.txt
 1 file changed, 1 insertion(+)
 create mode 100644 a.txt
[main d257776] Ajoute le fichier b.txt
 1 file changed, 1 insertion(+)
 create mode 100644 b.txt
[main 5a6f320] Ajoute le fichier c.txt
 1 file changed, 1 insertion(+)
 create mode 100644 c.txt

Historique en une ligne par commit (git log --oneline) :
5a6f320 Ajoute le fichier c.txt
d257776 Ajoute le fichier b.txt
cfe9a57 Ajoute le fichier a.txt

Graphe de l'historique (git log --graph --oneline --all) :
* 5a6f320 Ajoute le fichier c.txt
* d257776 Ajoute le fichier b.txt
* cfe9a57 Ajoute le fichier a.txt

Constat :
Les trois commits forment une chaine lineaire de cfe9a57 (commit racine sans parent) jusqu'a 5a6f320 (pointe par main). Chaque ligne affiche l'empreinte abregee calculee sur le contenu et les metadonnees du commit, suivie du message.

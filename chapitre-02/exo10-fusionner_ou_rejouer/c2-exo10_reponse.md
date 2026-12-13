EXERCICE 10 : FUSIONNER OU REJOUER

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Protocole :
Un depot de depart (/tmp/s02_e10_base) contient C0 (914eb02), une branche feature avec deux commits F1 (4091c9b) et F2 (5d8fb36), et un commit divergent M1 (d3f22c2) sur main. Ce depot est duplique a l'identique dans /tmp/s02_e10_merge et /tmp/s02_e10_rebase pour faire exactement la meme integration par les deux methodes.

1. Integration par fusion (git merge --no-edit feature sur main)
Sorties brutes :
Merge made by the 'ort' strategy.
 feat.txt | 2 ++
 1 file changed, 2 insertions(+)
 create mode 100644 feat.txt

git log --graph --oneline --all :
*   e9d28cb Merge branch 'feature'
|\  
| * 5d8fb36 F2 : ajoute les tests de la fonctionnalite
| * 4091c9b F1 : ajoute le squelette de la fonctionnalite
* | d3f22c2 M1 : corrige un bug sur main
|/  
* 914eb02 C0 : base du projet

En-tete du commit HEAD (git cat-file -p HEAD | head -5) :
tree 5f51eb92b27c4276a89a8c2835027216c0a96497
parent d3f22c29d4da274d5761c45d4464e06c6c27d2be
parent 5d8fb365fc70b1ffe5cce0aeefef9b6c1b348e3a
author Etudiant <etudiant@example.com> 1797198879 +0100
committer Etudiant <etudiant@example.com> 1797198879 +0100

2. Integration en rejouant (git checkout feature, git rebase main, git checkout main, git merge --ff-only feature)
Sorties brutes :
Switched to branch 'feature'
Successfully rebased and updated refs/heads/feature.
Switched to branch 'main'
Updating d3f22c2..7c3ba40
Fast-forward
 feat.txt | 2 ++
 1 file changed, 2 insertions(+)
 create mode 100644 feat.txt

git log --graph --oneline --all :
* 7c3ba40 F2 : ajoute les tests de la fonctionnalite
* 05b441a F1 : ajoute le squelette de la fonctionnalite
* d3f22c2 M1 : corrige un bug sur main
* 914eb02 C0 : base du projet

En-tete du commit HEAD (git cat-file -p HEAD | head -5) :
tree 5f51eb92b27c4276a89a8c2835027216c0a96497
parent 05b441abfe55ba37f01e07c81704582dd8e6805d
author Etudiant <etudiant@example.com> 1797198879 +0100
committer Etudiant <etudiant@example.com> 1797198879 +0100

3. Comparaison et preference argumentee
Les deux integrations aboutissent exactement au meme etat de fichiers : l'empreinte de l'arbre final est strictement identique (tree 5f51eb92b27c4276a89a8c2835027216c0a96497).
Les differences portent sur l'historique :
- Avec merge, un commit a deux parents (e9d28cb) est cree, les empreintes originales 4091c9b et 5d8fb36 ne changent pas, et le graphe montre fidelement que feature a ete developpee en parallele de M1.
- Avec rebase, le graphe est strictement lineaire (un seul parent par commit), mais les empreintes de F1 et F2 ont toutes ete recalculees (4091c9b devient 05b441a, 5d8fb36 devient 7c3ba40).

Preference et argument :
En equipe, je prefere lire le graphe par fusion (merge) pour integrer une branche terminee dans main, et reserver rebase a une branche locale non encore partagee. L'argument est la securite et la tracabilite : merge conserve intactes les empreintes deja poussees ou relues par les coequipiers (pas de push --force ni d'historique casse) et regroupe visuellement les commits d'une meme fonctionnalite sous un seul noeud de fusion, facile a annuler en bloc si la fonctionnalite pose probleme.

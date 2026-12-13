EXERCICE 8 : SIX MANIERES DE DEFAIRE

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Toutes les manipulations ont ete executees dans /tmp/s02_e8 connecte au depot nu /tmp/s02_e8_remote.git, a partir du commit initial c6d1461 (app.txt contient "version 1").

1. Une modification non voulue (repertoire de travail uniquement)
Action : echo "ligne cassee" >> app.txt
Remede : git restore app.txt
Sorties brutes :
 M app.txt
(apres git restore app.txt, git status -s est vide et cat app.txt affiche :)
version 1

2. Un add de trop (fichier mis a l'index par erreur)
Action : echo "brouillon" >> app.txt && git add app.txt
Remede : git restore --staged app.txt
Sorties brutes :
M  app.txt
(apres git restore --staged app.txt :)
 M app.txt
La modification reste intacte dans le repertoire de travail, mais n'est plus dans l'index.

3. Un commit de trop (local, pas encore pousse)
Action : echo "essai local" >> app.txt && git add app.txt && git commit -m "Commit local fait trop tot"
Remede : git reset --soft HEAD~1
Sorties brutes :
[main a523178] Commit local fait trop tot
 1 file changed, 1 insertion(+)
a523178 Commit local fait trop tot
c6d1461 Version initiale de app.txt
(apres git reset --soft HEAD~1 :)
c6d1461 Version initiale de app.txt
M  app.txt
Le commit a523178 est defait mais la modification reste dans l'index et sur le disque, prete a etre corrigee.

4. Un commit deja pousse qu'il faut annuler
Action : commit 6f3b19e pousse sur origin/main.
Remede : git revert --no-edit HEAD puis git push (sans jamais reecrire l'historique partage).
Sorties brutes :
[main 6f3b19e] Introduit une constante erronee
 1 file changed, 1 insertion(+)
To /tmp/s02_e8_remote.git
   c6d1461..6f3b19e  main -> main
[main 1a2cc64] Revert "Introduit une constante erronee"
 Date: Sun Dec 13 22:51:48 2026 +0100
 1 file changed, 1 deletion(-)
To /tmp/s02_e8_remote.git
   6f3b19e..1a2cc64  main -> main
1a2cc64 Revert "Introduit une constante erronee"
6f3b19e Introduit une constante erronee
c6d1461 Version initiale de app.txt
version 1

5. Un travail en cours a mettre de cote
Action : echo "chantier en cours" >> app.txt
Remede : git stash push -m "Chantier app.txt en cours", puis git stash pop pour reprendre.
Sorties brutes :
 M app.txt
Saved working directory and index state On main: Chantier app.txt en cours
stash@{0}: On main: Chantier app.txt en cours
(apres git stash pop :)
On branch main
Your branch is up to date with 'origin/main'.

Changes not staged for commit:
  (use "git add <file>..." to update what will be committed)
  (use "git restore <file>..." to discard changes in working directory)
	modified:   app.txt

no changes added to commit (use "git add" and/or "git commit -a")
Dropped refs/stash@{0} (28d64d380c205702a9359370c26185c8e330cbe5)
 M app.txt
version 1
chantier en cours

6. Un commit "perdu" a retrouver par le reflog
Action : creation du commit 0d65c93 (precieux.txt), puis destruction par git reset --hard HEAD~1.
Remede : lecture de git reflog pour relever l'empreinte 0d65c93, puis git reset --hard 0d65c93.
Sorties brutes :
[main 0d65c93] Ajoute le module precieux.txt
 1 file changed, 1 insertion(+)
 create mode 100644 precieux.txt
Commit cree : 0d65c93
HEAD is now at 1a2cc64 Revert "Introduit une constante erronee"
Apres reset --hard :
1a2cc64 Revert "Introduit une constante erronee"
6f3b19e Introduit une constante erronee
c6d1461 Version initiale de app.txt
ls: cannot access 'precieux.txt': No such file or directory
Reflog :
1a2cc64 HEAD@{0}: reset: moving to HEAD~1
0d65c93 HEAD@{1}: commit: Ajoute le module precieux.txt
1a2cc64 HEAD@{2}: reset: moving to HEAD
1a2cc64 HEAD@{3}: revert: Revert "Introduit une constante erronee"
6f3b19e HEAD@{4}: commit: Introduit une constante erronee
HEAD is now at 0d65c93 Ajoute le module precieux.txt
Apres recuperation :
0d65c93 Ajoute le module precieux.txt
1a2cc64 Revert "Introduit une constante erronee"
6f3b19e Introduit une constante erronee
travail precieux

EXERCICE 2 : LES TROIS ENDROITS

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Etape 1 : modification de a.txt (echo "alpha modifie" >> a.txt) puis git status

Sortie brute :
On branch main
Changes not staged for commit:
  (use "git add <file>..." to update what will be committed)
  (use "git restore <file>..." to discard changes in working directory)
	modified:   a.txt

no changes added to commit (use "git add" and/or "git commit -a")

Etape 2 : mise a l'index (git add a.txt) puis git status

Sortie brute :
On branch main
Changes to be committed:
  (use "git restore --staged <file>..." to unstage)
	modified:   a.txt

Etape 3 : validation (git commit -m "Complete le contenu de a.txt") puis git status

Sortie brute :
[main 6cf54be] Complete le contenu de a.txt
 1 file changed, 1 insertion(+)
On branch main
nothing to commit, working tree clean

Ce qui change entre les trois sorties :
1. Apres modification, a.txt apparait sous "Changes not staged for commit" : le changement existe uniquement dans le repertoire de travail, tandis que l'index et le depot (.git) gardent encore l'ancienne version. Git indique d'ailleurs que rien n'est pret pour un commit et propose git add pour promouvoir le fichier ou git restore pour annuler.
2. Apres git add a.txt, a.txt passe sous "Changes to be committed" : la nouvelle version est copiee dans l'index (le stage) et fera partie du prochain commit. Le depot (.git) n'a pas encore de nouveau commit, et git propose git restore --staged pour retirer le fichier de l'index sans perdre la modification.
3. Apres git commit, un nouvel instantane (6cf54be) est grave dans le depot (.git). Les trois endroits (repertoire de travail, index et dernier commit) contiennent desormais exactement le meme etat : git status repond "nothing to commit, working tree clean".

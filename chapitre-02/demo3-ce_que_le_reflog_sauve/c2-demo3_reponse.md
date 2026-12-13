DEMONSTRATION 3 : CE QUE LE REFLOG SAUVE

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

1. Creation puis destruction volontaire par git reset --hard HEAD~1 (/tmp/s02_d3)
Deux commits sont crees : a6714af (travail.txt) puis be5d5e8 (fonction.txt contenant "fonction critique").

Avant destruction (git log --oneline) :
be5d5e8 Commit 2 : ajoute fonction.txt
a6714af Commit 1 : etat initial

Destruction par git reset --hard HEAD~1 :
HEAD is now at a6714af Commit 1 : etat initial

Preuve de la perte (git log --oneline et ls -la fonction.txt) :
a6714af Commit 1 : etat initial
ls: cannot access 'fonction.txt': No such file or directory

Le commit be5d5e8 n'apparait plus dans l'historique et fonction.txt a disparu du repertoire de travail.

2. Recuperation par le reflog (commandes exactes dans l'ordre)

Etape 1 : git reflog
Sortie brute :
a6714af HEAD@{0}: reset: moving to HEAD~1
be5d5e8 HEAD@{1}: commit: Commit 2 : ajoute fonction.txt
a6714af HEAD@{2}: commit (initial): Commit 1 : etat initial

Etape 2 : git reset --hard be5d5e8
Sortie brute :
HEAD is now at be5d5e8 Commit 2 : ajoute fonction.txt

Etape 3 : verification (git log --oneline et cat fonction.txt)
be5d5e8 Commit 2 : ajoute fonction.txt
a6714af Commit 1 : etat initial
fonction critique

Le commit et le fichier sont integralement restaures.

3. Mesure et verification des deux questions

Question 1 : combien de temps le reflog garde-t-il une trace ?
Source officielle consultee sur la machine : page de manuel man git-gc (git-gc(1), section gc.reflogExpire et gc.reflogExpireUnreachable).
Extrait brut releve :
       gc.reflogExpire, gc.<pattern>.reflogExpire
	   git reflog expire removes reflog entries older than
	   this time; defaults to 90 days.
       gc.reflogExpireUnreachable,
       gc.<pattern>.reflogExpireUnreachable
	   git reflog expire removes reflog entries older than
	   this time and are not reachable from the current tip;
	   defaults to 30 days.

Par defaut, le reflog conserve 90 jours les entrees accessibles depuis une branche, et 30 jours les entrees inaccessibles (comme un commit orphelin apres un git reset --hard).

Question 2 : ce qui n'a jamais ete valide est-il rattrapable par le reflog ?
Essai reel dans /tmp/s02_d3 :
echo "modification jamais validee" >> travail.txt
git status -s
git reset --hard HEAD
cat travail.txt
git reflog -n 5

Sorties brutes :
 M travail.txt
HEAD is now at be5d5e8 Commit 2 : ajoute fonction.txt
etat initial
be5d5e8 HEAD@{0}: reset: moving to HEAD
be5d5e8 HEAD@{1}: reset: moving to be5d5e8
a6714af HEAD@{2}: reset: moving to HEAD~1
be5d5e8 HEAD@{3}: commit: Commit 2 : ajoute fonction.txt
a6714af HEAD@{4}: commit (initial): Commit 1 : etat initial

Constat :
Non. La ligne "modification jamais validee" a ete effacee definitivement par git reset --hard HEAD, et le reflog ne contient aucune trace de cet etat (HEAD@{0} et HEAD@{1} pointent tous deux sur be5d5e8). Le reflog n'enregistre que les deplacements de HEAD entre commits existants dans .git ; une modification restee uniquement dans le repertoire de travail sans jamais avoir ete commitee (ni mise a l'index) n'existe nulle part dans .git et ne peut pas etre recuperee par le reflog.

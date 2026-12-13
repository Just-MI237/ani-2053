EXERCICE 6 : LE CONFLIT PROVOQUE

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Protocole :
Depot nu /tmp/s02_e6_remote.git et deux clones independants /tmp/s02_e6_a (Alice) et /tmp/s02_e6_b (Bob).
Commit initial 58a898f : config.h contient "const float vitesse = 100.0f;".
Alice passe vitesse a 250.0f (c19a814) et pousse.
Bob passe la meme ligne a 180.0f (132bfdb) et tente de pousser.

1. Poussee d'Alice (reussie) :
[main c19a814] Passe la vitesse a 250 pour les tests rapides
 1 file changed, 1 insertion(+), 1 deletion(-)
To /tmp/s02_e6_remote.git
   58a898f..c19a814  main -> main

2. Poussee de Bob (refus non-fast-forward) :
[main 132bfdb] Regle la vitesse a 180 selon le ressenti manette
 1 file changed, 1 insertion(+), 1 deletion(-)
To /tmp/s02_e6_remote.git
 ! [rejected]        main -> main (fetch first)
error: failed to push some refs to '/tmp/s02_e6_remote.git'
hint: Updates were rejected because the remote contains work that you do
hint: not have locally. This is usually caused by another repository pushing
hint: to the same ref. You may want to first integrate the remote changes
hint: (e.g., 'git pull ...') before pushing again.
hint: See the 'Note about fast-forwards' in 'git push --help' for details.

3. Rapatriement et fusion chez Bob (git fetch origin puis git merge origin/main) :
From /tmp/s02_e6_remote
   58a898f..c19a814  main       -> origin/main
Auto-merging config.h
CONFLICT (content): Merge conflict in config.h
Automatic merge failed; fix conflicts and then commit the result.

4. Etat pendant le conflit (git status) :
On branch main
Your branch and 'origin/main' have diverged,
and have 1 and 1 different commits each, respectively.
  (use "git pull" to merge the remote branch into yours)

You have unmerged paths.
  (fix conflicts and run "git commit")
  (use "git merge --abort" to abort the merge)

Unmerged paths:
  (use "git add <file>..." to mark resolution)
	both modified:   config.h

no changes added to commit (use "git add" and/or "git commit -a")

5. Contenu de config.h avec marqueurs de conflit :
<<<<<<< HEAD
const float vitesse = 180.0f;
=======
const float vitesse = 250.0f;
>>>>>>> origin/main

6. Resolution, validation et envoi (retrait des marqueurs en retenant 180.0f, git add config.h, git commit, git push) :
[main 1023c4a] Resout le conflit sur vitesse en retenant 180.0f
To /tmp/s02_e6_remote.git
   c19a814..1023c4a  main -> main

Graphe final (git log --graph --oneline --all) :
*   1023c4a Resout le conflit sur vitesse en retenant 180.0f
|\  
| * c19a814 Passe la vitesse a 250 pour les tests rapides
* | 132bfdb Regle la vitesse a 180 selon le ressenti manette
|/  
* 58a898f Definit la vitesse initiale a 100

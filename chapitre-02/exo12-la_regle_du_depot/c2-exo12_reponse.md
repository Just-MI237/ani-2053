EXERCICE 12 : LA REGLE DU DEPOT (EQUIPE DE QUATRE ETUDIANTS)

Environnement et datation :
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

REGLEMENT GIT DU PROJET (APPLICABLE DES DEMAIN)

1. Nommage des branches
- La branche main est toujours compilable et passe les tests. Personne n'y pousse directement.
- Tout travail se fait sur une branche courte nommee selon le modele : prenom/type-sujet-court (exemples : alice/feat-collision-balle, bob/fix-fuite-texture, clara/docs-mesures-s2).
- Types autorises : feat (ajout), fix (correction), test (tests), docs (documentation).
- Duree de vie maximale d'une branche : 3 jours. Au-dela, on decoupe le travail pour eviter les conflits geants. Une branche fusionnee est supprimee apres integration.

2. Contenu et message d'un commit
- Un commit = un sujet verifiable. Si le message contient "et aussi", on decoupe avec git add -p avant de valider.
- Avant de commiter, on compile sans avertissement (-Wall) et on lance la suite de tests.
- Format du message : premiere ligne a l'imperatif de 72 caracteres au plus qui dit ce que le commit fait ; une ligne vide ; corps qui explique pourquoi (cause du bug, mesure, contrainte). Messages vagues interdits ("fix", "wip", "maj", "test").
- Chaque membre configure son identite exacte (git config user.email) correspondant a celle declaree sur le portail.

3. Qui relit quoi
- Toute integration vers main passe par une Pull Request relue et approuvee par au moins un autre membre de l'equipe (jamais son propre code).
- Regle de rotation sur quatre membres : celui qui ouvre la PR choisit un relecteur qui travaille sur un module voisin, afin qu'au moins deux personnes connaissent chaque partie du code.
- Le relecteur verifie quatre points avant d'approuver : le code compile chez lui, les tests passent, le diff ne contient aucun fichier parasite, et les messages de commits disent le pourquoi.

4. Ce qui est strictement interdit
- git push --force (et --force-with-lease sur main) sur toute branche partagee.
- Rejouer par git rebase des commits deja pousses et recuperes par un coequipier.
- Commiter des fichiers generes (Build/, *.exe, *.o, *.obj, *.lib, *.dll), le kit moteur (NkentseuKit/, Canvas/), des reglages personnels d'editeur, des binaires lourds non indispensables ou tout secret (cle API, mot de passe, jeton). Le fichier .gitignore est verifie des le premier jour.
- Resoudre un conflit en laissant des marqueurs <<<<<<< ou sans recompiler et relancer les tests.

5. Procedure quand quelqu'un casse la branche principale (main)
- Priorite immediate : on arrete d'empiler des commits par-dessus une branche main cassee et on previent le groupe sur le canal d'equipe.
- Delai de 15 minutes : si le correctif est trivial (une ligne evidente) et re-teste tout de suite, on ouvre une PR urgente de correction.
- Sinon (ou si personne n'a le correctif sous 15 minutes), on annule proprement le commit fautif sur main avec git revert <hash> (jamais git reset --hard ni push --force) afin de rendre main verte pour les trois autres membres.
- L'auteur reprend ensuite sa correction au calme sur une nouvelle branche, ajoute un test qui reproduit la casse, et repasse par une PR normale.

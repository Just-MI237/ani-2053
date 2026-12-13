EXERCICE 9 : L'HISTOIRE D'UN FICHIER

Environnement et datation :
Fichier choisi : Applications/NkRef/src/NkRef/main.cpp (depot Nkentseu)
Commit de reference : 00ae3c56 2026-12-12
git version 2.34.1
Version Jenga : 2.9.0

Commandes executees :
git log --format="COMMIT %h | %ad | %s" --date=short -- Applications/NkRef/src/NkRef/main.cpp
git log --numstat --format="COMMIT %h | %ad | %s" --date=short -- Applications/NkRef/src/NkRef/main.cpp

1. Creation du fichier
Le fichier Applications/NkRef/src/NkRef/main.cpp compte 18 commits au total entre le 11 aout 2026 et le 1er decembre 2026.
Il est cree au commit 4185c1ab (2026-08-11) : "NkRef etape 0: canevas infini nu". A sa naissance, c'est un canevas minimal avec deplacement (pan), zoom ancre sous le curseur via NkRefView, grille adaptative en puissances de 2, axes d'origine et crochets d'automatisation (NK_AGENT_SHOT/EXIT/PAN/ZOOM). Des le commit suivant (bbc12e84, meme jour), l'auteur corrige un segfault sous Linux/WSLg en s'assurant que le contexte OpenGL meure avant le Display X11.

2. Chronologie des 18 commits (du plus ancien au plus recent)
- 4185c1ab (2026-08-11) : Etape 0, canevas infini nu
- bbc12e84 (2026-08-11) : Correction ordre de destruction GL/Display sous WSLg
- 3eabd19a (2026-08-11) : Etape 1, images sur la planche, glisser-deposer, presse-papiers, poignees
- a127dd80 (2026-08-11) : Rangement compact Pack (Ctrl+P) et raccourcis fenetre discrete
- 152a3122 (2026-08-11) : Fenetre sans bordure a en-tete escamotable et Pack en bloc
- c643883c (2026-08-11) : Tiroir de proprietes NKGui, plafond d'import 4096px anti-crash et culling
- d6f65103 (2026-08-11) : Crayon colore en coordonnees monde et refus propre des webp/avif (+132 / -15)
- b3a5bdcf (2026-08-11) : Themes sombre et clair via NkRefColors (+128 / -31)
- 3c4388e2 (2026-08-11) : Menu clic droit PureRef et fenetre Reglages a onglets (+304 / -36)
- ce4ce72d (2026-08-11) : Empaquetage testeurs et police GUI embarquee (+4 / -2)
- 7591a7f2 (2026-08-11) : Etape 2, format binaire .nkref deterministe, Ctrl+S/O/K et Recents (+315 / -16)
- 5b9eb20d (2026-08-11) : Option afficher/cacher la grille persistee dans .nkref (+48 / -24)
- bc27f36c (2026-09-10) : Mise a jour avec main (+13 / -9)
- 627b4d3f (2026-09-24) : Travail en attente NkRef, NKCanvas et NKWindow (+177 / -16)
- e2395bf4 (2026-10-10) : Numerotation 0.3.0 (+1 / -1)
- 6941e435 (2026-10-10) : NkRef 0.3.1 programme fenetre sans console (+1 / -1)
- 3ae03059 (2026-11-20) : Ouverture d'une planche deposee par glisser-deposer comme Ctrl+O (+109 / -3)
- 533558c9 (2026-12-01) : Retrait complet de la bibliotheque standard C++ (+180 / -102)

Note de mesure : le clone local etant un clone partiel sans anciens blobs avant d6f65103, les chiffres --numstat exacts ont ete releves sur les 12 commits locaux (de d6f65103 a 533558c9).

3. Les trois moments ou le fichier a le plus change (d'apres --numstat mesure)
1. 3c4388e2 (2026-08-11, +304 / -36, soit 340 lignes touchees) : ajout du menu contextuel clic droit inspire de PureRef et d'une fenetre Reglages a trois onglets (Preferences, Couleurs, Raccourcis), plus la gestion d'occlusion des clics et des crochets NK_AGENT_MENU/SETTINGS.
2. 7591a7f2 (2026-08-11, +315 / -16, soit 331 lignes touchees) : passage a l'etape 2 avec l'enregistrement complet en fichier .nkref (octets source embarques, traits, vue, theme), les raccourcis Ctrl+S/O/K, les dialogues natifs, le menu des fichiers recents et l'etoile non-enregistre dans le titre.
3. 533558c9 (2026-12-01, +180 / -102, soit 282 lignes touchees) : suppression complete de toute dependance a la bibliotheque standard C++ au profit des conteneurs et utilitaires internes de Nkentseu.

4. Ce que les messages disent des raisons
Les messages montrent une progression guidee par des retours d'usage reels et des incidents mesures :
- plusieurs gros ajouts repondent directement a des demandes ou retours de terrain ("demande Rihen", "retour 6-sur-8: formats webp/avif non decodes", "reponse a la question de Rihen", "l'ancien sqrt(aire) donnait une colonne") ;
- les correctifs techniques nomment la cause exacte (segfault glXDestroyContext sous WSLg, pics VRAM sur photos 24-48 Mpx corriges par un plafond 4096 px, recouvrement de l'onglet par le panneau) ;
- les changements de fin d'annee visent la finition produit et l'alignement moteur (programme sans console, ouverture directe par glisser-deposer, retrait de la STL).

EXERCICE 3 : LE MESSAGE QUI SERT

Environnement et datation :
Depot moteur Nkentseu au commit 00ae3c56 2026-12-12
git version 2.34.1
Version Jenga : 2.9.0

Trois commits releves dans le depot Nkentseu par git show --stat :

Commit 1 : 89883834 (2026-12-12)
Sortie brute :
commit 89883834cbdae280e56ceebc3f7e643d49459e7e
Author: LeTeguis <teuguiasederis@gmail.com>
Date:   Sat Dec 12 17:12:49 2026 +0100

    Entree : un bouton de souris dont le relachement s'est perdu se relache
    
    NKGui : RelacherBoutons() remet les boutons a zero. NKWindow (Windows) : un deplacement ou un redimensionnement de fenetre
    ne demarre que si le bouton gauche est vraiment tenu. Pointeurs : NKEditorKit et NKCode (repos de l'editeur).

 Applications/NKCode                                |  2 +-
 Engine/NKEditorKit                                 |  2 +-
 Kernel/Runtime/NKGui/src/NKGui/Core/NkGuiInput.h   | 21 +++++++++++++++++++++
 .../src/NKWindow/Platform/Win32/NkWin32Window.cpp  | 22 ++++++++++++++++++++++
 4 files changed, 45 insertions(+), 2 deletions(-)

Jugement sur 89883834 :
Dit-il ce qu'il fait ? Oui, le sujet et le corps nomment RelacherBoutons() dans NKGui et la garde dans NkWin32Window.cpp.
Dit-il pourquoi ? Oui : le titre decrit le bug (un bouton de souris dont le relachement s'est perdu restait coince et pouvait declencher un deplacement ou redimensionnement).
Porte-t-il un seul sujet ? Presque : la correction touche NKGui et NKWindow pour un meme symptome, mais il mele aussi deux mises a jour de pointeurs de sous-modules (NKEditorKit et NKCode) qui auraient pu faire un commit distinct.

Commit 2 : 554d3601 (2026-12-12)
Sortie brute :
commit 554d3601aa8aeb0d2b14d7819eae9061854b3637
Merge: e3c43da7 e7e09037
Author: LeTeguis <teuguiasederis@gmail.com>
Date:   Sat Dec 12 15:48:10 2026 +0100

    Branche de sortie 1.8.0 ramenée dans main : paquet macOS en dmg et son banc d'installation, Jenga 2.12.1 exigé, pointeur NKCode

 .github/scripts/empaqueter-mac.sh             | 215 +++++++++++++++++
 .github/scripts/essai-installation-mac.sh     | 330 ++++++++++++++++++++++++++
 .github/scripts/mac/Ouvrir NKCode sur Mac.txt |  49 ++++
 .github/workflows/build-remote.yml            |  79 +++++-
 .github/workflows/essai-installation-mac.yml  | 125 ++++++++++
 Applications/NKCode                           |   2 +-
 config/JENGA_VERSION                          |   2 +-
 7 files changed, 799 insertions(+), 3 deletions(-)

Jugement sur 554d3601 :
Dit-il ce qu'il fait ? Oui, c'est une fusion de branche de sortie (1.8.0) qui resume l'apport (paquet dmg macOS, banc d'installation, Jenga 2.12.1, pointeur NKCode).
Dit-il pourquoi ? Seulement implicitement (preparation de la sortie 1.8.0), sans corps detaille. La ligne de sujet fait 127 caracteres, ce qui depasse la limite usuelle et sera tronque dans les outils.
Porte-t-il un seul sujet ? Comme commit de fusion d'une branche de sortie, regrouper ces fichiers coherents autour de la release 1.8.0 macOS se defend, mais un sujet court suivi d'une ligne vide et d'un corps serait plus lisible.

Commit 3 : b15c9d52 (2026-12-11)
Sortie brute :
commit b15c9d52a016abef796d04f69dfbe106975dfd0f
Author: LeTeguis <teuguiasederis@gmail.com>
Date:   Fri Dec 11 08:56:05 2026 +0100

    Pointeur PV3DE : Bolt pret pour samedi

 Applications/PV3DE | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)

Jugement sur b15c9d52 :
Dit-il ce qu'il fait ? Tres peu : on sait que le pointeur du sous-module Applications/PV3DE avance, mais pas vers quel commit ni quelle fonctionnalite ou correction de Bolt entre dans le depot principal.
Dit-il pourquoi ? Non : "pret pour samedi" depend d'un contexte oral ou calendaire qui ne voudra plus rien dire six mois plus tard.
Porte-t-il un seul sujet ? Oui, un seul fichier (le pointeur Applications/PV3DE).

Reecriture du message le plus faible (b15c9d52) :

Met a jour le pointeur PV3DE pour integrer le banc Bolt de demonstration

Avance le sous-module Applications/PV3DE au commit incluant la fiche de
demonstration Bolt et ses corrections de reponses vides, afin que la
branche main embarque la version validee pour la presentation du 12 decembre.

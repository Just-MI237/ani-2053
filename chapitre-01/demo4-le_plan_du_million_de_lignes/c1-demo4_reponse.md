Le plan du million de lignes (depot Nkentseu)

Datation de la mesure
Commande : git log -1 --format="%h %ad" --date=short
Sortie brute : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Perimetre mesure
Comptage realise par script sur tous les fichiers sources et en-tetes C, C++ et Objective-C (.h, .hpp, .hh, .inl, .c, .cc, .cpp, .cxx, .m, .mm) presents dans le depot principal au commit 00ae3c56.
Total mesure : 1 735 873 lignes de code, 132 fichiers .jenga.
Precision honnete sur les sous-modules : .gitmodules declare plusieurs sous-modules avec update = none (Engine/NKEditorKit, Engine/Unkeny, Engine/Noge, Kernel/AI, Kernel/Blueprint, Kernel/Bare, Spark, Applications/UnkenyEditor, Applications/UnkenyPlayer, Applications/NKCode, etc.). Ces sous-modules ne sont pas recuperes dans le clone principal par defaut ; leurs repertoires sont vides a 00ae3c56 et ne sont pas inventes ici.

1. Les cinq couches principales (mesurees)

Couche 1 : Kernel/Foundation (150 022 lignes)
Socle sans dependance externe ni fenetrage : NKPlatform, NKCore, NKMemory, NKContainers, NKMath.

Couche 2 : Kernel/System (117 386 lignes)
Services systeme construits sur Foundation : NKThreading, NKLogger, NKTime, NKFileSystem, NKStream, NKReflection, NKSerialization, NKNetwork, NKConverse, NKMission.

Couche 3 : Kernel/Runtime (728 403 lignes)
Couche temps reel la plus volumineuse : NKRenderer, NKWindow, NKMedia, NKFont, NKRHI, NKEvent, NKCanvas, NKAnima, NKGui, NKImage, NKSL, NKVFX, NKECS, NKCamera.

Couche 4 : Externals (503 713 lignes)
Bibliotheques tierces embarquees ou liees au build : Externals/Libs (452 575 lignes) et Externals/Temp (51 138 lignes).

Couche 5 : Applications (195 430 lignes)
Programmes finaux et bancs de test consommant le noyau : Applications/Sandbox (69 593 lignes), NkRef, Gemcrush, NKDames, NKEchecs et les autres applications du depot.

Repertoires annexes inclus dans le total de 1 735 873 lignes : scripts (28 786), Sandbox (4 522), Integrations (3 273), Tools (1 607), Tutoriels3D (1 501), Docs (429), Resources (423), racine (378).
Verification de la somme : 150022 + 117386 + 728403 + 503713 + 195430 + 28786 + 4522 + 3273 + 1607 + 1501 + 429 + 423 + 378 = 1 735 873.

2. Les dix modules qui pesent le plus en lignes (mesures)

Classement global par repertoire de module :
1. Externals/Libs : 452 575 lignes
2. Kernel/Runtime/NKRenderer : 166 252 lignes
3. Kernel/Runtime/NKWindow : 103 922 lignes
4. Applications/Sandbox : 69 593 lignes
5. Kernel/Runtime/NKMedia : 68 028 lignes
6. Kernel/Foundation/NKContainers : 67 124 lignes
7. Kernel/Runtime/NKFont : 53 091 lignes
8. Externals/Temp : 51 138 lignes
9. Kernel/Runtime/NKRHI : 41 389 lignes
10. Kernel/Runtime/NKEvent : 34 877 lignes

Si l'on ne retient que les modules internes du moteur (hors Externals/Libs et Externals/Temp), les rangs 9 et 10 sont completes par :
- Kernel/Runtime/NKCanvas : 33 687 lignes
- Kernel/Runtime/NKAnima : 32 157 lignes
(Suivis de Kernel/Runtime/NKGui : 28 851 lignes et Kernel/Runtime/NKImage : 28 290 lignes.)

3. Fleches de dependance entre ces modules (tirees des fichiers de projet)

Source de verite : config/modules.jenga (table _REGISTRY, lignes 57 a 135) et les fichiers .jenga des modules. Comme l'indique config/modules.jenga ligne 220, la table _REGISTRY fait foi pour la fermeture transitive quand un .jenga de module diverge.

Fleches principales (A -> B signifie A depend de B) :

Applications/Sandbox (ContextSandbox.jenga, FontSandbox.jenga)
  -> NKCanvas, NKWindow, NKEvent, NKFont, NKImage, NKGlad (Externals/Libs), NKStream, NKFileSystem, NKTime, NKThreading, NKLogger, NKMath, NKContainers, NKMemory, NKCore, NKPlatform

Kernel/Runtime/NKRenderer (config/modules.jenga ligne 113)
  -> NKRHI, NKSL, NKWindow, NKEvent, NKImage, NKFont, NKAnima, NKSerialization, NKReflection, NKFileSystem, NKThreading, NKTime, NKMath, NKLogger, NKContainers, NKMemory, NKCore, NKPlatform

Kernel/Runtime/NKRHI (config/modules.jenga ligne 112)
  -> NKWindow, NKEvent, NKSL, NKFileSystem, NKMath, NKLogger, NKContainers, NKMemory, NKCore, NKPlatform

Kernel/Runtime/NKCanvas (config/modules.jenga ligne 109)
  -> NKWindow, NKEvent, NKFileSystem, NKMath, NKLogger, NKContainers, NKMemory, NKCore, NKPlatform

Kernel/Runtime/NKMedia (config/modules.jenga ligne 131 et NKMedia.jenga)
  -> NKImage, NKStream, NKFileSystem, NKThreading, NKLogger, NKMath, NKContainers, NKMemory, NKCore, NKPlatform
  (note : NKMedia.jenga liste aussi NKFont et NKTime dans son nkentseudependson)

Kernel/Runtime/NKFont (config/modules.jenga ligne 133)
  -> NKFileSystem, NKMath, NKLogger, NKContainers, NKMemory, NKCore, NKPlatform

Kernel/Runtime/NKWindow (config/modules.jenga ligne 108 et NKWindow.jenga)
  -> NKEvent, NKMath, NKLogger, NKContainers, NKMemory, NKCore, NKPlatform
  (note : NKWindow.jenga liste aussi NKTime, NKThreading, NKFileSystem)

Kernel/Runtime/NKEvent (config/modules.jenga ligne 107 et NKEvent.jenga)
  -> NKMath, NKLogger, NKContainers, NKMemory, NKCore, NKPlatform
  (note : NKEvent.jenga liste aussi NKTime, NKThreading)

Kernel/Foundation/NKContainers (config/modules.jenga ligne 62 et NKContainers.jenga)
  -> NKMemory, NKCore, NKPlatform

Sens general du graphe :
Applications -> Kernel/Runtime (NKRenderer -> NKRHI -> NKWindow -> NKEvent ; NKCanvas -> NKWindow ; NKMedia -> NKImage ; NKFont) -> Kernel/System (NKFileSystem, NKLogger, NKThreading, NKTime, NKStream) -> Kernel/Foundation (NKMath -> NKContainers -> NKMemory -> NKCore -> NKPlatform). Les dependances descendent des couches hautes vers les couches basses sans cycle entre couches.

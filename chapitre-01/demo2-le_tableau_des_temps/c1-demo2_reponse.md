Le tableau des temps de construction (Jenga 2.9.0 sur Nkentseu)

Datation de la mesure
Commande : git log -1 --format="%h %ad" --date=short
Sortie brute : 039421b1 2026-10-15
Version Jenga : 2.9.0
Systeme : Ubuntu 22.04.5 LTS sous WSL2 (Windows), Intel Core i7-1065G7

Perimetre mesure
Les cinq mesures sont effectuees dans un arbre de travail propre (/tmp/nk_d2, sans cache prealable) sur la cible complete --target NKTime --config Debug. Cette cible couvre une chaine de 7 modules statiques (104 fichiers .cpp au total) : NKPlatform (7), NKCore (6), NKMemory (14), NKContainers (43), NKThreading (12), NKLogger (14) et NKTime (8).
Precision honnete sur le choix de la cible : au commit 039421b1, une construction sans --target de tout le workspace s'arrete sous Linux sur Sandbox/System/NKLoggerSilence/src/main.cpp ligne 58 (appel a ::write sans #include <unistd.h>). Mesurer la chaine complete de 7 modules jusqu'a NKTime permet cinq mesures reproductibles et toutes en succes (code de sortie 0).

1. Tableau recapitulatif des cinq mesures

Cas | Commande / action | Fichiers .cpp compiles | Temps Jenga (Time) | Temps horloge (/usr/bin/time REAL)
1. Complete a froid | rm -rf Build .jenga puis jenga build --target NKTime --config Debug | 104 / 104 | 7.45s | 16.40 s
2. Complete a chaud | jenga build --target NKTime --config Debug (rien modifie) | 0 / 104 | 0.35s | 3.80 s
3. Un seul module a froid | suppression de NKPlatform puis jenga build --target NKPlatform --config Debug | 7 / 7 | 0.31s | 3.57 s
4. Modification d'un .cpp | touch Kernel/System/NKTime/src/NKTime/NkChrono.cpp puis build NKTime | 1 / 104 | 0.51s | 4.12 s
5. Modification d'un .h | touch Kernel/Foundation/NKCore/src/NKCore/NkTypes.h puis build NKTime | 96 / 104 | 6.01s | 9.70 s

2. Extraits bruts des sorties mesurees

Ordre de construction affiche par Jenga pour la cible NKTime :
Build Order (7 projects):
  1. NKPlatform [STATIC_LIB]
  2. NKCore [STATIC_LIB] (depends: NKPlatform)
  3. NKMemory [STATIC_LIB] (depends: NKCore, NKPlatform)
  4. NKContainers [STATIC_LIB] (depends: NKCore, NKMemory, NKPlatform)
  5. NKThreading [STATIC_LIB] (depends: NKContainers, NKCore, NKMemory, NKPlatform)
  6. NKLogger [STATIC_LIB] (depends: NKContainers, NKCore, NKMemory, NKPlatform, NKThreading)
  7. NKTime [STATIC_LIB] (depends: NKContainers, NKCore, NKLogger, NKMemory, NKPlatform, NKThreading)

Cas 1 (a froid, 104 fichiers compiles) :
NKPlatform : 7/7 (Time: 0.57s)
NKCore : 6/6 (Time: 0.35s)
NKMemory : 14/14 (Time: 0.86s)
NKContainers : 43/43 (Time: 3.54s)
NKThreading : 12/12 (Time: 0.65s)
NKLogger : 14/14 (Time: 1.01s)
NKTime : 8/8 (Time: 0.46s)
Projects Built: 7/7
Time: 7.45s
Status: SUCCESS
REAL=16.40 s
(L'ecart entre 7.45s et 16.40 s correspond au chargement initial du workspace Nkentseu.jenga et a la regeneration de compile_commands.json lors du premier lancement apres rm -rf Build .jenga.)

Cas 2 (a chaud, 0 fichier compile) :
Chaque projet affiche : All files up to date (0.01s, 0.01s, 0.02s, 0.12s, 0.03s, 0.10s, 0.05s).
Projects Built: 7/7
Time: 0.35s
Status: SUCCESS
REAL=3.80 s
(Les 3.45 s hors Jenga Time correspondent au cout fixe de chargement de Nkentseu.jenga en Python.)

Cas 3 (un seul module NKPlatform a froid, 7 fichiers compiles) :
Build Order (1 projects):
  1. NKPlatform [STATIC_LIB]
Found 7 source file(s)
[1/7] Compiled: NkArchDetect.cpp ... [7/7] Compiled: NkPlatformConfig.cpp
Projects Built: 1/1
Time: 0.31s
Status: SUCCESS
REAL=3.57 s

Cas 4 (modification d'un seul .cpp : NkChrono.cpp, 1 fichier compile) :
NKPlatform, NKCore, NKMemory, NKContainers, NKThreading, NKLogger : All files up to date.
NKTime : [8/8] Compiled: NkChrono.cpp (Time: 0.18s)
Projects Built: 7/7
Time: 0.51s
Status: SUCCESS
REAL=4.12 s

Cas 5 (modification d'un seul .h : NkTypes.h, 96 fichiers compiles sur 104) :
NKPlatform : 0/7 recompile (All files up to date, Time: 0.04s)
NKCore : 6/6 recompiles (Time: 0.56s)
NKMemory : 13/14 recompiles (Time: 0.68s ; seul NkGlobalOperators.cpp est epargne)
NKContainers : 43/43 recompiles (Time: 2.43s)
NKThreading : 12/12 recompiles (Time: 0.62s)
NKLogger : 14/14 recompiles (Time: 1.17s)
NKTime : 8/8 recompiles (Time: 0.50s)
Projects Built: 7/7
Time: 6.01s
Status: SUCCESS
REAL=9.70 s

3. Explication du cinquieme cas (modification d'un seul en-tete)

Modifier un seul fichier source (NkChrono.cpp) ne recompile qu'un fichier sur 104 et ne prend que 0.51s cote Jenga (0.16s de plus qu'un build a chaud). En revanche, modifier un seul en-tete de fondation (Kernel/Foundation/NKCore/src/NKCore/NkTypes.h) declenche la recompilation de 96 fichiers sur 104, soit 6.01s cote Jenga (81 pour cent du temps d'une construction complete a froid).

La cause tient au modele de compilation separee de C++ :
- Un fichier .cpp n'est jamais inclus par les autres unites de traduction. Le modifier n'invalide que son propre fichier objet (.o) et le re-archivage de sa bibliotheque (NKTime.a).
- Un fichier .h est copie textuellement par le preprocesseur dans chaque .cpp qui l'inclut, directement ou indirectement par une chaine de #include. Jenga suit les dependances d'en-tetes de chaque objet : des que la date de modification de NkTypes.h depasse celle des .o, toutes les unites de traduction qui dependent de NkTypes.h deviennent perimees et doivent etre recompilees.

Les 8 fichiers epargnes confirment exactement ce mecanisme :
- Les 7 fichiers de NKPlatform restent a jour (0/7, 0.04s) parce que NKPlatform est en dessous de NKCore dans le graphe (NKCore depend de NKPlatform, pas l'inverse) : aucun fichier de NKPlatform n'inclut NkTypes.h.
- Dans NKMemory, 13 fichiers sur 14 sont recompiles ; seul NkGlobalOperators.cpp n'est pas touche car il n'inclut pas NkTypes.h.
- Tous les modules en aval de NKCore (NKContainers, NKThreading, NKLogger, NKTime) consomment les types de base de NkTypes.h et sont recompiles integralement (43 + 12 + 14 + 8 = 77 fichiers a eux seuls).

Consequence directe pour l'architecture d'un moteur : un en-tete place bas dans la pile de dependances amplifie le cout de chaque edition sur presque tout le depot. Il faut garder les en-tetes de fondation stables et courts, isoler les details dans les .cpp, et remplacer les #include inutiles dans les .h par des declarations anticipees chaque fois que c'est possible.

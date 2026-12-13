Lecture du fichier de projet Kernel/System/NKTime/NKTime.jenga

Datation de la mesure
Commande : git log -1 --format="%h %ad" --date=short
Sortie brute : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Fichier lu en entier : Kernel/System/NKTime/NKTime.jenga (92 lignes).

1. Ce qu'il declare

- Ligne 22 : with project("NKTime"): declare le projet nomme NKTime.
- Lignes 29 a 31 : language("C++"), cppdialect("C++17"), location(".") fixent le langage, la norme C++17 et le repertoire du projet.
- Lignes 33 a 36 : files(["src/NKTime/**.cpp", "src/NKTime/**.h"]) recense tous les fichiers sources et en-tetes du module (NkChrono, NkDate, NkTime, NkTimeSpan, NkTimeZone, etc.).
- Lignes 38 et 39 : objdir("%{wks.location}/Build/Obj/%{cfg.buildcfg}-%{cfg.system}/%{prj.name}") et targetdir("%{wks.location}/Build/Lib/%{cfg.buildcfg}-%{cfg.system}") definissent les dossiers des fichiers objets et de la bibliotheque produite.
- Lignes 85 a 89 : with test(): declare les tests unitaires via testfiles(["tests/**.cpp"]) et exclut tests/bench_sleep.cpp avec excludefiles(["tests/bench_sleep.cpp"]) parce que ce banc de temps a son propre main() qui entre en conflit avec celui d'Unitest.

2. Ce qu'il filtre

Filtres de plateforme :
- Lignes 41 a 43 : system:Windows && options:windows-runtime=uwp redirige objdir et targetdir vers des dossiers suffixes -uwp.
- Lignes 45 a 50 : system:Windows && !options:windows-runtime=uwp && !system:XboxSeries && !system:XboxOne selectionne la chaine d'outils TC_WINDOWS et ajoute links(["winmm"]) pour timeBeginPeriod et timeEndPeriod.
- Lignes 51 et 52 : system:UWP || system:Windows && options:windows-runtime=uwp selectionne usetoolchain("xbox-clang").
- Lignes 53 et 54 : system:Linux ajoute links(["pthread"]).
- Lignes 55 et 56 : system:macOS selectionne usetoolchain("clang-native").
- Lignes 57 a 62 : system:Android desactive les en-tetes precompiles (pchheader(""), pchsource("")), selectionne usetoolchain("android-ndk") et lie log.
- Lignes 63 a 68 : system:HarmonyOS desactive aussi le PCH, selectionne usetoolchain("ohos-ndk") et lie hilog_ndk.z.
- Lignes 69 et 70 : system:Web selectionne usetoolchain("emscripten").
- Lignes 71 et 72 : system:XboxSeries || system:XboxOne selectionne usetoolchain("xbox-clang").

Filtres de configuration :
- Lignes 74 a 77 : config:Debug pose defines(["_DEBUG", "DEBUG"]), optimize("Off"), symbols(True).
- Lignes 78 a 81 : config:Release pose defines(["NDEBUG"]), optimize("Speed"), symbols(False).

Filtre de tests :
- Ligne 84 : n'active le bloc with test(): que sur Linux, macOS, Windows desktop (hors UWP et Xbox) et Web, en excluant Android et iOS.

3. Ce qu'il delegue

- Lignes 18 et 19 : from Jenga import * et from jengaconfig import * importent la DSL Jenga et les constantes globales du depot (comme TC_WINDOWS).
- Lignes 23 a 27 :
  nkentseudependson(
      ["NKContainers", "NKMemory", "NKLogger", "NKCore", "NKPlatform"],
      selfexport="NKTime",
      extra_includes=["src", "pch"],
  )
  Cet appel unique delegue a config/modules.jenga :
  - le type de cible du module (bibliotheque statique ou partagee) et sa macro d'export (NKENTSEU_TIME_STATIC_LIB),
  - la fermeture transitive des dependances (NKLogger entraine transitivement NKThreading, ajoute automatiquement aux dependson, includedirs et defines),
  - l'emission des macros *_STATIC_LIB pour toutes les dependances incluses,
  - la configuration du backend de fenetrage Linux (via _emit_linux_backend_defines).

4. Ou est-il decide que NKTime est une bibliotheque statique ?

Dans Kernel/System/NKTime/NKTime.jenga lui-meme, il n'y a aucun appel a kind(...) ni aucune mention de StaticLib. La decision est deleguee par la ligne 23 de NKTime.jenga (parametre selfexport="NKTime" passe a nkentseudependson) et tranchee aux lignes suivantes dans le depot et dans Jenga :

1. config/modules.jenga, ligne 42 :
   _GLOBAL_KIND = ProjectKind.STATIC_LIB
   C'est l'interrupteur unique qui fixe le type de toutes les bibliotheques du moteur en statique.

2. config/modules.jenga, lignes 441 et 442 (dans def nkentseudependson) :
   if is_lib:
       kindexport(_GLOBAL_KIND, _REGISTRY[selfkey]["export"])
   Comme selfexport="NKTime" est passe, is_lib est vrai. L'entree de NKTime dans _REGISTRY se trouve a la ligne 100 de config/modules.jenga ("NKTime" : _m("NKENTSEU_TIME", ...)), ce qui passe ProjectKind.STATIC_LIB et "NKENTSEU_TIME" a kindexport.

3. Jenga/Core/Api.py, lignes 1790 a 1798 (def kindexport) :
   ligne 1793 : kind(k)
   ligne 1797 : if k == ProjectKind.STATIC_LIB:
   ligne 1798 :     defines([f"{name}_STATIC_LIB"])
   C'est la que kind(ProjectKind.STATIC_LIB) est effectivement applique au projet courant NKTime et que la macro NKENTSEU_TIME_STATIC_LIB est definie.

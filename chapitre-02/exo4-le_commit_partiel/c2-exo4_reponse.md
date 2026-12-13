EXERCICE 4 : LE COMMIT PARTIEL

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Experience menee dans /tmp/s02_e4 sur le fichier calcul.cpp.
Apres le commit initial a5f2785, deux modifications sans rapport ont ete faites dans le meme fichier :
- en haut du fichier : correction du facteur multiplicatif dans doubler (x * 2 vers x * 3) ;
- en bas du fichier : changement du format du texte affiche dans main.

Selection interactive par git add -p calcul.cpp (reponse y pour le premier bloc, n pour le second) :

Sortie brute de git add -p calcul.cpp :
diff --git a/calcul.cpp b/calcul.cpp
index f436d5c..b192018 100644
--- a/calcul.cpp
+++ b/calcul.cpp
@@ -1,7 +1,8 @@
 #include <cstdio>
 
+// Sujet 1 : corriger la formule en triplant la valeur
 int doubler(int x) {
-    return x * 2;
+    return x * 3;
 }
 
 int ligne_separee_1() { return 1; }
(1/2) Stage this hunk [y,n,q,a,d,j,J,g,/,s,e,?]? @@ -14,6 +15,7 @@ int ligne_separee_7() { return 7; }
 int ligne_separee_8() { return 8; }
 
 int main() {
-    std::printf("resultat = %d\n", doubler(21));
+    // Sujet 2 : formater l'affichage en francais
+    std::printf("Valeur calculee : %d\n", doubler(21));
     return 0;
 }
(2/2) Stage this hunk [y,n,q,a,d,K,g,/,e,?]? 

Verification de l'index avant le premier commit (git diff --cached) :
diff --git a/calcul.cpp b/calcul.cpp
index f436d5c..2764d20 100644
--- a/calcul.cpp
+++ b/calcul.cpp
@@ -1,7 +1,8 @@
 #include <cstdio>
 
+// Sujet 1 : corriger la formule en triplant la valeur
 int doubler(int x) {
-    return x * 2;
+    return x * 3;
 }
 
 int ligne_separee_1() { return 1; }

Premier commit puis verification du reste dans le repertoire de travail (git diff) :
[main aa27158] Corrige le facteur multiplicatif dans doubler
 1 file changed, 2 insertions(+), 1 deletion(-)
diff --git a/calcul.cpp b/calcul.cpp
index 2764d20..b192018 100644
--- a/calcul.cpp
+++ b/calcul.cpp
@@ -15,6 +15,7 @@ int ligne_separee_7() { return 7; }
 int ligne_separee_8() { return 8; }
 
 int main() {
-    std::printf("resultat = %d\n", doubler(21));
+    // Sujet 2 : formater l'affichage en francais
+    std::printf("Valeur calculee : %d\n", doubler(21));
     return 0;
 }

Second commit puis verification de l'historique (git log -p -n 2) :
[main 8a0ff8a] Ameliore le message affiche par main
 1 file changed, 2 insertions(+), 1 deletion(-)
commit 8a0ff8a4adeff5af014f3af1eacd050f34d19cd1
Author: Etudiant <etudiant@example.com>
Date:   Sun Dec 13 22:51:15 2026 +0100

    Ameliore le message affiche par main

diff --git a/calcul.cpp b/calcul.cpp
index 2764d20..b192018 100644
--- a/calcul.cpp
+++ b/calcul.cpp
@@ -15,6 +15,7 @@ int ligne_separee_7() { return 7; }
 int ligne_separee_8() { return 8; }
 
 int main() {
-    std::printf("resultat = %d\n", doubler(21));
+    // Sujet 2 : formater l'affichage en francais
+    std::printf("Valeur calculee : %d\n", doubler(21));
     return 0;
 }

commit aa271586952b5f35e55ff0bf1b652c223d7bf527
Author: Etudiant <etudiant@example.com>
Date:   Sun Dec 13 22:51:15 2026 +0100

    Corrige le facteur multiplicatif dans doubler

diff --git a/calcul.cpp b/calcul.cpp
index f436d5c..2764d20 100644
--- a/calcul.cpp
+++ b/calcul.cpp
@@ -1,7 +1,8 @@
 #include <cstdio>
 
+// Sujet 1 : corriger la formule en triplant la valeur
 int doubler(int x) {
-    return x * 2;
+    return x * 3;
 }
 
 int ligne_separee_1() { return 1; }

Constat :
Chaque commit ne contient que son propre sujet : aa27158 ne modifie que doubler(), et 8a0ff8a ne modifie que l'affichage dans main(). On peut donc annuler l'un par git revert sans toucher a l'autre.

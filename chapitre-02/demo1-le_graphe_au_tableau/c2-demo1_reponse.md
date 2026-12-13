DEMONSTRATION 1 : LE GRAPHE AU TABLEAU

Environnement et datation :
Depot reel inspecte : Nkentseu au commit 00ae3c56 2026-12-12
git version 2.34.1
Version Jenga : 2.9.0

1. Dessin de memoire AVANT de lancer git log --graph

Avant de lancer la commande, d'apres ce que je croyais savoir des derniers jours du depot Nkentseu (ou main avance vite sur NKImage, NKGui, Unkeny et ou la branche de sortie 1.8.0 de NKCode a ete ramenee), j'imaginais un graphe beaucoup plus simple :
- un tronc principal main avec seulement 2 ou 3 commits recents entre la divergence et la fusion ;
- une petite branche de sortie 1.8.0 portant 2 commits (le paquet macOS et la version Jenga) ;
- une fusion 554d3601 tout au sommet, juste avant 00ae3c56.

Representation schematique de memoire (avant commande) :
main : [base] -> [commit A] -> [commit B] -> [fusion 1.8.0] -> [00ae3c56]
                                              ^
branche 1.8.0 : [base] -> [macOS 1] -> [macOS 2] ---+

2. Sortie brute de git log --graph --oneline --decorate -n 20 00ae3c56

* 00ae3c56 (HEAD, origin/main, origin/HEAD) NKImage : lecture complète du WebP, pertes et transparence comprises
* 49a3f717 Pointeurs : Unkeny et UnkenyEditor (ombres de texte du CSS, interligne), Labo (NKORA : écrans des thèmes et leurs juges)
* 89883834 Entree : un bouton de souris dont le relachement s'est perdu se relache
*   554d3601 Branche de sortie 1.8.0 ramenée dans main : paquet macOS en dmg et son banc d'installation, Jenga 2.12.1 exigé, pointeur NKCode
|\  
| * e7e09037 Paquet macOS : bytecode Python scellé d'avance, hdiutil réessayé ; le banc relance NKCode après usage
| * 831934b7 Essai macOS : pointeur NKCode sur la branche de sortie 1.8.0 (53d5fa4)
| * 115ea599 Banc d'installation macOS : « open » lancé en fond, la fenêtre de Gatekeeper le bloquait jusqu'à la limite du job
| * e8922bd3 Essai d'installation macOS : lancé aussi par le poussage de la branche essai-mac (paquet 1.7.2 par défaut)
| * 8e08fd59 NKCode macOS : une vraie application dans un dmg, et le banc d'installation
| * 1694070b NKCode 1.8.0 : branche de sortie, Jenga 2.12.1 exigé et pointeur NKCode (compilateur par défaut, notes)
* | e3c43da7 Pointeurs : Unkeny (9 tranches, styles partagés, dégradé arrondi), UnkenyPlayer (juge), Labo (NKORA, E02 en vrais widgets)
* | 0beef6d5 Kits 1.1.0 : la fenêtre noire corrigée (projection du 2D posée à chaque image), NKXR dans le kit R3D, LISEZMOI et exemples
* | 43e22656 Pointeurs : Unkeny (charte du mouvement), UnkenyPlayer (fenêtre du téléphone), Labo (NKORA, boutons et animations), NKCode (liste des compilateurs)
* | 3b3b5508 L'atelier de la cofondatrice s'appelle NKAgency (ex-NKMboa) : commentaire et pointeur NKEditorKit
* | 7083fa3d Pointeur UnkenyEditor : fichier de réponse pour les longues lignes de liens des scripts
* | bf939b23 Pointeurs Unkeny et Labo : NKORA APK 10, la partie dessinée par le code de l'ancien NKORA
* | bc1505b6 Pointeur NKCode : compilateur par défaut des réglages
* | 53e8abd1 Connexions IA élargies : OAuth standard, retour local, code à taper, serveurs locaux, MCP client, outils officiels ; pointeurs NKEditorKit, NKCode, UnkenyEditor
* | dd0ac71a NKCode : notes de version, bloc 1.7.3 marqué jamais publié (pointeur)
|/  
* 6786b5c5 NKCode 1.8.0 gelée (pointeur du sous-module)

3. Comparaison et ecarts entre la memoire et le graphe reel

Quatre erreurs concretes du dessin de memoire apparaissent immediatement :
1. Le point de divergence est beaucoup plus bas que prevu : la branche de sortie a diverge des le commit 6786b5c5 (NKCode 1.8.0 gelee), 18 commits sous HEAD.
2. Le nombre de commits en parallele est bien plus grand : pendant que la branche de sortie 1.8.0 accumulait 6 commits (1694070b, 8e08fd59, e8922bd3, 115ea599, 831934b7, e7e09037), la branche main a recu 9 commits independants (de dd0ac71a jusqu'a e3c43da7, dont les Kits 1.1.0 et les connexions IA).
3. Apres la fusion 554d3601, il n'y a pas qu'un seul commit jusqu'a HEAD mais trois commits (89883834, 49a3f717 et 00ae3c56).
4. La branche de sortie n'a pas ete un simple changement propre en deux temps : le graphe reel montre quatre iterations successives d'essais CI macOS (Gatekeeper qui bloquait open, hdiutil a reessayer, bytecode Python) qu'on oublie quand on ne regarde que le resultat final.

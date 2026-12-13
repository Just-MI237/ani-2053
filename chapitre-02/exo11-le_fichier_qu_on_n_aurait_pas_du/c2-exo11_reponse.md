EXERCICE 11 : LE FICHIER QU'ON N'AURAIT PAS DU

Environnement et datation :
git version 2.34.1
Depot moteur : 00ae3c56 2026-12-12
Version Jenga : 2.9.0

Protocole dans /tmp/s02_e11 :
Creation d'un fichier binaire aleatoire (incompressible) de exactement 10 Mio (10 485 760 octets) avec dd if=/dev/urandom of=gros_binaire.bin bs=1M count=10, validation dans un commit, retrait par git rm au commit suivant, puis nettoyage par git gc --prune=now. La taille de .git est mesuree par du -sb .git et du -sh .git apres chaque etape.

Sorties brutes :

1. Avant ajout du fichier de 10 Mio (commit initial 975f9dc) :
90195	.git
172K	.git

2. Generation et commit du fichier de 10 Mio :
10+0 records in
10+0 records out
10485760 bytes (10 MB, 10 MiB) copied, 0.0320857 s, 327 MB/s
[main 7b1a07a] Ajoute par erreur un binaire de 10 Mo
 1 file changed, 0 insertions(+), 0 deletions(-)
 create mode 100644 gros_binaire.bin
10592178	.git
11M	.git

3. Retrait au commit suivant (git rm gros_binaire.bin && git commit) :
rm 'gros_binaire.bin'
[main 4d33805] Retire gros_binaire.bin de l'arbre courant
 1 file changed, 0 insertions(+), 0 deletions(-)
 delete mode 100644 gros_binaire.bin
10596742	.git
11M	.git

4. Apres compaction par git gc --prune=now :
10570709	.git
11M	.git

Conclusion :
Avant l'erreur, .git pesait 90 195 octets (172 Ko sur disque). Apres le commit de gros_binaire.bin, il passe a 10 592 178 octets (11 Mio). Le retirer au commit suivant ne libere aucun octet : .git monte meme a 10 596 742 octets (+4 564 octets pour le nouvel arbre et le commit de suppression), et meme apres git gc --prune=now il reste a 10 570 709 octets (11 Mio).
Un commit git est immuable : tant que 7b1a07a appartient a l'historique, le blob de 10 Mio reste stocke dans .git et sera telecharge par chaque futur git clone. C'est la meme raison pour laquelle un secret (cle ou mot de passe) commite puis supprime au commit suivant reste lisible dans l'historique et doit imperativement etre revoque et change.

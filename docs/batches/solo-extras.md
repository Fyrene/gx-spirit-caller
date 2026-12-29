# Annexes solo EUR après le lot audio 7c5ea552a

## Académie

Depuis le premier retour au dortoir t764, génération 1 (SHA-256
c8cfbdae35fbe65aa0a684221c85056d5e75ad5f5170b07f57f02dde6803afc2),
les commandes ordinaires de title-run donnent les résultats suivants
sur Linux et Win64 sous Wine hors réseau.

| Parcours | Images par cible | Joué | Résolu | Lu | DP | Rechargements croisés |
|---|---:|---:|---:|---:|---:|---:|
| Annulation avant confirmation | 6700 | 0 | 0 | 0 | 513 | support inchangé |
| Défaite puzzle 2 | 11332 | 4 | 0 | 0 | 513 | 2 |
| Leçon puis sauvegarde | 9372 | 0 | 0 | 8 | 513 | 2 |
| Victoire puzzle 2 | 16932 | 4 | 4 | 0 | 663 | 2 |

Chaque reprise dure 1200 images dans un processus neuf. Les deux copies
de chaque génération sauvegardée passent les CRC. Chaque paire de fichiers
natifs est identique. Le parcours court de lecture de 6700 images passe
également sur les deux cibles.

Au tour 9, la Fusion en Surcharge produit le monstre 6734 face au 4007
(image 8484). Après la carte 5162, les positions sont inversées (9920).
Le combat fait passer les LP adverses de 1400 à 0 à 11549. La DS EUR
sous DeSmuME 2015 donne la même image de fin des LP, les deux masques à
4 à 12445, puis les modes 8, 4 et 6 à 13822, 15102 et 15438.
Le bit 2 de puzzlesSolved commande le cercle de la liste dans
ov010_puzzles.c. Contrôle du drapeau et du retour à la liste, sans
comparaison pixel par pixel du cercle.

Le support natif de victoire a pour SHA-256
c3d96e24acf09b5def7fcc9b75ecac1f93ce1b37df932f260eda491ee2c680ae.
Les deux ports rechargent aussi le support DS et retrouvent les deux
masques à 4 et les 663 DP. Les champs 0x1868 à 0x18c3 et le solde
concordent. Les 35 octets divergents sur 6924 sont dans les mêmes zones
que pour la défaite documentée dans native/pc/README.md (temps, carte,
raretés des paquets). La version de distribution Win64 en mode --play
reprend le support Linux de victoire, atteint la carte et ferme après
1692 images, 4 scènes, 0 écart de commandes, support inchangé.

Depuis le répertoire de test contenant direct et les ressources locales,
dans le même environnement Wine isolé du réseau que la campagne, utiliser
un dossier de sortie relatif neuf et le chemin des tests dans PYTHONPATH.

```sh
python3 -B -m solo_extras "$ROM" "$SAVE" extras
python3 -B -m solo_extras "$ROM" "$SAVE" extras --verify --oracle "$ORACLE"
```

Le contrôle optionnel lit victory.ds.bin issu du rejeu de victory.input
sur le support t764 par le cœur EUR. Aucun support ou contenu de jeu
n’est joint. Le vérificateur a été exécuté sur les journaux et entrées
de cette passe. Les tests ne modifient aucune règle du jeu.

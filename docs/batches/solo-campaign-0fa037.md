# Rencontres après migration sur 0fa037

La reprise de la sauvegarde du jour 3 (génération 4, p1195) avec les
27 600 entrées de p1216 a révélé une divergence à l’image 1 525 sur Linux.
Le script passait à 6 au lieu de 5. Les cinq duels manquaient et le solde
restait à 424 DP au lieu de 2 870. Le même parcours à 36f123785 reproduit
le journal et la sauvegarde archivés.

Dans le nouveau DuelistState, le bit de visite locale porte le nom
talkedHere. Le champ met à l’offset 0x0c appartient à l’historique.
Ov011_MeetPerson et StoryEvent_HandleMeeting utilisent maintenant le bit
local pour la lecture et la remise à zéro, comme les sources amont.
Le contrôle du champ garde son oracle binaire à l’offset 8, masque 0x100.

Linux et Win64 sous Wine isolé du réseau retrouvent le journal (hors CRLF)
et les 262 144 octets de la génération 5. Le contrôle review_story_fields
passe sur les deux cibles pour 256 motifs de sauvegarde et 95 duellistes.
Les résultats accélérés des combats de p1216 restent ceux du témoin.

## Finale et reprise

À la génération 128, les deux cibles ont divergé à l’image 18 462.
Le deuxième match se terminait à 3–0 après une seule manche, avec
192 438 DP en fin de parcours. L’ancien bloc de 12 octets à 0xb90 est
devenu gameNumber suivi de gamesWon[2]. Son initialisation ne couvrait
plus que le premier mot. Comme Duel_RunScene en amont, le port remet
les trois valeurs à zéro au début d’un match, sans toucher aux scores
entre deux manches.

Les deux seuls parcours avec traces de match, 74 et 128, ont été rejoués
après cette seconde correction. Les deux matchs de la finale se terminent
à 2–0, suivis des modes 34, 38, 1, 2 et 6. La sauvegarde contient le
drapeau de fin, le chapitre 45/1 et 193 376 DP. Son SHA-256 est
e560a105cd14c4b7895bbaeca99c44d722fa90099e50ec56315dc55e1a2772e6.

## Résultats de la campagne EUR

| Générations | Images par cible | Résultats accélérés | Linux | Win64 sous Wine hors réseau | Étape finale |
|---|---:|---:|---:|---:|---|
| 1–4 | 117 800 | 0 | 4/4 | 4/4 | 3/3 |
| 5–8 | 111 700 | 19 | 4/4 | 4/4 | 3/4 |
| 9–27 | 345 100 | 22 | 19/19 | 19/19 | 13/1 |
| 28–47 | 504 600 | 46 | 20/20 | 20/20 | 17/4 |
| 48–81 | 1 084 000 | 128 | 34/34 | 34/34 | 27/1 |
| 82–107 | 883 200 | 91 | 26/26 | 26/26 | 34/1 |
| 108–128 | 369 300 | 10 | 21/21 | 21/21 | 45/1 |
| Total | 3 415 700 | 316 | 128/128 | 128/128 | 45/1 |

Les entrées enregistrées sont rejouées par lots depuis les sauvegardes
précédentes archivées, avec contrôle de la continuité des générations.
La partie neuve comprend une défaite naturelle. Les deux copies et les
CRC sont valides. Les 14 octets différents dans le contenu décompressé
restent dans les champs d’identité temporaire et de CRC. La génération 2
part du témoin original t764. De 2 à 128, chaque image de sauvegarde
correspond aux 262 144 octets archivés. Le jour 3 inclut une victoire
naturelle. Ensuite, campaign-test accélère 316 résultats en mettant à zéro
les points de vie adverses. Les parcours sans accélération utilisent
title-run. Les journaux sont comparés après normalisation des fins de ligne.
Les générations 1, 5 et 128 ont aussi été rejouées sur Linux à 36f123785.
Ce rejeu sert de référence pour le journal de la partie neuve car t764
ne contient pas toutes les traces de calendrier.

Les quatre rechargements de la nuit suivant la génération 5 passent.
Après les crédits, chaque cible reprend la sauvegarde de l’autre sans la
modifier. Les captures des deux écrans sur 1 692 images sont identiques
entre cibles et à p2299. Sur 1 195 paires comparables au témoin DS,
1 193 correspondent exactement. Les différences aux images 1 000 et
1 078 existaient déjà. Le témoin window-keys de gx-duel.exe --play
reproduit p2395 avec quatre transitions et zéro écart de commande.

La reconstruction sans historique compile 3 520 fichiers C amont par cible,
dont 2 339 directement. Le binaire de distribution Win64 est identique
entre les deux répertoires de compilation. Seuls huit octets de l’identifiant
de débogage RSDS diffèrent dans campaign-test.exe. Les cinq témoins solo
liés aux objets reconstruits passent sur les deux cibles. Les 28 écarts
ouverts gardent leur statut.

Ces mesures concernent les parcours enregistrés. Elles ne couvrent ni
Windows physique, ni tous les effets de cartes, ni la fidélité visuelle globale.

# Fin de partie EUR sur état préparé

Ce rapport conserve les mesures avant la [correction de publication du curseur](solo-pairs.md). La [matrice](solo-coverage.csv) compte désormais **23/23 modes confrontés**, dont deux uniquement sur état préparé. Le chemin naturel depuis le dernier combat reste ouvert. Le mode 34 comprend le défilement des noms et un mini-jeu de paires sur l’écran tactile. Une sélection a été observée, sans parcours complet du mini-jeu.

## Origine et protocole

Aucune sauvegarde DS authentifiée juste avant le dernier combat dans les traces de progression et de fin disponibles. Le départ g127 de la génération g128 (fabcd0e41794908e1eee6c90f4f0fd1c0039bd7a936e38b55822433ab44d2b07) appartient à la chaîne assistée et précède encore quatre manches. Le support Clear postérieur ne donne plus accès à l’écriture finale.

Le témoin utilise une copie de g021, SHA-256 de029e0c6befa3e3a5433fe4aacc8267c2ffe0e66f9670d20de9c7afe4f238e0. À la fin du compteur 1600 dans les recettes, le banc seul prépare sur les deux moteurs la pile de retour en mémoire vive. Trois entrées de modes 4, 8 et 34, autres champs à zéro, profondeur trois. La sortie ordinaire des recettes consomme 34, puis Scene_Run dispose des deux retours exigés en fin de générique. Aucun changement de fichier source de sauvegarde, de résultat de duel, d’indicateur Clear ou de routine de jeu. Aucun branchement de test en production.

Entrées de m16 jusqu’à 1687 inclus puis de g128 de 26323 à 34749 inclus, SHA-256 du fichier de boutons 2aeb6372d75659fc7d61175182ba52104e216229185176298a884f30459fb0a1. Même oracle, mêmes critères et deux écrans RGB555 que dans [l’audit initial](solo-coverage.md). Quatre sondes de fin 8393, 8500, 8900 et 9200 contrôlent aussi les données de sprites. Les 99 relevés communs de progression du générique et du jeu de paires concordent, notamment l’état, les temporisateurs, la première carte, la première tuile et le nombre de choix. Les données graphiques ne servent jamais à choisir les compteurs.

|Mode et compteurs|Avant|Après|Haut exact|Bas exact|Exclus|
|---|---:|---:|---:|---:|---|
|34, 1688–9275|6660/7560|7535/7560|7553|7541|14 absents et 14 répétés|
|38, 9276–9459|180/180|180/180|180|180|4 répétés|
|1, 9460–9946|485/485|485/485|485|485|1 répété et 1 scène incompatible|
|2, 9947–10114|165/165|165/165|165|165|3 répétés|

Sur 7545 voisinages admis du générique, 7521 changements de paire sur EUR, 7519 sur PC et quatre désaccords. Sur les 175 voisinages de l’écriture finale, trois changements sur chaque moteur, aux mêmes compteurs. Les contrôles du logo puis du titre donnent 64 puis 73 changements sans désaccord. La sauvegarde produite est identique entre PC avant et après correction sur les deux cibles, SHA-256 36d92fe7cb69de030e83d5b5641dded2c37989a88c6f4c4ba56854a97b035233. Le contrôle visuel du mode 38 ne démontre pas l’identité de chaque octet avec le support DS.

## Défaut commun de sprites

Le script gStaffRollPairGameTheEndSpriteCommands démarre une animation en fin de défilement. Le premier compteur EUR 8390 est répété, 8391 absent. L’écart persiste ensuite pendant des centaines de présentations malgré la concordance des états. Les matrices des 714 sommets de la liste EUR 8392 consommée pour le LCD 8394 coïncident avec la liste PC présentée à 8394. Même constat pour EUR 9198 et LCD 9200.

* Ov021_InitScreens attribue F et G au fond, B aux objets et A et D aux textures. Le port réutilisait la mémoire des objets pour F et G et supprimait toute la couche OBJ. Quand une banque A ou B est effectivement mappée à l’origine OBJ, la vue du fond reçoit maintenant ses 32 Kio distincts, remis à zéro au nettoyage LCDC. Le cas A+B textures garde sa commutation F+G. Isolément, cette correction modifiait 30 présentations sans rendre une paire exacte.
* Script_LoadAnimatedSprite appelle SpriteSet_Load puis NNS_G2dLoadImage1DMapping en C original. Le port copiait les tuiles en gardant la granularité précédente de 128 octets. L’emploi du chargeur commun pc_load_obj_image rétablit les 32 octets indiqués dans le NCGR. À 8393, OAM e8b547dd et palette 1d4b80b2 concordaient déjà. L’empreinte des 16 premiers Kio OBJ passe de 0cc71fce à fa028fae, DISPCNT de 00211918 à 00011918. Ces deux valeurs finales concordent avec EUR. Les quatre sondes confirment les empreintes des attributs, des tuiles, de la palette et des réglages de mélange.

Au total 878 présentations changent, dont une sans compteur EUR unique. Sur 8391–9275, 7 → 882 paires exactes sur 884. Les 875 gains ne coûtent aucune paire exacte. 8392 et 8393 restent différents à la reprise après la double présentation. Sur les 23 écarts antérieurs du générique, 18 reprennent les lignes de la présentation PC précédente. L’attribution détaillée reste ouverte pour 1698, 1699, 1756, 1832 et 1862. Aucun décalage, seuil ou délai ajouté.

## Retours et sondage du rasteriseur

Le numéro du moteur 2D et la position physique du LCD ne coïncident pas toujours. Les champs d’attribution de la première passe sont des indices. Les sondes vérifient ici le routage effectif et reproduisent les deux empreintes initiales de chaque témoin.

* Retours 6457 et 6474 du trajet et 2077 du vestiaire, moteur secondaire vers l’écran supérieur. Les empreintes de mélange et des tuiles BG0 changent aux lignes 82, 96 et 82. Les 20 838, 24 498 et 20 960 pixels divergents s’arrêtent exactement aux lignes 81, 95 et 81. Le port publie une image entière.
* Au titre 21668, le moteur principal sert le haut. Les deux passages de 21667 ont des registres BG différents, 52aefe3b puis afd2ec33, à contenu, OAM, palette et mélange constants. Le second état demeure à 21668 et 21669. Le PC atteint le même état stable à 21669. La paire initiale reste comptée divergente au compteur 21668.

Le [sondage](solo-ending-samples.csv) classe les changements du précédent lot par phase. 111/136 compteurs de duel et 861/882 de puzzle sont appariables. Dans chaque phase, choix de l’élément d’indice entier n/2 parmi les admissibles triés avant lecture des couleurs. Les deux versions PC ont les mêmes journaux et reproduisent leurs empreintes respectives. Les états EUR correspondent aux archives et les anciens nombres de pixels divergents sont retrouvés. Sur les dix témoins, 33 pixels PC modifiés, cinq rétablis, aucun perdu et 28 encore différents. Aucune extrapolation aux 962 autres compteurs appariables ni aux 46 non appariables. La concordance des commandes de jeu ne prouve pas l’identité de chaque pose matérielle.

## Régression

Mires sans ROM pour les banques, l’OAM atomique, la résidence et la grille. Contrôle séparé du chargement animé sur une ressource locale du titre. Le binaire de tests de ressources appelle aussi la mire d’orientation déjà présente, ce qui résout sa compilation avec avertissements bloquants. Seul le contrôle des cellules a été exécuté dans cette famille.

Linux et Win64 Wine hors réseau, 39 329 paires natives concordantes, journaux et sauvegardes identiques. Les cinq témoins hors fin restent inchangés sur chaque compteur, soit catalogue 2088, boutique 7078, éditeur 1948, duel 5050 et puzzle 13050. Scores conservés de 666/677, 829/833 et 718/741. Les 899 transitions et 62 étapes restent couvertes par le préfixe de duel. Les 89 supplémentaires à 5110–5199 restent une preuve antérieure, sans nouvelle sonde. Lancement silencieux gx-duel.exe --play avec reprise, 1692 images, quatre scènes, zéro discordance et sauvegarde inchangée. Windows physique et DPI restent à vérifier.

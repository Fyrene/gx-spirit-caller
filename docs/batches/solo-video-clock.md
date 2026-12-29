# Publication graphique native du solo EUR

Référence de retour 31a69a65a. Un seul commit local à inverser pour revenir au comportement antérieur. Aucune modification du C de jeu, des entrées ou des sauvegardes sources.

## Ce que les traces établissent

DeSmuME 2015 SoftRasterizer af397ff3d1f208c27f3922cc8f2b8e08884ba893. Les empreintes des deux écrans de la sonde OAM concordent avec les observations antérieures sur la fenêtre commune. Les entrées 29 et 30 viennent de Ov002_DrawPhaseAndMatchStatus. Le choix de tuile suit le tick divisé par 16 modulo 4 et les positions suivent phaseScale. Les deux moteurs choisissent les mêmes attributs aux deux changements suivants.

|Compteur logique|Choix du jeu|Ligne DRAW puis écriture OAM EUR|LCD suivant, écarts haut avant → après|
|---|---|---|---|
|4188|tick 918, positions 73/167 → 70/170|0 puis 73|4189, 3 081 → 2 558|
|4198|tick 928, tuile 380 → 388|2 puis 75|4199, 3 218 → 3 110|

Les lignes 16 à 24 sont déjà lues quand les attributs changent. Le port composait avec les nouvelles valeurs. DRAW désigne l'entrée de la fonction de dessin. La sonde ne date pas la première commande GX à l'instruction près. Le choix de l'animation est correct. Sur 107 points du bandeau, les empreintes concordent à 57/66 compteurs au lieu de 47/66, sans perte. À 4200, 3 123 pixels du haut divergent toujours. À 4211 deux interruptions encadrent le travail, puis deux mises à jour produisent directement 76/164 à 4213, ligne 126. Le PC conserve une position intermédiaire. Les points concordent à 4213 et 4215, divergent à 4214.

## Contrat et limite

Le gel intégral des attributs au VBlank a perdu 943 paires exactes sur le premier extrait brut. Prototype écarté. La règle retenue associe à une liste 3D non vide encore affichée les 1 024 octets d'attributs principaux disponibles au début de la soumission suivante. Les écritures du jeu restent immédiates. Sprites et fenêtres OBJ utilisent la même vue. Le second moteur, les dessins 2D seuls et les listes remplacées lisent les attributs courants. Le VBlank et la libération invalident la vue. Cette approximation à l'échelle d'une liste ne reproduit pas les changements en cours de balayage.

Dans vblank.c, la présentation prépare les deux LCD et leur routage. Le VBlank compte l'interruption, avance l'horloge, valide la liste et publie la paire avant les callbacks audio et vidéo. L'attente consomme une seule fois les interruptions cumulées, actualise le temps de jeu, puis ouvre la phase de transferts après déplacement des textures résidentes. Les mises à jour de rattrapage du duel conservent leurs lectures d'entrée et leur limite de quatre, sans créer de VBlank ou de fenêtre de transfert.

Main_RunLoop admet les transferts aux lignes 191–207 sauf vidage forcé. La saturation native existante de 32 Kio de copies reste une approximation inchangée. Les 17 demandes antérieures conservent leur ordre. À 3272, quatre transferts EUR finissent ligne 211 et les cinq suivants démarrent à 3277. Le PC en admet six puis trois à 3273. À 3704 deux blocs de 16 Kio finissent ligne 215, la suite commence à 3708 contre 3705 sur PC. Ni le volume ni la disponibilité ne donnent la durée du travail de premier plan entre deux passages. Aucun délai ajouté et aucun calendrier EUR importé. Le prochain signal utile serait la ligne effective d'application de l'OAM par rapport aux lignes des sprites mobiles du puzzle, notamment autour de 8996. Sans prédicteur portable de cette ligne, le gain ne peut être garanti sur toutes les animations.

## Contrôles au même compteur

RGB555, 49 152 pixels par écran, comparaison en mémoire, GX_LCD_HASH. Les empreintes Linux et Win64 Wine hors réseau concordent sur 35 456 compteurs par cible. Les journaux du jeu et sauvegardes finales sont identiques à la référence par cible.

|Parcours|Comparables EUR|Paires exactes avant et après|Améliorées|Dégradées|Variation pixels divergents haut|
|---|---:|---:|---:|---:|---:|
|Duel naturel et accès|4 377/5 050|2 751|262|38|−96 420|
|Puzzle et accès|12 313/13 050|6 192|240|231|+40 572|

Aucune perte ni création de paire exacte. Une seule paire exacte dans chacun des deux sous-ensembles de duel. Aucun changement inférieur comparable. Exclusions cumulées de 1 188 absences, 216 répétitions, 5 scènes et une entrée différentes. Sur les 50 détériorations antérieures du duel, 11 améliorations et 39 inchangées. Plus fortes hausses à 4469 (+4 761, duel) et 8996 (+2 808, puzzle). Victoire à 12042/12043 inchangée.

Les empreintes avant/après des 7 078 compteurs boutique, 1 948 éditeur, 1 580 courrier et 6 750 leçon sont identiques. Contrôle de stabilité sans nouvelle attribution d'exactitude EUR. visual-units et review-blank passent sur les deux cibles. gx-duel.exe --play sous Wine termine la reprise Clear en 1 692 images, quatre scènes, zéro désaccord d'entrée, sauvegarde inchangée. Windows physique non testé.

Le CSV principal contient des sous-ensembles qui se recouvrent. Le fichier delta liste les compteurs comparables modifiés. Le fichier hud donne les 15 premiers chiffres hexadécimaux du SHA-256 des 107 échantillons RGB555 little-endian. Les lignes repeat et missing sont exclues.

Empreintes SHA-256 des exécutables de contrôle

- Linux flux fstream 6f4bfe07ae7e24176691830335bbde7bc419ab39ad2f51a34bcb34df3b958c1e
- Linux newrun 6273768c35250bfa086b2f870bf4f225696f59ff0c1f6dca13833a16b9e3c0a6
- Win64 title-run.exe 1a10f7b3376da7112f28fb56057bb7336c895c95555ba589a546d40c924e5718
- Win64 gx-duel.exe ea0568c97c187ea413690b1083450ef3def86077daf24992b0608678078cc8d2

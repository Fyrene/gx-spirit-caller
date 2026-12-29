# Publication après une liste 3D vide

Base 28c4f095d. Les observations portent sur le même parcours et les mêmes entrées que solo-shop-prefix.md. Le compteur LCD est celui de la paire observée. Le port expose cette paire avant de composer la suivante. Aucun réalignement des compteurs.

| LCD | Haut avant | Haut après | Bas avant et après | Conclusion |
|---|---:|---:|---:|---|
| 6245 | 1 302 | 1 302 | 5 376 | Fin de chargement, attribution partielle |
| 6246 | 37 878 | 0 | 0 | Publication 3D corrigée |
| 6360 | 48 133 | 48 133 | 5 052 | Ancienne géométrie et bascule 2D pendant le balayage |
| 6709 | 0 | 0 | 384 | Palette secondaire modifiée pendant le balayage |
| 6991 | 46 000 | 0 | 1 632 | Publication 3D corrigée, bascule 2D restante |

## Observations

Le module local DeSmuME 2015 af397ff3d1f208c27f3922cc8f2b8e08884ba893 relève les sélections et rendus 3D, puis les registres des moteurs 2D avant lecture des lignes. Les empreintes de palette, d'OAM, des blocs initiaux de cartes et de tuiles complètent ces relevés. Elles échantillonnent les données sources, sans prétendre isoler tous les pixels de chaque plan. Les écrans DS des cinq témoins restent identiques en SHA-256 à la mesure précédente. La sonde Linux reproduit les 6 995 paires du préfixe initial. Mode 24 et étape 1 concordent aux cinq repères. Les lignes sont numérotées à partir de zéro.

À 6245 la soumission arrive ligne 257. Le rendu ligne 262 utilise toujours la liste vide 6244. À la sortie de l'ouverture, l'oracle rend la liste vide 6989 après sa sélection au VBlank, puis reçoit la nouvelle liste à 6990 ligne 93 sans nouveau rendu à ce compteur. Dans les deux cas, le PC publiait cinq lots trop tôt. Une liste vide déjà retenue ne consulte ni texture ni palette. Elle peut donc rester visible jusqu'au VBlank même si les banques viennent d'être remplacées. Le changement de deux listes non vides et le passage d'une liste non vide à une liste vide gardent les règles précédentes. Aucun historique de VRAM ajouté.

À 6360, le rendu de la liste 6358 précède la soumission vide 6359 ligne 61. Le moteur principal passe de 40210f18 à 40210918 ligne 50. Le moteur secondaire change de fenêtre et de mélange ligne 49, de palette ligne 56 et d'OAM ligne 59. Les empreintes PC correspondent à l'état final dès le début. Les lignes inférieures 59 à 191 concordent. La géométrie précédente et les plans évoluent à des instants distincts. Étendre le report à toute suppression de liste avait déjà fait perdre la paire 6990.

À 6991, le secondaire change de plans ligne 79, de palette ligne 82 et d'OAM ligne 86. Seules les lignes 0 à 1 et 4 à 20 divergent. À 6709, l'empreinte de palette secondaire passe de 29e07be3 à 706115db ligne 142, alors que le PC utilise déjà la seconde. Les lignes différentes, 67 à 112, correspondent à l'état précédent. Les empreintes des cartes, des blocs de tuiles, de l'OAM et des registres suivis restent stables. À 6245 les lignes 6 à 18 en haut et 0 à 20 en bas diffèrent après neuf observations du compteur 6244. Les sondes ne suffisent pas à attribuer tous ces pixels à une écriture particulière.

Le port compose l'écran avec un état unique après la mise à jour. Les appels observés ne fournissent pas la ligne matérielle à laquelle chaque écriture atteint le balayage. Aucun défaut général de calcul de mélange n'est établi. Les numéros de ligne observés ne servent pas à piloter le port.

## Vérification

Le test unitaire de retrait puis de nouvelle soumission échoue sur la base et passe avec la correction. Les builds de diagnostic Linux et Win64 utilisent GX_LCD_HASH. Seules les empreintes des deux écrans supérieurs à 6246 et 6991 changent parmi 15 656 paires. Elles correspondent maintenant à l'oracle au même compteur. Les autres nombres de pixels proviennent des mesures précédentes dont les empreintes sont inchangées. Boutique, 815 à 816 paires exactes sur 833 et 134 042 à 50 164 écarts en haut, 12 444 en bas. Total, 4 416 à 4 417 sur 6 083. Aucune perte, y compris 1201 et 6990.

Les 5 050 paires du parcours duel restent identiques. Les 48 détériorations de solo-shop-prefix-duel.csv et celles à 3831 et 3896 restent ouvertes. Les sauvegardes et journaux des quatre parcours restent identiques à la base sur chaque cible. Les empreintes Linux et Win64 sous Wine hors réseau concordent. Windows physique et le reste du jeu ne sont pas couverts.

Le lancement fenêtré gx-duel.exe --play sous Wine hors réseau, audio désactivé, se termine normalement après 1 692 images et quatre scènes, sans désaccord signalé et avec sauvegarde inchangée.

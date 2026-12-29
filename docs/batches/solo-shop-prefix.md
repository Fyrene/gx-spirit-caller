# Publication de listes 3D qui changent de longueur

Base acc240895. Même convention de mesure que solo-shop-swap.md. Le test émet l'écran déjà visible avant de composer le suivant. Les compteurs de soumission et ceux du LCD sont donc distingués ci-dessous. Toutes les comparaisons EUR/PC utilisent le même compteur LCD.

## Les 21 paires de boutique initialement différentes

| Famille observée | Compteurs LCD | Résultat |
|---|---|---|
| Ajout ou retrait en fin de liste | 6710, 6730, 6779 | 2 056, 2 045 et 44 577 pixels corrigés en haut, deux écrans exacts |
| Changement de liste vide ou remplacement, avec changements de plans ou de ressources dans la fenêtre | 6245, 6246, 6360, 6991 | Inchangés, respectivement 1 302/5 376, 37 878/0, 48 133/5 052 et 46 000/1 632 en haut/bas |
| Écran inférieur seul | 6709 | 384 pixels inchangés |
| Petits résidus supérieurs sans attribution certaine | 6422, 6423, 6526, 6529, 6576, 6582, 6583, 6629, 6630, 6632, 6634, 6675, 6676 | De 1 à 166 pixels par compteur |

## Preuve et portée

Sonde locale sur DeSmuME 2015 af397ff3d1f208c27f3922cc8f2b8e08884ba893. Empreintes FNV-1a 32 bits des deux banques texture de 128 Kio et des quatre blocs palette de 16 Kio du domaine PC, à la soumission, à la sélection VBlank et au rendu. Ces empreintes repèrent les changements de contenu sans identifier les réécritures strictement identiques. Les écrans finaux sont vérifiés en SHA-256 et par comparaison RGB555 avec le module installé sans sonde.

À 6777 puis 6778 les empreintes des deux banques et du premier bloc palette passent de 99e9851a/a5d9dd5e/49833edc à 6ad020c5/d8fc6f81/0a94634e sur les deux moteurs. La première liaison reste 56432800/a20. À 6778 l'oracle rend ligne 262 la liste 6777 avec le contenu actualisé, puis reçoit la soumission 6778 ligne 53 et la retient ligne 192. Le PC utilisait déjà les 16 lots à la place des 10 précédents. À 6709 la soumission intervient ligne 227 avant le rendu ligne 262, qui utilise encore la liste 6708 avec les banques actualisées. À 6729 le retrait du onzième lot se produit sans changement des six empreintes. Dans les deux cas, la sélection de la liste complète précédente rétablit l'image exacte au LCD suivant.

Le port conserve ses deux espaces de commandes. Si la liste la plus courte est non vide et constitue un préfixe complet de l'autre par commandes, limites de lots et liaisons texture/palette, la publication attend le VBlank. La mémoire texture reste celle du rendu. Aucun historique de VRAM ni compteur de génération supplémentaire n'est justifié ici. Ce critère reste conservateur en cas de remplacement. À 1200 dans l'éditeur et 6989 dans la boutique, l'oracle rend deux fois au même compteur logique. À 1201 et 6990 les banques ont changé, sans nouvel événement de rendu observé à ces compteurs. La conservation systématique de toutes les listes perdait ces deux paires dans le prototype précédent. Elles restent exactes.

## Contrôles

Le test unitaire d'ajout puis de retrait échoue sur la base et passe après correction. Les empreintes Linux et Win64 sous Wine hors réseau concordent sur 15 656 compteurs. Les sauvegardes et journaux de chaque cible sont identiques à ceux de la base. Sur 6 083 paires comparables, 4 416 sont exactes contre 4 413, aucune perdue. Les cinq répétitions en boutique restent exclues.

Les 48 paires du duel recensées précédemment restent identiques à acc240895, soit 6 595 pixels de plus que d50a3b23e sur ce sous-ensemble. Aux deux plus fortes détériorations, 4542 et 4739, les six empreintes concordent entre moteurs et restent stables autour de chaque point. Les listes PC de 45 lots ont déjà la même longueur et les mêmes commandes. Ces observations ne démontrent pas un défaut de génération de texture. Sur les autres paires du duel, les compteurs 3722, 3854, 3919 et 4484 gagnent 153, 1 177, 1 349 et 7 pixels. Les compteurs 3831 et 3896, déjà différents, perdent 863 et 816 pixels. Le gain net du duel est de 1 007 pixels. Ces deux détériorations restent ouvertes. Aucun ajustement par scène. Windows physique et l'ensemble du jeu restent hors de cette mesure.

Le lancement fenêtré gx-duel.exe --play sous Wine hors réseau, audio désactivé, se termine normalement après 1 692 images et quatre scènes, sans désaccord signalé et avec sauvegarde inchangée.

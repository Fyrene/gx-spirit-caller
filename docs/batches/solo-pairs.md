# Fin de l’audit visuel du solo EUR depuis 9b29daf63

La [matrice](solo-coverage.csv) couvre 23 modes sur 23, dont le générique et l’écriture finale uniquement sur [état préparé](solo-ending.md). Le décompte porte sur des familles d’écrans. Il ne garantit ni chaque animation ni une fin de campagne naturelle.

## Cinq compteurs du générique

Les commandes et journaux du témoin précédent fixent les événements. Contrôle du compteur logique, des touches, de l’état du mini-jeu, des matrices, des sommets et des ressources. Les deux empreintes LCD de l’oracle instrumenté concordent avec celles de l’oracle de référence aux cinq compteurs. Seul l’écran inférieur diverge. Les identifiants de soumission sont ceux de la liste consommée avant composition. Aucune réassociation selon les couleurs.

|LCD|Observation initiale|Décision|
|---|---|---|
|1698|49 152 pixels. Le compteur EUR 1694 apparaît trois fois, 1695 et 1696 sont absents. La dernière soumission rendue est 1694. La soumission 1697 arrive ligne 13 après le début du rendu. Le PC présente déjà 642 sommets.|Transition de chargement conservée. Le bas EUR est noir. Dans la sonde, retirer la géométrie seule reproduit cette empreinte, changer les ressources seules ne la reproduit pas.|
|1699|380 pixels. La soumission EUR 1697 et le PC ont les mêmes 650 sommets et les mêmes empreintes de projection, vue, positions, coordonnées projetées, textures liées, palettes liées et attributs. Les octets disponibles divergent.|Différence de progression des transferts, confirmée par le contrôle de ressources ci-dessous.|
|1756|5 205 pixels. Le curseur apparaît. EUR consomme 1754 avec 714 sommets, le PC utilise déjà les 718 de 1755.|Corrigé, deux LCD exacts.|
|1832|7 422 pixels. Le curseur disparaît après la sélection. EUR consomme 1830 avec 718 sommets, le PC utilise les 714 de 1831.|Corrigé, deux LCD exacts.|
|1862|8 227 pixels. Retour du curseur après la première carte. EUR consomme 1860 avec 714 sommets, le PC utilise les 718 de 1861.|Corrigé, deux LCD exacts.|

À 1699 le plan BG3, les palettes 2D, le mélange, la luminosité et les attributs OBJ concordent. Les deux banques de textures EUR à la lecture ont les empreintes e148241a et 8b03319b. Les banques PC donnent b83fa19c et 645ddc9d. Cette dernière paire apparaît aussi côté EUR au rendu 1701. Les quatre banques de palette et les deux banques de texture EUR recherchées sont déjà présentes ensemble dans l’état PC 1696. En mémoire, dans un calcul séparé à géométrie fixe, conserver cet état PC pour les textures seules, les palettes seules ou les deux redonne dans les trois cas le SHA-256 EUR 99f805a162b349471d464ea8aa7761e992db1a77ece7bd32936a36de6fece0c3. Les 1701 présentations réelles restent inchangées durant la sonde. Aucun historique de banque ni retard ajouté au jeu.

## Publication et non-régression

Lors de chaque changement de visibilité, un lot sans liaison initiale de texture ni de palette apparaît ou disparaît en tête. Les 23 lots suivants conservent leurs longueurs et leurs liaisons. Même génération de ressources, mêmes banques et même nombre d’écritures. L’ancien test se limitait à la première liaison et publiait prématurément la liste suivante. Le rendu suivant réutilisait cette même liste.

La règle ajoutée dans native/pc/geometry_buffer.c permet de garder la liste publiée lorsque seul un préfixe sans liaison initiale précède une suite entièrement concordante, sans écriture de texture entre-temps. Les protections de réinitialisation, de banques et de publication atomique restent actives. La mire de native/tests/visual_units.c échoue avant correction, puis valide ajout, retrait et remplacement effectif de la dernière liaison. Aucun compteur de jeu ou identifiant de scène dans la règle.

Sur le générique original préparé, 7535 → **7538/7560**, 7553 hauts et 7544 bas exacts. Trois gains, 20 854 pixels rétablis, aucune paire exacte perdue. Seul autre changement au compteur 8391, absent côté EUR et exclu. Sur 7545 voisinages, une seule divergence de changement de paire contre quatre auparavant. Les 875 gains précédents sont conservés. Restent 22 paires divergentes, dont les deux chargements ci-dessus, les 18 transitions déjà classées et les deux présentations 8392 et 8393. L’écriture reste à 180/180 et le retour logo puis titre à 650/650.

## Manche supplémentaire

Les boutons reprennent le préfixe original jusqu’à 1863 puis suivent une suite déterminée à partir de la donne observée. La pile de retour préparée reste la seule intervention d’accès. Aucun choix, tirage, score ou résultat injecté. Les positions sont numérotées de 0 à 9 par ligne. Après la première carte 0, la carte 1 forme une erreur, les deux sont refermées à 1969. Les paires (0,3), (1,4), (2,5), (6,9) et (7,8) font passer le score de 0 à 5. À 2818 la donne change, le nombre de paires de la manche et les faces visibles reviennent à zéro. L’état repasse au choix avec score 5 et attente initiale de 60. À 2863 il reste 15 unités d’attente. La sélection suivante n’est pas testée.

La [mesure par phase](solo-pairs.csv) exclut 2084 et 2639 répétés, 2085 et 2640 absents. Sur 1831–2863, les 1029 compteurs uniques ont les mêmes boutons, positions, dix tuiles, masques de visibilité, score, progression du générique et état du jeu de paires. Le dernier LCD 2864 est hors fenêtre car la sonde PC lit l’état au début du tour suivant. Les paires exactes passent de 1004 à **1026/1029**. Les trois différences 2087, 2641 et 2642 sont communes au défilement du témoin principal. Le segment inédit après 1863 gagne 20 paires sur 996 comparables. Les deux gains communs aux deux parcours ne s’additionnent pas. SHA-256 des entrées f4faac5801badafb982b2333cf0bc05b1b7f5a553380193fa7ad4111c0c7677c.

## Portée

Comparaison RGB555 en flux avec GX_LCD_HASH sur Linux et Win64 Wine hors réseau. Les sept exécutions par cible totalisent 42 194 présentations avec accès et préfixes communs. Les empreintes LCD, les journaux et les sauvegardes concordent entre les deux cibles. Les témoins catalogue, boutique, éditeur et duel conservent toutes leurs empreintes, incluant les 70 gains catalogue, 829/833 boutique et 718/741 éditeur. Sur les 13 050 présentations du puzzle, seul le haut à 11954 change. Le PC ne répète plus le haut de 11955. Les deux observations EUR de 11954 (12204 et 12205) excluent ce compteur du score. Aucune perte de paire exacte sur le lot. Les 899 transitions et 62 étapes du duel sont dans le préfixe contrôlé. Les 89 supplémentaires restent étayées par le contrôle indépendant antérieur. Aucune nouvelle mesure sur Windows physique. Restent la fin naturelle depuis le dernier combat et la vérification physique de la fenêtre, du redimensionnement, du DPI et du pointage.

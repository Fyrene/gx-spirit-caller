# Échantillonnage des sprites pendant le balayage

Référence de retour 0ab516f34. La correction est limitée à scan() dans native/pc/scanout.c. Elle réutilise les deux vues OAM de l'horloge graphique. Aucune attente supplémentaire, aucune écriture de registre différée, aucun changement de cadence, d'entrée ou de règle de jeu.

## Diagnostic

Le duel dessine les objets et soumet la géométrie, applique les attributs des sprites, remet à zéro les listes de travail et demande le swap. À la soumission, le port peut conserver la vue antérieure de l'OAM quand il affiche encore la liste 3D précédente. Lors de la présentation, les attributs mis à jour sont eux aussi disponibles. Le VBlank publie ensuite la paire LCD. L'ancien port utilisait alors la vue antérieure sur toute la hauteur du moteur principal.

La sonde EUR observe l'entrée du dessin 3D, l'application OAM, la remise à zéro et l'interruption vidéo. Les lignes cycliques vont de 0 à 262. L'intervalle entre application et remise à zéro borne le transfert sans supposer la ligne précise de chaque écriture. Les attributs 0 à 2 des entrées actives dont l'origine Y est dans les 192 lignes concordent entre l'OAM courante PC à la présentation et la mémoire EUR à la remise à zéro dans les 37 observations. Ce contrôle exclut les coefficients affines et les objets d'origine hors écran. Les empreintes de la sonde PC concordent avec celles de 0ab516f34 sur les 11 765 compteurs.

|Mise à jour|Dessin EUR|Application jusqu'à remise à zéro|Lignes affectées sur PC|Conséquence|
|---|---:|---:|---:|---|
|8995|253|68–76|120–191|Le sprite à X 96 passe de Y 131 à 120. La tuile 572 reste la même. La position courante est disponible avant les lignes touchées.|
|11754|242|31–39|128–186|Même mouvement dans un autre état avec 32 entrées actives au lieu d'une.|
|8459|252|61–68|0–49|Les lignes touchées ont déjà été balayées. La vue antérieure est nécessaire.|
|4198, duel naturel|2|74–81|bandeau 16–24|Le changement de tuile arrive après le bandeau, comme observé au lot précédent.|

À 8995 le tick passe de 2365 à 2366 avec une seule interruption. Le compteur LCD 8996 publie cette image selon le protocole de comparaison existant. Les scores ne décalent aucun compteur. Les 2 808 pixels qui changent entre les deux vues OAM sur le port expliquent exactement les 2 808 écarts ajoutés à 8996.

## Règle native et limite physique

Pour chaque ligne, la fenêtre OBJ et les objets visibles lisent ensemble l'état associé à la borne d'affichage la plus proche. La vue initiale reste celle que la sélection de géométrie a retenue. La vue finale est l'OAM courante. Quand le moteur principal lit déjà l'OAM courante, les deux choix coïncident. Le second moteur conserve sa vue habituelle.

La ligne 96 découle de la moitié des 192 lignes visibles. C'est une approximation explicite, sans ajustement sur les compteurs. Avec une seule bascule inconnue entre 0 et 192, placer la séparation en k peut sélectionner le mauvais état sur au plus max(k, 192 − k) lignes. Le milieu minimise ce pire cas en nombre de lignes, sans garantir le minimum de pixels divergents. Une animation qui traverse cette séparation peut montrer une discontinuité. La DS ne bascule pas systématiquement à 96.

Les applications mesurées à 31, 68 ou 135 montrent la variabilité réelle. À 11760, deux interruptions précèdent le dessin et une troisième arrive après l'application. À 4469 sur le duel naturel, les compteurs EUR voisins 4467 et 4470 manquent. La seule succession des appels natifs ne fournit pas la durée d'exécution ni la ligne atteinte. Ces événements ne justifient aucun retard fixe ou calendrier par scène.

## Résultats au même compteur

Les 41 paires d'empreintes LCD EUR instrumentées sont identiques à celles du rejeu de référence non instrumenté, y compris les occurrences multiples. La comparaison RGB555 des deux écrans se fait en flux, 49 152 pixels chacun. Les compteurs absents, répétés, de scène ou d'entrée différente restent exclus du score. Les 35 456 paires d'empreintes PC concordent entre Linux et Win64 sous Wine hors réseau.

|Parcours|Comparables|Exactes avant et après|Améliorées|Dégradées|Variation cumulée haut|
|---|---:|---:|---:|---:|---:|
|Puzzle et accès|12 313/13 050|6 192|207|25|−163 316|
|Duel naturel et accès|4 377/5 050|2 751|36|21|−16 579|

Aucun changement des écarts de l'écran inférieur. Aucune paire exacte gagnée ou perdue, y compris par rapport à 31a69a65a. Les totaux comprennent les accès. Les seules portions de duel ont chacune une paire exacte. Les 72 empreintes des 107 points du bandeau sont inchangées, avec 57/66 concordances contre 47 avant 0ab516f34. Les 50 témoins antérieurs du duel ne changent pas.

- À 8996, le haut passe de 21 734 à 18 926 pixels divergents, le bas reste à 258. Sur 8993–9005, gain de 20 438. À 11755, le haut passe de 31 126 à 28 960. Les deux témoins retrouvent le score antérieur à 0ab516f34. À 8458 le gain du lot précédent est préservé. Les témoins de victoire 12042/12043 ne changent pas.
- À 12324–12339, le puzzle reperd 37 919 pixels par rapport à 0ab516f34, tout en conservant un gain de 15 158 par rapport à 31a69a65a. Maximum à 12337 (+3 512). Cette séquence n'a pas de relevé des lignes OAM dans cette passe. Aucun défaut indépendant n'y est établi. La plus forte hausse du duel naturel est à 4488 (+2 532). Les régressions restent comptées.
- Par rapport à 31a69a65a, le puzzle gagne désormais 122 744 pixels et le duel naturel 112 999. Le nouveau bilan du puzzle annule donc la régression globale de 40 572 du lot précédent.
- Boutique 7 078, éditeur 1 948, courrier 1 580 et leçons 6 750 compteurs inchangés par empreintes. Journaux du jeu et sauvegardes identiques à la référence sur les six parcours. visual-units et review-blank passent sur les deux cibles. Le test ajouté vérifie les deux vues au cours du même balayage puis la lecture directe. La reprise Clear avec gx-duel.exe --play termine 1 692 images et quatre scènes sans écart d'entrée, sauvegarde inchangée. Windows physique non vérifié.

Le CSV principal contient des sous-ensembles qui se recouvrent. Le CSV delta recense les variations par rapport à 0ab516f34. Le CSV OAM décrit la sonde avant correction. Les trois attributs sont encodés en hexadécimal sous la forme index.attr1attr0.attr2. La colonne irq_nombre compte les interruptions relevées au même compteur. Les colonnes de lignes décrivent le différentiel entre les deux compositions PC à géométrie identique.

Empreintes SHA-256 des exécutables

- Linux fstream b236d051cdfcf186cf02d8306d4e632a9cc2b6e41eac484dcaaa673fa53d98cb
- Linux newrun 02ce2475bf537e9a6b50811c3d804286bd9e8f585f383e1cc692345fb229e31d
- Win64 title-run.exe 7f5bfde833bcf8d3405a1d3a31a4a1cf09f31122e79ff60eface56c172073cbc
- Win64 gx-duel.exe dea70ec17a3fe2121eab5ebd08896e785f5772b31f7f8eaac81c41ddf0302707

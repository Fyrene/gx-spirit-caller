# Publication atomique des attributs de sprites

## Décision de production

Rétablir la sélection de 0ab516f34 pour toute la hauteur du moteur principal. Au début de la soumission suivante, la couche native conserve les attributs de la liste déjà en cours. Si cette liste non vide reste sélectionnée avec BG0 3D actif, la composition utilise cette vue pour les objets, les transformations affines et les fenêtres OBJ. Sinon, elle utilise les attributs courants. Le second moteur conserve sa lecture habituelle. Les écritures et les mises à jour logiques restent immédiates. Aucun seuil spatial ni délai ne décide du changement.

Le commit 7f495da94 reste une expérience documentée. Il réduit le total de pixels divergents mais crée une déchirure reproductible. Avec un carré de huit lignes déplacé horizontalement entre deux publications, les lignes 92 à 95 montrent une position et les quatre suivantes l'autre. Le nouveau test échoue sur ce code et passe en lecture atomique puis directe. Il contrôle les 128 pixels des deux emplacements pour chaque vue. Cette garantie concerne la sélection des attributs pendant une composition, sans prétendre figer la VRAM entière.

## Deux causes observées

**Puzzle.** Au compteur 12322, deux IRQ encadrent un seul dessin. La boucle EUR effectue ensuite les mises à jour 12323 et 12324 avant un seul dessin. Le PC n'a pas reçu cette interruption supplémentaire. Dans src/overlay002/Ov002_RunDuelFrame.c, le rattrapage s'effectue avant Ov002_DrawDuelStatus. Ov002_DrawResultBanner ajoute deux à resultBanner par dessin. Son équivalent native/pc/life_draw.c ajoute également deux à countdown. La différence de nombre de dessins suffit donc à expliquer l'avance d'un cran de la bannière PC.

Sur 12324–12339, la vue atomique concorde 16 fois sur 16 avec les entrées contrôlées de la bannière EUR après application. Pour l'ensemble des entrées contrôlées, 15 concordances sur 16. À 12325, les indices 42 et 43 du bandeau de phase portent 0x18c au lieu de 0x174. La formule de Ov002_DrawPhaseAndMatchStatus passe de la tuile 396 à 372 quand le tick logique passe de 5695 à 5696. Cette animation suit les mises à jour, la bannière suit le dessin. La comparaison d'attributs ne vaut pas égalité du LCD.

Les applications EUR entre 12325 et 12338 débutent aux lignes 57 à 71. Sur PC, les soumissions ont 27 lots et 17 631 mots, sans copie de la file de transferts, avec un VBlank ordinaire par tour. La fenêtre et la luminosité ne signalent pas chaque écriture. Le changement de contrôle d'affichage à 12338 sur PC et 12339 sur EUR suit l'avance de la bannière. Il ne la prédit pas.

**Duel naturel.** À 4486, le VBlank à 192 précède l'application à 193. Une autre interruption suit avant la reprise. La DS enchaîne 4487 et 4488 avant de dessiner. Le sprite passe de Y 131 à 110 à la ligne 179. La position intermédiaire PC 120 n'est pas publiée sur DS. À 4487, le PC voit déjà 131 à la soumission et 120 au swap. Sa paire LCD 4488 conserve 131 avec le contrat atomique. À 4486, 4488, 4489 et 4490 les listes PC ont toutes 72 lots et 18 437 mots, les registres contrôlés sont identiques et la file reste vide. Les applications EUR commencent pourtant à 193, 179, 139 et 127. L'ordre des événements ne fournit pas la durée réelle du travail entre deux IRQ.

Aucun signal examiné ne donne une frontière de balayage commune. Une précision à la ligne exigerait une information supplémentaire sur le temps matériel, par exemple un modèle du coût des travaux CPU et graphiques. Aucun calendrier EUR, ajustement de ligne ou modèle CPU n'est introduit. Aucun écart indépendant de logique métier n'est établi sur ces témoins.

## Comparaison RGB555 au même compteur

Pixels divergents cumulés de l'écran supérieur. Le bas est identique entre variantes. Les lignes ciblées sont incluses dans les parcours.

|Parcours|Courant 31a69a65a|Atomique 0ab516f34|Ligne 96 7f495da94|
|---|---:|---:|---:|
|Puzzle 12324–12339|340 728|287 651|325 570|
|Duel 4488|8 379|5 847|8 379|
|Puzzle 8996|18 926|21 734|18 926|
|Puzzle 11755|28 960|31 126|28 960|
|Puzzle complet mesuré|130 606 518|130 647 090|130 483 774|
|Duel naturel mesuré|13 172 633|13 076 213|13 059 634|

L'atomique améliore les 16 paires du puzzle ciblées et 4488. Par rapport à la ligne 96, sur tous les compteurs comparables, 46 paires s'améliorent, 243 se dégradent et le coût net est de 179 895 pixels supplémentaires. Par rapport à la lecture courante, le gain net reste de 55 848 pixels. Les trois variantes ont exactement les mêmes paires exactes, 6 192/12 313 pour le puzzle et 2 751/4 377 pour le duel, accès inclus. Le bandeau conserve 57/66 au lieu de 47/66 en lecture courante.

## Vérification et provenance

Les sondes ciblées comparent 5 paires physiques EUR sur le duel et 21 sur le puzzle avec DeSmuME 2015 SoftRasterizer instrumenté puis sans sonde. Toutes les empreintes des deux écrans concordent. Les 4 492 et 12 343 compteurs Linux de la variante atomique instrumentée reproduisent les empreintes et écarts de 0ab516f34. L'analyse exclut les compteurs absents ou répétés du score. Les relevés OAM comparent les trois premiers attributs des entrées actives dont l'origine verticale est dans les 192 lignes. Les origines hors écran et coefficients affines ne sont pas inclus dans ces égalités.

Les trois exécutables reconstruits ont les SHA-256 publiés dans solo-video-clock.md pour 0ab516f34, y compris le lanceur Win64 gx-duel.exe. Les sources native/pc sont identiques à cette révision. Les contrôles existants de 35 456 compteurs par cible, des sauvegardes et du démarrage via --play sont donc réutilisés. Aucun nouveau lot complet ni nouveau test Windows physique. Le nouveau test visual-units passe sur Linux et Win64 sous Wine hors réseau.

Les CSV disk et puzzle décrivent les événements par compteur logique, avant publication LCD. Les compteurs sans dessin n'ont pas de ligne. file_change inclut l'initialisation de la sonde au premier relevé. Les deux dernières colonnes mesurent le différentiel des vues PC au-dessus et au-dessous du milieu. Le CSV states donne les positions Y de la première entrée et les égalités des attributs sélectionnés. Le CSV metrics compare les erreurs à compteur LCD identique.

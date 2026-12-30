# Continuité de l'invocation et retour au plateau EUR

Base e805b377e. Un duel naturel, sauvegarde g085 contre le duelliste 41. Aucun réglage de l'horloge, des boutons, du hasard ou de la logique de duel. L'OAM reste atomique. Le puzzle sert uniquement au contrôle de régression.

## Problème natif et décision

Le moteur écrit une liste 3D pendant que la liste sélectionnée au VBlank reste disponible. L'ancien code utilisait le contenu des commandes pour déterminer si la liste précédente restait valable. Une variation de pose, d'alpha ou de nombre de lots pouvait ainsi faire passer la présentation de la liste précédente à la liste courante puis revenir au délai normal. L'horloge avançait régulièrement mais le rendu sautait une soumission puis en répétait une autre.

La file de textures expose maintenant une génération des adresses. L'initialisation, la libération effective d'un bloc ou son déplacement la font avancer. Un ajout dans un espace libre ou une animation de palette en place conservent les adresses. Le moteur mémorise cette génération et sept octets de configuration des banques A à G avec la liste au swap puis au VBlank. Deux listes texturées non vides peuvent conserver la publication précédente lorsque la génération, les banques et les liaisons initiales de texture et de palette concordent. Les autres cas gardent le contrôle antérieur du préfixe et les règles de retrait. La même décision sélectionne les attributs OBJ. Aucun historique de VRAM.

La liaison initiale est un critère conservateur. L'essai fondé sur la seule résidence perdait la paire exacte 1201 de l'éditeur. La transition remplace deux lots par six et change la texture initiale de 0x56432e00 à zéro, tout en réutilisant les anciens lots à la fin. Le contrôle final conserve 1201 et 6990 en boutique. Le test unitaire couvre les poses successives, l'apparition et le retrait d'un lot, le remplacement de palette, la réinitialisation avec les mêmes banques et le test antérieur de continuité du sprite.

## Mesure de cadence locale

Pour les 900 présentations 4150–5049, chaque observation identifie la soumission vraiment consommée. Sur EUR, la sonde associe le swap à la liste rendue, lue au début de la ligne zéro. Sur PC, elle lit le tampon retenu par la présentation. Le contrôle des deux LCD et des états EUR utilise le parcours non instrumenté. Les 5 050 empreintes PC finales du duel correspondent au binaire sans sonde. Les sondes restent hors production.

|Trajet|Avancées unitaires|Répétitions de liste|Avancées multiples|Numéros intermédiaires absents|
|---|---:|---:|---:|---:|
|PC initial|838|31|30|30|
|PC corrigé|895|2|2|2|
|EUR|799|54|46|54|

Aucune inversion. Les deux ruptures restantes précèdent les compteurs LCD 4470 et 4957, puis une répétition suit chacune. Elles sont hors des 62 présentations de l'effet. Les numéros absents EUR peuvent aussi correspondre à un rattrapage sans dessin.

L'objet animé 11, longueur 60, est soumis de 4481 à 4542. Sur PC il est présenté de 4483 à 4544. La base omet les phases 2, 25, 31 et 56 et répète quatre soumissions. Le correctif présente les phases 0 à 59 puis 0 et 1 sans rupture. L'oracle montre 60 présentations dont 40 soumissions distinctes. Les 22 autres soumissions PC ne sont pas observées sur EUR. L'ordre des 40 communes concorde. Le port conserve la progression régulière.

## Comparaison des phases

La fenêtre et ses bornes proviennent du parcours existant. Les conditions communes sont scène, étape, bouton, tour, phase de duel, points de vie et état du générateur du duel. Les appariements, monotones et sans réemploi, prennent la première occurrence compatible, sans consulter le RGB. La recherche locale est limitée à 32 compteurs de part et d'autre dans la même séquence. Cette borne du diagnostic ne change jamais la cadence ni la tolérance de comparaison, qui reste nulle. Les trois lectures ci-dessous se recouvrent.

- **nodes** exige la même liste des animations simples actives à la soumission consommée, avec emplacement, longueur, indice et indicateur d'activité. Cela ne suffit pas à synchroniser les autres transformations.
- **submission** compare le même numéro de soumission logique malgré les différences de publication ou de phase de décor.
- **effect** exige en plus la phase exacte de l'objet 11. Le retour de 59 à 0 ne peut pas être confondu avec le déclenchement.

|Séquence par nœuds|PC / EUR|Comparées|Haut exact|Bas exact|Paires exactes|
|---|---:|---:|---:|---:|---:|
|Approche 4150–4210|61 / 61|48|0|22|0|
|Plateau 4211–4447|237 / 237|217|0|79|0|
|Invocation 4448–4822|375 / 375|299|0|98|0|
|Retour 4823–4944|122 / 122|111|0|59|0|
|Début combat 4945–5049|105 / 105|90|0|25|0|
|Total|900 / 900|765|0|283|0|

135 observations par cible restent sans partenaire dans cette lecture. À soumission égale, 842 paires comparées, 58 non appariées par cible, 776 bas exacts, aucun haut exact. Sur les 40 poses communes de l'effet, 31 bas exacts, 170 786 pixels divergents en haut et 3 132 en bas. Aucun appariement n'est reporté comme gain au même compteur.

## Limite de l'attribution

Les empreintes ordonnées des matrices par groupe montrent deux progressions. À soumission égale, sur 845 soumissions communes distinctes, les vues des groupes 56, 58 et 61 concordent 845 fois, celles du groupe 57 jamais. Pour 799 des 900 images EUR la même empreinte du groupe 57 existe sur PC cinq soumissions plus tôt. À phase de nœuds égale, le groupe 56 diffère sur les 765 appariements. Aucun décalage global ne résout les deux. Sur les 40 poses de l'effet, les vues divergent uniquement pour le groupe 57 dans 39 cas. À 4509, le groupe 30 manque aussi sur EUR après les quatre observations de 4505 et le saut de 4506 à 4509. Pour le groupe 60, sept des 845 vues restent différentes. Ces écarts ne prouvent pas une faute de rasterisation à entrées égales. La prochaine vérification distincte serait d'identifier le producteur et l'activation du groupe 30 à la reprise de 4509 et du groupe 0 à 5012. Aucune correction de ces cas sans preuve.

## Parcours entier

Réemploi des traces historiques solo-visual du même duel. Le préfixe actuel a les mêmes journaux logiques. La comparaison commune commence à 484. Les 57 925 compteurs PC couvrent 58 220 observations EUR, 2 232 compteurs absents sur EUR et 2 527 répétitions supplémentaires. De 3271 à 55394, les 113 états consécutifs distincts (tour, phase, deux totaux de vie) sont dans le même ordre. Durées de 52 124 pas PC et 52 140 VBlank EUR. 47 durées diffèrent, de huit intervalles au maximum. Ces mesures décrivent la cadence logique. Elles ne mesurent ni le temps mural d'une fenêtre Windows ni les saccades de toutes les listes des 17 tours. Seuls les 900 LCD étudiés relient chaque image à sa soumission.

## Non-régression à compteur identique

RGB555, deux écrans de 49 152 pixels, zéro tolérance. Ce relevé est séparé du diagnostic des phases. Les pixels sont comparés en flux. Aucune vidéo. Les journaux du jeu et les sauvegardes finales des deux cibles sont identiques à la base. GX_LCD_HASH vérifié. Les empreintes Linux et Win64 sous Wine isolé du réseau concordent sur 35 456 compteurs par cible. Les exécutables de mesure Linux du puzzle et des quatre parcours courts utilisent la même implémentation compilée séparément avant la mise au propre des commentaires. Le duel a également été vérifié avec la bibliothèque finale sans sonde.

|Parcours|Comparables|Paires exactes conservées|Améliorées|Dégradées|Pixels haut avant → après|
|---|---:|---:|---:|---:|---:|
|Duel et accès|4 377/5 050|2 751|605|25|13 076 213 → 8 135 234|
|Puzzle et accès|12 313/13 050|6 192|2 043|63|130 647 090 → 124 898 328|

Gain net de 10 689 741 pixels. Ni gain ni perte d'écran exact. Les deux parties de duel n'ont chacune qu'une paire exacte. Écarts inférieurs identiques. Les 72 empreintes du bandeau sont inchangées, dont 57/66 concordances sur les 107 points contrôlés. Le maximum de dégradation du duel est à 4316 (+19 679). La DS répète trois fois le compteur 4315 au total puis affiche la liste 4315 à 4316. Le PC restitue la liste 4314 auparavant sautée. La liste 4315 apparaît à 4317. Aucun saut forcé pour rétablir ce score. Le maximum du puzzle est à 8992 (+1 357).

Boutique, éditeur, courrier et leçon conservent leurs empreintes aux 7 078, 1 948, 1 580 et 6 750 compteurs. visual-units et review-blank réussissent sur les deux cibles. Le lanceur Win64 gx-duel.exe --play termine la reprise Clear en 1 692 images et quatre scènes, zéro désaccord d'entrée et sauvegarde inchangée. Windows physique non testé.

SHA-256 de title-run.exe cc6256753fd693c673b66476a650b7a01a18d189348bb57bd90e7d319525970a et de gx-duel.exe f7fe40d92b08aeea9220241cb9236bb02760024d1641a4da87efbea137ffd2c5. SHA-256 du lecteur d'empreintes Linux final 30aa865f127f864842aa29f01dc8a532efc9c549903187b13a3889bd541d9b1c.

Les fichiers sequence et poses distinguent le compteur du jeu du numéro de présentation EUR. Dans poses, groupes_vues_distinctes recense aussi les groupes présents d'un seul côté. autres_attributs_identiques vérifie nombre de sommets, projection, positions locales, références de texture, palette et attributs de polygones. Les coordonnées transformées sont exclues de ce dernier indicateur. Les lignes du tableau mesures se recouvrent, les totaux par parcours sont distincts.

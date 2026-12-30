# Publication GX après restitution de blocs

Suite de fc51d61d8, sauvegarde g085, mêmes entrées. La sonde de sélection identifie la soumission par son compteur au swap. On observe la liste consommée avant composition, indépendamment du RGB. Les 5 050 paires d'empreintes LCD de ce binaire concordent avec la version de production. Les 158 paires EUR de la sonde de transferts concordent avec DeSmuME 2015 non instrumenté (af397ff3d1f208c27f3922cc8f2b8e08884ba893).

## Deux sauts de liste

Aux mises à jour 4469 et 4956, la texture (adresse 0x6000, taille 0x8000) et sa palette (0x8000, taille 0x2f40) sont libérées. La génération passe de 29 à 31 puis de 37 à 39. Les banques, les liaisons initiales et les octets GX restent en place. Le changement de génération sélectionnait prématurément la soumission courante, répétée ensuite au VBlank suivant.

La publication garde la liste déjà retenue quand les anciens critères de banques et liaisons sont satisfaits et qu'aucune écriture GX n'a eu lieu depuis sa soumission, même si le propriétaire a rendu son bloc. Une réinitialisation exclut cette continuité. Le compteur d'écritures est global et conservateur en cas de libération et de copie simultanées. Le contrôle historique du préfixe reste disponible. La sélection OAM suit toujours la liste entière.

|LCD|Soumissions avant|Soumissions après|
|---|---|---|
|4469–4471|4467, 4469, 4469|4467, 4468, 4469|
|4956–4958|4954, 4956, 4956|4954, 4955, 4956|

Sur 4150–5049, les 899 transitions avancent chacune d'une soumission, contre 895 auparavant. Les 62 LCD de l'invocation 4483–4544 conservent leurs deux empreintes et leurs soumissions (phases 0 à 59, puis 0 et 1). EUR présente 4468 au compteur 4471, n'observe pas 4470 et présente 4954 à 4957. Le résultat établit la régularité locale PC. Il ne prouve aucune identité de cadence matérielle.

## Disponibilité des deux objets

|Groupe / objet|Demande commune|Premiers deux blocs PC et EUR|Fin PC / premier dessin PC|Fin EUR / premier dessin EUR|
|---|---|---|---|---|
|30 / 12|4505|4506|4507 / 4507|4510 / 4511|
|0 / 11|5009|5010|5011 / 5011|5013 / 5014|

Trois copies de 16 384 octets et une palette de 12 096 octets dans chaque cas. Aux soumissions 4509 et 5012, Object3d_Draw EUR voit encore deux références et le drapeau active (mots 041e20c7 et 041e2087). La dernière palette se termine aux lignes 208 et 207. Les mots passent à 001e20c5 et 001e2085. Les groupes apparaissent au premier dessin suivant. Sur PC, les deux fenêtres de transfert ont déjà fini avant ces soumissions, affichées à 4511 et 5014. L'écart précède la sélection de liste. Aucun motif de changer les déclencheurs, les quotas ou le VBlank.

Les mires visual-units réutilisent le même quadrilatère sans swap (rouge 31 puis 30 après palette puis vert 992 après texture). Une liste indépendante avance au VBlank avec deux copies pendantes. Le vrai Object3d_Draw appelle le dessin de l'objet dépendant zéro fois à mi-charge puis une fois après la palette. Le cas réinitialisation conserve les mêmes numéros de banque.

## Comparaison au même compteur

|Parcours|LCD par cible|Comparables EUR|Exactes avant et après|Paires améliorées / dégradées|Pixels divergents évités|
|---|---:|---:|---:|---:|---:|
|g085 jusqu'à 5049|5 050|4 377|2 751|3 / 0|6 324|
|Puzzle|13 050|12 313|6 192|8 / 0|47 973|

Seul l'écran supérieur change. Sur g085, 3857 passe de 4 411 à 2 305 pixels divergents, 3922 de 4 560 à 2 181 et 4957 de 40 184 à 38 345. Le quatrième changement, 4470, est non comparable. Sur le puzzle, le neuvième changement, 8737, laisse le même total de pixels divergents. Les 50 témoins antérieurs du duel gardent leur score. Le nombre de paires exactes sur le seul segment de duel reste faible (1/1 615 sur g085, 1/6 100 sur puzzle).

Éditeur 1 948, boutique 7 078, courrier 1 580 et leçon 6 750 gardent toutes leurs empreintes. Sur les six parcours, les 35 456 paires Linux et Win64 concordent. Les journaux de jeu et sauvegardes finales concordent avec le checkpoint pour chaque cible. visual-units et review-blank réussissent sur les deux plateformes.

SHA-256 de title-run.exe 87ee96f28832eeaf2a4f57a3672c7d7d36e1d95736e44b1aa7a0d55688ff0b32 et de gx-duel.exe f9089b669b6d8dd649b5f2a831f19451f02f03bdba5fce7548e4157d7645a44a. Lecteur Linux en flux 91b2216eadb92f60c13e4e3017b5f3ee0f345e027dd61f9cf136a48aaa3b24f2.

Le lanceur Win64 gx-duel.exe --play sous Wine hors réseau reprend Clear sur 1 692 images et quatre scènes, zéro désaccord de touches et sauvegarde inchangée. Windows physique non testé.

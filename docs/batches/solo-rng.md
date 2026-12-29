# Tirages solo EUR sur g085 et g082

Branche audit/rng-solo-33884d771, base annexes/solo-7c5ea552a à 33884d771.
La différence de placement et de main initiale disparaît quand les commandes
sont synchronisées. Seuls le banc et ses relevés changent. Aucun changement
du jeu, de la fréquence des récompenses ou des sauvegardes sources.

## Première divergence reproductible

Les deux reprises partent de copies des générations de campagne dont les
empreintes et les boutons sont vérifiés par solo_donors.py. Sur la DS EUR
émulée par DeSmuME 2015, la fonction d’observation intervient après retro_run.
L’ancien essai envoyait au prochain passage le bouton du compteur déjà lu.
Le témoin décalé court jusqu’à 705. Le nouveau lecteur prévoit le compteur
suivant et vérifie ensuite chaque impulsion observée. Le compteur logique
est le mot EUR à 0x021040e4. Il peut rester fixe pendant plusieurs VBlanks.

* Premier écart d’entrée à 530. A arrive à 531 puis 601 au lieu de 530 puis 600.
  Sur les deux captures EUR, le premier changement de phase du titre qui
  diffère est à 660 (3 au lieu de 4).
* À 692 le témoin tardif reste au titre. Le jeu synchronisé entre en mode 6
  et initialise la carte à 692. Le témoin tardif initialise à 693 et effectue
  un appel de plus à rand au titre (3949672138 au lieu de 2903093813).
  Scene_Run et pc_finish_title utilisent tous deux gSharedState.frame.
  L’horloge murale ne fournit pas cette graine. Le moment auquel le joueur
  presse A peut donc légitimement changer la suite. Les règles de calendrier
  et les créneaux de présence restent distincts de cette initialisation.
* Avec les mêmes boutons, une observation de l’étape de titre à 691 donne
  encore 5 sur DS et 6 sur PC. La sortie et les états des générateurs
  coïncident à 692. Aucun décalage global en VBlanks n’est supposé.

## Résultats aux commandes du jeu

| Mesure | g085 disque | g082 tenue |
|---|---:|---:|
| Images natives depuis le démarrage par cible | 3 701 | 6 201 |
| Impulsions vérifiées | 74 | 89 |
| Compteurs à observation unique sur les deux moteurs | 3 214 | 5 721 |
| États de carte identiques | 3 214 | 5 720 |
| États identiques pour chacun de rand, préparation, duel | 3 214 | 5 721 |
| Avances du générateur de carte | 115 | 374 |
| Compteur de rencontre | 2 100 | 4 800 |
| Donneur, emplacement 1 | 41 (312,104) | 28 (264,104) |
| Autres présences | 69 (344,264), 70 (344,312) | 66 (216,72) |
| Graine du duel | 2 650 | 5 310 |
| État après 80 avances | 3170221482 | 4276629774 |
| Premier joueur | adversaire | adversaire |
| Cinq cartes du joueur, dans l’ordre EUR | 5019 4522 4732 4390 4358 | 4804 4390 4031 4839 4890 |

Linux et Win64 sous Wine sans réseau produisent des journaux identiques
après normalisation des fins de ligne et des supports inchangés. Pour la
DS, les compteurs absents ou répétés sont exclus de la comparaison point
par point. Les boutons, emplacements et distributions sont vérifiés séparément.

Sur g082, à 2981, l’état commun vaut df579e3f9fc76667. Au compteur 2982
la DS montre 42f05d330242dab1 (avance 50) et le PC b1054d7c17fe069d
(avance 94). À 2983 les deux montrent l’avance 94. Le calcul à partir
de l’état lu reproduit les deux valeurs. Cela concorde avec un prélèvement
intermédiaire sans perte de tirage observable. L’instant exact d’exécution
de chaque appel sur DS reste inconnu.

## Inventaire des flux

[Relevé par fonction et ligne](solo-rng.tsv). Les deux archives libgxpc.a
de 5 412 membres chacune donnent la même liste par références de symboles
(nm), dépendances de compilation et inspection des appels, macros et écritures
directes de gRandom. Les sites sont comptés dans le C avant optimisation.

| État ou famille | Fonctions appelantes | Sites | Sites exécutés sur les deux ouvertures réunies |
|---|---:|---:|---:|
| Duel | 43 | 49 | 2 |
| Carte, événements et ambiance | 10 | 22 | 6 |
| rand du jeu | 13 | 30 | 9 |
| Scripts | 1 | 1 | 0 |
| Boutique | 2 | 5 | 0 |
| Paires | 2 | 2 | 0 |
| Son | 2 | 3 | 0 |
| Total | 73 | 112 | 17 |

Les deux délégations internes Ov002_Random et Sound_GetRandomBelow incluses
dans ce tableau ramènent le total des consommateurs directs à 110 sites
dans 71 fonctions si on les retire. Les six appels aux initialiseurs nommés
(cinq Runtime_SetRandomSeed et un Sound_SetRandomSeed) figurent à part dans
le TSV. Les affectations directes de graines ne sont pas des tirages.

Le relevé dynamique supplémentaire utilise gcov Linux sur 72 unités du jeu et 7 du banc recompilées
avec --coverage -O0 et liées avant l’archive normale. Journaux identiques
au test optimisé sur les deux parcours. Les 17 sites couvrent 10 fonctions,
dont une délégation. La condition de StoryEvent_HandleMeeting est évaluée
deux fois mais roll est appelé zéro fois. Le TSV tient compte de ce
court-circuit. Au total, 489 avances de carte, 585 appels à rand et
160 appels de mélange qui délèguent chacun une fois au générateur du duel.
Les compteurs par ligne concernent Linux uniquement. Un zéro ne signifie
pas qu’une fonction est inutile au solo.

* Carte. État 64 bits, multiplication par 0x5d588b656c078965 puis ajout
  de 0x269ec3 modulo 2^64. Mot haut de 32 bits, puis partie haute du produit
  par la borne si elle est non nulle. Placement, cases libres, certains
  événements, cadeaux et Ov000_UpdateAmbience partagent cet état.
* rand du jeu. État 32 bits initialement observé à 1, multiplié par
  0x41c64e6d puis augmenté de 12345 modulo 2^32, sortie bits 16 à 30.
  Le titre consomme 408 appels cumulés. Le stock, les raretés et le
  pierre-feuille-ciseaux peuvent réinitialiser ce flux au compteur de trames.
  Le quiz et certains affichages du duel le partagent.
* Duel, script, boutique et paires ont quatre états séparés de 32 bits.
  Chacun multiplie par 0x343fd puis ajoute 0x269ec3 modulo 2^32 et renvoie
  les bits 16 à 30. Les trois derniers prennent les 16 bits bas du compteur
  à leur initialisation. Le duel conserve la graine préparée ou prend les
  16 bits bas du compteur si elle manque (Duel_RunScene et janken/entry.c).
  Ov002_Random multiplie la sortie par la borne et décale de 15 bits.
  Le puzzle peut initialiser à zéro. Les tirages de la boutique Ov008
  sont distincts des appels à rand du stock.
* Son. Deux mots de 32 bits initialisés à 1 par pc_effect_attach.
  Sound_GetRandomValue combine décalages, report du bit bas et XOR.
  Sound_GetRandomBelow utilise les 16 bits bas et le haut du produit
  pour une borne supérieure à 1. Aucun tirage de séquence observé ici.
  L’entropie système liée à l’identité invité est hors de ces flux de jeu.

## Reproduction et limites

Depuis le répertoire de test contenant direct, build/reference/empty-eur.dsv
et les ressources locales autorisées, avec native/tests et native dans
PYTHONPATH, utiliser un dossier de sortie neuf commun. Compiler title-run
avec tests/title.mk. Lancer la commande suivante successivement avec les
actions host, win, eur et verify. Exécuter win uniquement dans l’environnement
Wine isolé du réseau. Chaque capture EUR utilise un processus et une copie
temporaire distincts.

```sh
python3 -B -m solo_rng "$ROM" "$CAMPAGNE" "$SORTIE" "$ACTION"
```

Le test traverse le démarrage, Continuer, la carte, le choix du premier
joueur et la distribution via title-run. Le binaire de distribution --play
n’a pas été réinstrumenté. Les reprises de ce binaire déjà consignées dans
le lot donneurs concernent les sauvegardes après victoire. Ni Windows
physique ni console physique testés. Aucun résultat déduit pour la suite
du duel, les récompenses ou l’ensemble des effets. Les deux objets restent
non obtenus. Aucun nouveau duel complet, aucune graine imposée.

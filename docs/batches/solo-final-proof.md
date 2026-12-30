# Recette fonctionnelle du solo EUR

Branche validation/solo-d90744414, après 5bd188075. Code de production inchangé. Le [bilan précédent](solo-final.md) décrit les premières tentatives naturelles. Les contrôles ci-dessous clôturent les parcours fonctionnels sur banc.

## Récompenses sur entrées contrôlées

Les sources g082 et g085 sont les mêmes copies de progression PC que dans le [lot donneurs](solo-donors.md). Le banc CAMPAIGN_FIXTURE amène les LP adverses à zéro à la porte de tour existante. Il laisse le jeu résoudre la victoire et retourner sur la carte. Pour le seul test des seuils, le code C du port est inclus dans une unité de test avec une source privée pour le tirage de remise. Le seuil, la comparaison stricte, la sélection de l’objet et les écritures restent ceux du jeu. L’état synthétique ne devient jamais celui du jeu. Le flux ordinaire avance d’un tirage. Ni objet ni bit de propriété ne sont écrits par le test.

| Donneur | Tirage et seuil | Liste | Propriété après sauvegarde | Équipement relu | Génération |
|---|---|---:|---|---|---:|
| 28, tenue | 19 < 20 | 2 | 0x00010009 | 0x52009042 | 83 |
| 28, tenue | 20 = 20 | 1 | 0x00010001 | 0x52008442 | 83 |
| 41, disque | 4 < 5 | 2 | 0x00030001 | 0x52010442 | 86 |
| 41, disque | 5 = 5 | 1 | 0x00010001 | 0x52008442 | 86 |

Même flux de boutons pour les deux valeurs de chaque donneur. Les quatre parties ajoutent une victoire. Les deux remises seules activent le bit 4 du champ givenItems. Les touches sélectionnent la deuxième ligne si elle existe, confirment puis quittent le vestiaire. Le lit déclenche la sauvegarde. Chaque processus de reprise utilise title-run sans accélération ni tirage contrôlé. Au compteur 1 540, le curseur retrouve l’objet sélectionné. Les numéros affichés par le modèle du vestiaire sont 4/1 pour la nouvelle tenue, 1/2 pour le nouveau disque et 1/1 après refus.

Sur **Linux et Win64 sous Wine hors réseau**, 4/4 parcours avec rendu et 4/4 reprises. Journaux identiques après normalisation CRLF. Les quatre supports concordent octet par octet entre cibles, les deux CRC internes par génération sont valides et les reprises laissent les fichiers intacts. Chaque parcours de tenue dure 10 780 compteurs, chaque disque 8 340 et chaque reprise 1 980.

## Campagne accélérée

Reprise de g127, chapitre 44/1, progression PC assistée. Les 45 500 commandes historiques de g128 passent dans le banc de campagne sans le module de seuil. PLAN_INPUTS évite le rendu systématique. Les quatre interventions sur les LP surviennent aux compteurs 6 987, 9 894, 18 115 et 21 694. Les deux matchs se terminent 2–0 à 10 978 et 22 822. Le déroulement suivant utilise les transitions du jeu sans pile de scènes préparée.

| Événement | Compteur commun |
|---|---:|
| Générique, mode 34 | 26 323 |
| Écriture finale, mode 38 | 33 911 |
| Retour aux modes 1 puis 2 | 34 095 puis 34 582 |
| Continuer, dortoir | 34 840 |
| Carte après redémarrage indépendant | 1 068 du nouveau processus |

Linux et Win64 retrouvent le chapitre **45/1** et **193 376 DP**. La génération 128 passe les CRC. Les deux sauvegardes et les deux copies après reprise sont identiques au témoin g128 antérieur, SHA-256 e560a105cd14c4b7895bbaeca99c44d722fa90099e50ec56315dc55e1a2772e6. Avec les récompenses et les cinq reprises, le lot contrôlé compte 93 640 compteurs par cible. Le [contrôle graphique antérieur](solo-ending.md) du générique partait d’un état préparé.

## Oracle EUR et portée

DeSmuME 2015 a relu 5/5 copies des sorties PC, 1 980 compteurs chacune. Lecture de gSave aux offsets 0xa60, 0xa64 et 0xa68. Les quatre couples propriété/équipement du tableau concordent en mode 48 à 1 540 et au dortoir à 1 940, avec 130 050 DP pour le 28 et 130 558 pour le 41. Le cinquième support revient sur la carte avec 193 376 DP. Les cinq supports restent identiques. Le banc n’injecte aucun tirage ni aucune victoire dans l’oracle. La comparaison DS porte sur les reprises, sans preuve indépendante du tirage ou de la dernière victoire sur DS.

## Résultats naturels distincts, avant l’arrêt des duels

Le deck du tournoi reste à 40 cartes après huit remplacements dans l’éditeur. Les cartes 4085, 4732, deux 4040, deux 4838, 4346 et 4839 ont laissé place à 4219, deux 4535, deux 4348, 6589 et deux 4453. La première manche est gagnée à 49 057 avec 7 300 LP. Le match se termine **1–2** à 187 619. Sur Linux et Win64 les 188 367 commandes en mode de découverte donnent les mêmes journaux. L’oracle atteint la sortie du combat à 49 057 avec 249/249 impulsions appariées, sans mesure indépendante du score final du match.

Sur la copie de génération 84, le deck des donneurs utilise 4012 et 4475 à la place des deux 4348 indisponibles. Deux nouvelles victoires successives contre le 28, sans accélération, donnent 84 et 92, tous deux supérieurs à 20. La première, avec 5 050 LP, est sauvegardée et reproduite sur les deux cibles. Le second tirage a été observé sur Linux seulement. À 70 411 l’oracle était encore en combat sur la première, avec 36 impulsions non appariées sur 359. Le duel contre le 41 a été interrompu sans résultat. Aucune obtention naturelle ni fin naturelle complète revendiquée. Aucun test sur Windows physique.

## Reproduction du test de seuil

Depuis native, générer les entrées avec `python3 tests/solo_reward_check.py DOSSIER_NEUF`. Compiler les sources campaign_tests de tests/title.mk avec CAMPAIGN_FIXTURE et GX_DIRECT en ajoutant tests/solo_reward_fixture.c avant libgxpc.a. Ne jamais intégrer cette unité au jeu. Utiliser les ressources locales du port. Activer GX_TEST_BOOT, GX_TEST_REWARDS, GX_TEST_PDA et GX_TEST_COMMANDS à 1. Définir GX_FIXTURE_ROLL à 19 pour byes, 20 pour bno, 4 pour dyes ou 5 pour dno. Fournir en arguments la ROM locale, une sortie neuve, le tiret, le nombre de lignes d’entrée et la source g082 ou g085. Transmettre le fichier .input sur stdin. Nommer les résultats NOM.lin.bin et NOM.win.bin et les journaux stderr correspondants .log. Pour chaque NOMload, utiliser la sortie précédente comme source de title-run sans module de contrôle. Vérifier avec `python3 tests/solo_reward_check.py DOSSIER CAMPAGNE`, où CAMPAGNE contient g082/host.bin et g085/host.bin.

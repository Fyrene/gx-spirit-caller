# Derniers parcours solo EUR

Base d90744414, branche locale validation/solo-d90744414. Aucun changement de production. Les trois parcours demandés restent ouverts. Un tirage défavorable et une défaite aux commandes ne démontrent aucun défaut du port.

## Récompenses

Les sources g082 et g085 sont les sauvegardes de progression PC du [lot précédent](solo-donors.md). Les reprises après victoire utilisent les sorties de ce lot, distinctes des g083 et g086 de la campagne principale. Aucune injection dans le support, le hasard ou le résultat. Le pilote choisit des boutons à partir des présences sur la carte, de la main du joueur et des actions du curseur. Les déplacements et changements de zone passent par la carte du jeu. Aucun choix de graine ou de durée en fonction du tirage. La sonde Linux lit le tirage déjà effectué à l’entrée du calcul du seuil. Les tests de découverte utilisent PLAN_INPUTS sans CAMPAIGN_FIXTURE.

| Donneur | Nouvelles rencontres distinctes sur Linux | Victoires | Tirages sur 101 après victoire | Objet |
|---|---:|---:|---|---|
| 28 | 5 | 3 | 39, 73, 53 pour un seuil strict de 20 | Tenue 3 absente |
| 41 | 5 | 0 | Aucun | Disque 17 absent |

Une variante de commandes contre le 28 et trois contre le 41 sont aussi perdantes. Elles ne comptent pas comme de nouvelles rencontres. Les deux victoires historiques (72 et 82) sont exclues des totaux. Les victoires sont réparties sur des copies indépendantes. Seul le parcours 28 du tableau suivant enregistre une deuxième victoire sur la même progression. Les 19 attributions isolées déjà testées ne prouvent ni réception naturelle, ni équipement, ni persistance de ces deux objets. Le lot s’arrête après cinq rencontres par donneur pour limiter les répétitions. Une autre stratégie de deck ou une progression ultérieure avec ces donneurs serait nécessaire.

## Témoins rejoués sur les deux cibles

| Entrée | Compteurs par cible | Observation |
|---|---:|---|
| 28 après première victoire | 19 750 | Rendu title-run, LP 7 500 contre 0 au tour 9, retour carte 17 344, dortoir 18 066, sauvegarde 18 883 |
| 41 après première victoire | 16 972 | PLAN_INPUTS, LP 0 contre 6 400, retour carte 16 834, support inchangé |
| Tournoi g127 avec édition | 36 677 | PLAN_INPUTS, manches perdues à 21 755 et 36 539, retour mode 8, support inchangé |
| Reprise croisée après le 28 | 980 | Rendu title-run, deux nouveaux processus, chapitre 27/4 et 130 274 DP, support inchangé |

Les journaux Linux et Win64 Wine hors réseau coïncident après normalisation des fins de ligne et retrait de la seule observation du tirage Linux. Les quatre sorties sont identiques par paire. La génération 84 passe les deux CRC et la comparaison des copies décompressées. Le bilan individuel du 28 passe de 1 à 2 victoires, les bits de remise restent à zéro et la propriété à 0x00010001. SHA-256 du support de sortie 07f3fe34ae7fccf58225f38d49988b83e9e3e12838e38963ac4581c00e62a0b0.

Les [boutons](../../native/tests/solo_final_inputs.csv) des trois premiers témoins sont codés par intervalles. Partir de zéros sur la longueur indiquée, appliquer mask pendant frames compteurs à partir de start inclus, origine zéro. Envoyer un entier décimal par ligne à title-run avec GX_TEST_BOOT, GX_TEST_REWARDS et GX_TEST_COMMANDS à 1, sortie graphique « - », support de sortie neuf et source en dernier argument. Le rendu intégral des deux témoins PLAN_INPUTS reste à vérifier. Les 980 premiers compteurs du 28 servent à la reprise croisée.

| Route | SHA-256 du support source | SHA-256 du flux de boutons avec LF |
|---|---|---|
| 28 | f71edce042253a4d756197d533790a7ba2cc3815d11be0123a86d639d53a3ee1 | 5c0a38cbfb337667c24e9c47752fd0f2eb5f1f04c3fd7774a62af8aba6c53650 |
| 41 | d172891fc7731b60391bc101a7e0f0bd320cfc2be9be0abcf3a60ad340018129 | abfef193dd502d2f2ac5d6192663ead65cae49c67f5898c6fe1c2bbeac6973cc |
| tournoi | fabcd0e41794908e1eee6c90f4f0fd1c0039bd7a936e38b55822433ab44d2b07 | d411b10a036a7fb950274ca88db8124d1a13279a9f0ebe841c76d6a0c68b7b36 |

## Oracle EUR

DeSmuME 2015, entrées sur le prochain compteur logique selon [le banc RNG](solo-rng.md). Les deux positions, le premier joueur et les cinq cartes initiales dans l’ordre concordent. Les entrées en combat sont à 4 133 et 3 175. Sur toute la durée, seules 282 des 298 impulsions du 28 et 166 des 188 du 41 sont observées au compteur prévu. Le 41 est encore en combat à 16 971 sur l’oracle. Aucune équivalence intégrale des combats n’est établie.

Pour le 28, même état de carte après le tirage (64e8a466aed5635c), puis retour au dortoir à 18 546 sur EUR. Le premier rejeu à compteurs fixes ne sauvegarde pas. Une seconde lecture EUR conserve les commandes jusqu’à 18 479 puis ancre la séquence de sauvegarde sur l’entrée au dortoir, première direction à +414 sur les deux moteurs. Cette correspondance est postérieure au tirage. Les deux copies EUR de génération 84 passent les CRC. Sur 6 924 octets décompressés, seuls six diffèrent. Le temps de jeu varie de 669 images et le champ StoryRequest.script à 0x81c vaut 0x023671d0 sur EUR et zéro sur PC. Le type natif contient un identifiant sur 32 bits, jamais une adresse hôte. Aucun octet masqué, aucun changement proposé. Même bilan, équipement, inventaire et solde. Les supports bruts diffèrent.

## Tournoi et recette physique

Aucune sauvegarde DS authentifiée proche de la finale identifiée. Les 1 850/1 880 états historiques concernent le début du tournoi. g127, chapitre 44/1, appartient à une progression PC assistée. Les quatre manches gagnées du g128 historique utilisaient une aide au résultat. Le [générique déjà comparé](solo-ending.md) partait d’un état préparé.

Trois stratégies Linux sans aide depuis g127 perdent le premier match 0–2. La première garde le deck de départ. La deuxième ajoute par l’éditeur les cartes possédées 4219, 6589 et deux 4453. La troisième joue davantage en défense avec ces 44 cartes et atteint le tour 17 de la seconde manche. Le second match, la victoire finale, la transition naturelle vers le générique et l’écriture Clear restent à démontrer. Pas de nouvelle campagne.

Le [guide Windows](solo-final-windows.md) accompagne le PE du checkpoint. Sur Wine hors réseau, gx-duel.exe --play a repris la sauvegarde après puzzle, quatre scènes en 1 692 images, zéro écart de commandes, sortie normale et sauvegarde inchangée. Test silencieux. Le clavier, la souris, le DPI, la sortie audio réelle et la stabilité sur Windows physique restent à contrôler. Aucune nouvelle certification visuelle ou sonore.

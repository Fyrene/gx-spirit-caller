# Tenue et disque du solo EUR

Lot local sur annexes/solo-7c5ea552a à partir de a8e8e2348.
Les deux donneurs sont accessibles. Les deux victoires ont été obtenues
aux commandes du jeu. Aucune des deux ne donne l’objet demandé.

| Mesure | Tenue, objet 3 | Disque, objet 17 |
|---|---:|---:|
| Duelliste EUR | 28 | 41 |
| Source de campagne | g082, 27/4 | g085, 29/1 |
| Génération sur copie | 83 | 86 |
| Images par cible, démarrage inclus | 82 201 | 58 409 |
| Dernier tour dans le journal | 29 | 17 |
| Premier relevé des LP adverses à zéro en combat | 77 484 | 53 979 |
| LP du joueur | 4 000 | 4 100 |
| Retour carte | 78 813 | 55 395 |
| Retour dortoir | 80 551 | 56 759 |
| Fin de sauvegarde, PC de script 30 | 81 330 | 57 538 |
| DP avant et après | 129 894 → 130 078 | 130 374 → 130 657 |
| Tirage et seuil exclusif | 72 ≥ 20 | 82 ≥ 5 |

## Ce qui bloque l’équipement

Sur chaque support de départ, le donneur concerné a zéro duel enregistré,
aucun objet déjà remis, et le joueur n’a pas d’esprit actif. Le compteur
des victoires de ce seul donneur passe de 0 à 1. Les bits givenItems
restent à zéro et le mot à 0xa68 reste 0x00010001, soit la tenue et le
disque de départ. Le vestiaire ne peut proposer le nouvel objet.

StoryEvent_CheckDuelist demande un tirage strictement inférieur à
Duelist_GetClosetItemChance. L’échelle EUR va de 0 à 100 inclus.
Sur ces deux rencontres les chances sont de 20/101 et 5/101.
L’observation Linux du tirage déjà effectué à l’entrée du calcul du
seuil a conservé la valeur de retour originale. Elle concorde avec les
états enregistrés dans la trace de carte aux images 78 870 et 55 440.
Ces deux images sont propres à ces parcours. Le calcul du seuil augmente
avec le nombre de duels et certains esprits. Les chiffres ci-dessus ne
sont donc pas des probabilités fixes pour toute la campagne.

Les deux itinéraires totalisent 140 610 images par cible, environ
39 minutes à 60 images par seconde. Relire les mêmes commandes sur la
même sauvegarde redonne le même tirage. Changer les rencontres et
enchaîner les victoires jusqu’à obtenir les deux objets demanderait une
campagne de répétitions aléatoires. Elle n’a pas été lancée. Aucune
modification du hasard, de l’inventaire ou du résultat du combat.
Les 19 attributions en mémoire du lot précédent restent une preuve
distincte. Aucune réception, sélection ou persistance d’un équipement
nouvellement gagné n’est validée ici.

## Oracle EUR

> Mise à jour de l’audit [RNG solo](solo-rng.md). Ce premier essai envoyait les
> boutons avec un compteur de retard. Après synchronisation, les positions,
> le premier joueur et la main initiale concordent. Les résultats après la
> distribution restent hors de cette comparaison.

Le cœur DeSmuME 2015 a repris les deux mêmes supports. Pour g085 à
l’image de jeu 2100, la carte native présente le 41 en (312,104),
le 69 et le 70. La carte DS ne présente que le 69 et le 70. Pour g082
à 4800, le 28 se trouve en (264,104) sur le port et en (216,72) sur DS.
Le déplacement ajusté sur DS permet de lancer le duel, mais le joueur
commence sur DS et l’adversaire commence sur PC. La première main diffère
aussi. L’oracle s’arrête à ces divergences. La cause de la différence
de placement et de distribution n’est pas déterminée. Aucune équivalence
du tirage ou de la sauvegarde finale avec la DS n’est revendiquée.

## Reproduction

Les témoins proviennent de la chaîne de campagne décrite dans
solo-campaign-0fa037.md, qui comporte des résultats accélérés en amont.
Les deux nouveaux duels utilisent title-run depuis le démarrage complet,
sans accélération du combat. Les fichiers solo_belt.txt et solo_disk.txt
ne contiennent que les commandes du joueur (image de début, masque de
boutons, durée). Les images source sont vérifiées par SHA-256 et utilisées
en lecture sur des copies de progression indépendantes.

Depuis le répertoire de tests muni de direct et des ressources locales,
avec native/tests et native dans PYTHONPATH, dans le contexte Wine
hors réseau déjà configuré pour la campagne, utiliser un nouveau dossier
relatif. Le mode --verify contrôle les journaux et sauvegardes sans rejouer.

```sh
python3 -B -m solo_donors "$ROM" "$C" donors
python3 -B -m solo_donors "$ROM" "$C" donors --verify
```

## Contrôles sur la branche

Les quatre relectures complètes avec rendu ont abouti. La durée observée
par exécution se situe entre 428 et 794 secondes sur cette machine.
Les journaux normalisés concordent par paire. Les deux copies internes
par génération passent les CRC. Chaque sauvegarde de 262 144 octets est
identique entre Linux et Win64 sous Wine hors réseau, et identique à la
copie du relevé de seuil sur Linux.

| Route | SHA-256 du support de sortie commun |
|---|---|
| Tenue | f71edce042253a4d756197d533790a7ba2cc3815d11be0123a86d639d53a3ee1 |
| Disque | d172891fc7731b60391bc101a7e0f0bd320cfc2be9be0abcf3a60ad340018129 |

Le premier contrôle du disque lancé à la fin de Wine avait aussi ouvert
le fichier Linux en cours d’écriture. Le contrôle final a porté sur les
fichiers fermés uniquement. Les quatre rechargements croisés de 1 200
images en processus neufs retrouvent la carte à 586 et les soldes attendus
sans réécrire le support.

Les deux reprises supplémentaires du binaire de distribution Win64 par
`gx-duel.exe --play` sous Wine hors réseau utilisent les sorties Linux.
Chacune retrouve la carte avec quatre scènes en 1 692 images, zéro écart
de commandes, fermeture normale et support inchangé. Le son est désactivé.
Aucun test sur Windows physique. Aucun changement de code de production.

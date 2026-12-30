# Fidélité audio du solo EUR

Branche locale `audio/fidelite-solo-13641f468`, issue du checkpoint visuel `13641f468`. Le [bilan initial](audio-solo.md) décrit le lecteur de départ. Le [relevé par symbole](audio-eur.tsv) est actualisé.

## Résultat mesuré

Les chiffres comptent des entrées de calcul ou des paires stéréo, jamais des morceaux. La référence de calcul est le code local DeSmuME 2015 `af397ff3d1f208c27f3922cc8f2b8e08884ba893`, avec les fonctions C EUR pour les commandes, les tables et les filtres. Ce banc ne mesure pas une sortie analogique DS.

| Contrôle | Unité | Écarts avant | Écarts après |
|---|---|---:|---:|
| Panoramique mono | 8 impulsions signées × 128 positions | 1 007 / 1 024 | 0 / 1 024 |
| Prédicteur ADPCM | 3 états initiaux × 16 codes × 89 index | 1 522 / 4 272 | 0 / 4 272 |
| Index ADPCM | mêmes entrées | 0 / 4 272 | 0 / 4 272 |
| Volume STRM | 128 niveaux × 256 valeurs PCM8, archive à 127, fondu neutre | 31 718 / 32 768 | 0 / 32 768 |
| Différence stéréo | deux blocs de 1 536 paires | 7 / 3 072 | 0 / 3 072 |
| Retour croisé | deux blocs de 1 536 paires | 206 / 3 072 | 0 / 3 072 |

Les fonctions locales de l’oracle ont servi à établir les valeurs attendues hors du port. Les vérifications intégrées utilisent des impulsions, des valeurs numériques et deux empreintes agrégées. Aucun fichier sonore produit.

- Le panoramique applique le gain du canal sur 7 bits, avec 127 à l’unité. Au centre, une impulsion de 16 384 donne 8 064 à gauche et 8 192 à droite. Les pistes séparées reçoivent les décalages de `Sound_SetPan` sur les masques 1 et 2. Parmi les 205 définitions, 27 portent le drapeau correspondant, dont une passe par le lecteur simple.
- Le lecteur STRM redistribue les deux plans selon `Sound_UpdateStreams`. Avant correction, déplacer la balance supprimait une contribution au lieu de l’envoyer dans l’autre canal. La commande de rampe reprend `Sound_StartRamp` et `Sound_StepLinearRamp`. Les autres poignées reçoivent directement la position. Le port conserve la prise en compte immédiate d’une commande de durée nulle.
- Le volume des flux reprend les tables EUR et `SND_CalcChannelVolume` compilés directement. La référence applique les divisions de canal de `SPU.cpp` et le multiplicateur de `SPU.h`. L’écart maximal sur la mire passe de 525 à 0 unités PCM16. Le niveau d’entrée logiciel combine toujours gain, catégorie et pause. Une rampe simultanée de plusieurs paramètres n’est pas certifiée.
- L’ADPCM arrondit une seule fois la magnitude avant le signe et sature jusqu’à −32 768. Avec les calculs de référence substitués uniquement dans un banc isolé, l’empreinte prévue des 101 effets passe de `e7ccaebe` à `50da8f37`. La production sur les deux cibles donne cette seconde valeur pour 2 776 576 échantillons, durée inchangée.
- La capture traite les sorties en place. `Sound_SetCaptureEffect`, `Snd_StartCaptureEffect` et `NNSi_SndCaptureStart` donnent 0x3000 octets divisés en deux canaux PCM16 et deux blocs. Seules les valeurs traversant la frontière de bloc sont saturées dans l’historique. Les tailles des écritures ALSA et WinMM n’introduisent plus de frontières. Le test appelle directement les deux fonctions C EUR sur les mêmes données. Le délai en échantillons est préservé. À 22 050 Hz, il dure plus longtemps qu’à la fréquence de capture demandée de 32 000 Hz sur DS.

## Couverture et limites

L’inventaire par préfixe reste à 305 entrées, dont `SequenceEdgeHandle_` est une fonction graphique. Sur Linux et Win64, 17 fonctions C amont, 13 adaptées, 241 mutualisées et 34 hors besoin solo. Les archives passent de 38 à 39 exports de la liste, dont un graphique. Les 26 noms référencés sont fournis. Le décompte ne mesure pas l’équivalence acoustique.

| Famille | Preuve et portée |
|---|---|
| Horloge et événements | Tempo, attente, sous-programme, boucle, découpage des tampons et durée de lecture sur impulsions. Les contrôles natifs restent à 60 Hz. Le chemin silencieux avance au rythme des images logiques. La sortie active dépend du périphérique. |
| Allocation | Priorité inférieure refusée, priorité égale, remplacement du même identifiant, place libre, huit lecteurs de flux et réservation de capture. 24 canaux de synthèse logiciels, sans équivalence démontrée avec la contention matérielle. |
| Enveloppe et modulation | Attaque, décroissance, maintien, relâchement, boucle et modulation de panoramique contrôlés sur le modèle natif. Courbes, phase et gain des séquences restent approximatifs. |
| Rééchantillonnage | PCM8, PCM16 et ADPCM, conservation de l’échantillon courant, impulsions à un cinquième du débit de sortie. Neuf flux locaux à 32 728 Hz terminés après 3 350 501 paires en sortie au total. Pas de reproduction des minuteries matérielles. |
| Mixage et transitions | Saturation, mono, gain maître, volume de piste, pause, reprise, arrêt, fondu croisé, ordre de sélection et lecture différée. Le contrôle des 205 identifiants passe avec le pilote d’observation. |
| Ressources | 40 séquences, 101 effets simples, 55 composés et 9 flux accessibles, aucun indisponible. Ce contrôle d’ouverture ne parcourt pas toutes les commandes. |
| Réverbération | Aucun démarrage identifié dans le solo. Le retour croisé est un filtre distinct. Réverbération matérielle et atténuation surround ARM7 non validées. |
| Sorties | Deux cycles d’ouverture, alimentation et fermeture par cible, ALSA null et WinMM sous Wine hors réseau. Pas de mesure de latence ou d’écoute sur Windows physique. |

## Reproduction et non-régression

Depuis `native`, `tests/effect_audio.mk` fournit `audio-dsp`, `audio-synthetic`, `effect-audio` et les exécutables `effect-device`. Le contrôle `python3 tests/audio_inventory.py` lit les deux archives. Exécuter Wine isolé du réseau. Le banc DSP vérifie aussi sous Linux les opérations indéfinies avec pièges du compilateur. La bibliothèque ASan système était indisponible.

Les empreintes DSP utilisent un accumulateur 32 bits initialisé à 2166136261, XOR puis multiplication par 16777619 par entier. Pour `2943f0fe`, parcourir les états −32768, 0, 32767 puis les codes et index croissants, incorporer le prédicteur ramené sur 16 bits puis l’index. Pour `8fc67105`, parcourir les niveaux croissants puis les valeurs de −128 à 127, incorporer chaque sortie sur 16 bits.

Les deux LCD comparés par SHA-256 au checkpoint visuel donnent 2 088 paires catalogue, 5 050 duel et 7 078 boutique, soit 14 216 paires inchangées par cible. Les journaux logiques normalisés et les sauvegardes concordent. Ce contrôle porte sur la conservation du rendu PC. Le lancement `gx-duel.exe --play` sous Wine hors réseau a utilisé la stéréo et une copie de progression sur 1 692 images et quatre scènes.

Le prochain contrôle utile est une mesure des niveaux et des instants d’attaque et de relâchement sur impulsions avec le pilote de séquence ARM7. Sur Windows physique, vérifier le routage gauche/droite, les ruptures lors de la reprise et la latence des événements avec le véritable périphérique.

# Audio solo EUR — durée des filtres de capture

Dernier contrôle depuis `5942364fe` sur la branche locale `audio/fidelite-solo-13641f468`. Il complète les [mesures de mixage](audio-fidelity.md), le [bilan des commandes](audio-controls.md) et le [tableau des fonctions](audio-eur.tsv).

## Fréquence et décision

Le jeu demande 32 000 Hz dans `src/main/Snd_StartCaptureEffect.c`. Dans `NNSi_SndCaptureStart.legacy_sp3.c`, la division entière de 0xffb0ff par 32 000 donne 523. La présence du rappel de capture entraîne un arrondi au multiple de 32, soit 512. Cette valeur est transmise aux deux canaux. La fréquence effective déduite des sources vaut donc 16 756 991 / 512 = **32 728,498046875 Hz**. C’est une référence de calcul. Aucune mesure sur une console physique n’a été faite.

Le port garde ses sorties PCM16 à 22 050 Hz. Dans `native/pc/effect_audio.c`, le même traitement précède ALSA et WinMM. Les retards de 2 et 24 périodes de capture valent 1,34744955 et 16,16939461 périodes de sortie. Le filtre interpole uniquement le retour retardé entre deux entrées de l’historique. La voie directe reste intacte. La phase du bloc de 1 536 paires, soit 46,931576 ms, avance au même rapport rationnel. Elle garde le reste entre écritures. Aucune minuterie DS simulée.

## Résultats sur impulsions

| Premier retour | Avant en µs | Cible EUR en µs | Linux et Win64 en µs |
|---|---:|---:|---:|
| Différence stéréo | 90,702948 | 61,108823 | 61,108277 |
| Retour croisé | 1 088,435374 | 733,305878 | 733,304989 |

Le banc `native/tests/audio_dsp.c` mesure le centre temporel du premier retour sur le canal opposé. Une impulsion de 32 000 unités laisse une somme de 32 000 en valeur absolue pour la différence et de 8 000 pour le retour croisé. Le test exige la conservation de cette somme et un écart du moment limité à l’arrondi du coefficient sur un demi-pas PCM. L’interpolation linéaire répartit le signal sur deux échantillons et peut modifier les hautes fréquences et les échos successifs. Les valeurs du tableau ne mesurent ni la première valeur non nulle ni la latence du périphérique.

- Pour chaque filtre, les blocs de 1, 7, 23, 24, 256, 367, 368, 509 et 4 096 paires donnent les mêmes sorties, y compris un passage saturé autour d’une frontière de capture.
- À la fréquence de référence, les deux fonctions C EUR donnent exactement les mêmes 6 144 paires que le noyau commun. Au débit PC, les impulsions passent aussi par le point d’entrée stéréo `pc_audio_stereo`.
- Sur 600 appels silencieux, le banc relève la progression de la phase de capture après chaque appel. Les 221 140 paires et le reste de 31 720 520 / 33 513 982 paire correspondent à la durée logique attendue. Il ne s’agit pas d’un comptage au convertisseur physique.
- Les deux compilations passent les bancs `audio-dsp`, `audio-controls` et `audio-synthetic`, ainsi que les tests silencieux ALSA null et WinMM sous Wine hors réseau. Le banc DSP Linux passe également avec les pièges du compilateur pour comportement indéfini.

## Portée de la clôture

Cette passe a utilisé exclusivement des signaux synthétiques et du silence. Aucun fichier sonore produit. Le jeu et le banc sur ressources réelles ont été recompilés. Les 14 216 paires d’écrans par cible, les sauvegardes identiques et le lancement du jeu sur 1 692 images restent les mesures de `5942364fe`. Aucun parcours du jeu rejoué ici. Le correctif intervient après le mixage sans changer le nombre de paires, les curseurs des voix, les règles ni les sauvegardes.

Le contrat de durée est vérifié sur les deux cibles. Les courbes d’enveloppe et de modulation du pilote ARM7, l’arbitrage exact des voix en conflit, l’atténuation surround matérielle et l’écoute sur Windows physique restent non attestés. Pour la suite, les tests utiles sont une comparaison de phases ADSR sur impulsions avec le pilote ARM7 et une mesure de latence, reprise et routage stéréo sur un vrai périphérique Windows.

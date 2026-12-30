# Audio solo EUR — commandes du lecteur

Suite du [premier lot](audio-fidelity.md) sur `audio/fidelite-solo-13641f468`, base `e807de80c`. Tests audio sur données synthétiques en mémoire. Aucun signal musical extrait ni exporté.

## Résultats

| Témoin | Avant | Après, Linux et Win64 Wine |
|---|---|---|
| Piste 1 coupée avant son ouverture, impulsion sur deux pistes | 16 128 / 16 384 gauche et droite | 8 064 / 8 192, seule la piste 0 reste audible |
| Catégorie de 127 à 0 en quatre pas, après quatre blancs et une mise à jour | 127 | 95 |
| Même catégorie après lecture de 1 024 échantillons sans mise à jour | 63 | 95 |
| Arrêt sur deux pas suivi d'une commande de niveau | Statut 0x13 persistant après deux pas et lecture | Statut 0 après le second pas, même sans lecture |
| Impulsion de 16 384, niveaux initiaux et de fondu de 0 à 127 | 15 683 écarts avec le calcul en dixièmes de dB sur 16 384 | 0 sur 16 384 |
| Volume de piste | Coefficient linéaire | 128 commandes sur 128 concordent |
| Changement de cible pendant un fondu | Interpolation au fil des échantillons | 12 pas sur 12 conformes au lecteur EUR |

Le test `audio-controls` compile les sources EUR `NNSi_SndPlayerMain`, `NNS_SndPlayerMoveVolume` et `Snd_SetHandleTrackVolume` dans le banc. Il fournit un seul lecteur prêt, une liste et des sorties de commandes simulées. Les comparaisons portent sur le niveau demandé par l’ARM9, avec groupe et volume supplémentaire neutres. Pour le comptage des impulsions, le banc compare la formule linéaire de départ et le nouveau calcul au niveau EUR converti avec `SND_CalcChannelVolume` et les gains du premier lot. Les deux utilisent les mêmes tables. Cette vérification ne mesure pas une sortie DS physique.

## Contrats corrigés

- `Sound_UpdatePlayback` pilote les contrôles du mélangeur attaché. Une mise à jour avance les rampes d'un pas. Le nombre de blancs borné de 1 à 4 reste utilisé pour le délai de répétition. La taille des blocs ALSA ou WinMM ne décide plus de la fin d'un fondu. Le séquenceur, les curseurs PCM, l’enveloppe et la modulation restent pilotés par l’échantillon.
- Les fondus des séquences reprennent directement les quatre fonctions C EUR `NNSi_SndFaderGet`, `Set`, `Update` et `IsFinished`. Un changement de cible conserve la fraction courante. Une demande de volume ultérieure ne désarme plus un arrêt. Les flux conservent leurs rampes propres.
- Les 16 commandes de niveau d'une séquence existent dès sa préparation. L’ouverture d’une piste conserve sa rampe. Le mélangeur applique les niveaux initial, de fondu et de piste en dixièmes de dB aux séquences. Le chemin rapide des effets simples, la catégorie et la pause conservent leurs facteurs logiciels.
- Les lecteurs SSEQ et SSAR transmettent désormais la priorité de canal du champ à l’offset 7. `Sound_StopEntry` abaisse cette priorité à zéro lors du fondu. Le code PC conserve la priorité de définition qui sert à choisir une entrée du jeu. À priorité de piste égale, il départage les voix par priorité de canal puis par enveloppe. Une mire remplit les 24 voix, refuse un canal à 40 face à 80, puis l’admet après abaissement à zéro. Ce test contrôle la règle native. La pondération ARM7 en cas de priorités de piste et de canal contradictoires reste inconnue.

Le [tableau par symbole](audio-eur.tsv) garde son périmètre historique de 305 noms, 39 exports, 26 noms référencés et aucun fournisseur manquant. Le préfixe interne `NNSi_Snd` ne fait pas partie de cette sélection. Les quatre fonctions de fondu ci-dessus sont vérifiées séparément dans les deux archives, parmi les 26 fonctions internes de ce préfixe relevées dans les symboles ARM9 principaux.

## Validation et limites

Depuis `native`, les cibles de `tests/effect_audio.mk` sont `audio-controls`, `audio-synthetic` et `audio-dsp`. Les exécutables Win64 ont tourné dans Wine isolé du réseau. Le nouveau banc de contrôles a également passé les vérifications de comportement indéfini du compilateur Linux avec arrêt sur anomalie.

Les contrôles couvrent l’attaque, la décroissance, le maintien et la libération sur impulsions, le retard de modulation, les destinations hauteur, amplitude et panoramique, une rampe de hauteur négative, les formats, les boucles et la pause. Il s’agit d’invariants internes. Le code EUR disponible contient les commandes ARM9. Le mélangeur de l’oracle DeSmuME reçoit les registres de canal déjà calculés. Il manque une référence du pilote ARM7 entre ces deux points. Les courbes et vitesses ADSR, la phase du modulateur et l’arbitrage exact des canaux ne sont donc pas certifiés. Le prochain témoin utile serait une mesure agrégée sur impulsions synthétiques avec ce pilote, en relevant les durées des phases et les plages de gain, hauteur et panoramique.

Les trois parcours silencieux ont conservé leurs empreintes des deux écrans face à `e807de80c` sur chacune des cibles. Le catalogue compte 2 088 paires, le duel 5 050 et la boutique 7 078, soit **14 216 paires inchangées**. Les sauvegardes des trois parcours sont identiques octet par octet. Le lancement silencieux de `gx-duel.exe --play` sous Wine a parcouru 1 692 images et quatre scènes sans écart d’entrée. Le banc de ressources locales du premier lot a été recompilé et son contrôle de fin de fondu adapté au pas explicite. Seul le témoin synthétique correspondant a été rejoué. Les 101 effets et les neuf flux du premier lot ne constituent donc pas une nouvelle mesure sur ce commit. L’écoute, la latence et la reprise sur Windows physique restent à contrôler séparément.

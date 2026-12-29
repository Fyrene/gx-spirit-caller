# Port audio du solo EUR

Le code audio est isolé sur `audio/solo-9de6be814`. Les changements du lecteur
sont dans `c530d55e5`, ceux de la sélection musicale dans `65535e4a6` et le
contrôle des voix actives dans `6dd6874a1`. Le checkpoint `migration/solo-0fa037`
reste à `9de6be814`.

## Décompte

Le [tableau par fonction](audio-eur.tsv) reprend chaque adresse EUR, le
segment, le symbole, le rôle, l’état, l’export dans les deux archives,
l’implémentation et le contrat retenu. Le relevé compte 304 fonctions dans
le fichier de symboles principal et une en ITCM.

| Préfixe | Total | C amont | Adapté | Natif partagé | Hors besoin solo | Exporté |
|---|---:|---:|---:|---:|---:|---:|
| Sound_ | 148 | 16 | 13 | 106 | 13 | 35 |
| Snd_ | 37 | 0 | 0 | 35 | 2 | 1 |
| Seq | 2 | 0 | 0 | 1 | 1 | 1 |
| NNS_Snd | 65 | 0 | 0 | 58 | 7 | 1 |
| SND_ | 45 | 0 | 0 | 37 | 8 | 0 |
| SNDi_ | 8 | 0 | 0 | 5 | 3 | 0 |
| **Total** | **305** | **16** | **13** | **242** | **34** | **38** |

Les 187 premières fonctions et les 118 fonctions SDK sont un comptage par
préfixe. `SequenceEdgeHandle_` est une fonction d’animation 2D appelée par
`NNS_G2dTickAnimCtrl`. Elle reste comptée et compilée. `SeqDisposeCallback`
libère bien une séquence audio. Le périmètre sonore réel contient donc
304 fonctions, dont 33 sans besoin distinct dans ce solo.

* **C amont** désigne un corps C inclus ou compilé directement depuis
  `src/main`. On y trouve les rampes, le tirage aléatoire audio et des relais.
* **Adapté** désigne les interfaces de gestion reprises avec des types et
  références natifs. Le gestionnaire conserve des pointeurs de voix stables.
  Les identifiants entiers ne contiennent jamais une adresse x64.
* **Natif partagé** rattache le besoin de l’appelant à un composant commun.
  Plusieurs opérations de chargement deviennent un seul emprunt de données
  vérifié. La file ARM7 n’est pas simulée. La colonne export est indépendante.
* **Hors besoin solo** identifie un chemin matériel supprimé, une condition
  absente des définitions EUR ou une fonction étrangère au son. Cette
  conclusion porte sur le port solo observé et ses ressources locales.

Aucune ligne ne reste sans affectation. Les 38 exports incluent l’animation
2D. Les 24 noms référencés par les objets ont chacun une définition unique
sur Linux et Win64. Ce contrôle de liaison ne mesure pas la fidélité du son.

## Fonctionnement

Le jeu ouvre les deux SDAT de sa cartouche locale. Les enregistrements,
fichiers et échantillons restent dans leurs blocs d’origine. La lecture
utilise des offsets de fichier et des vues bornées. Aucun fichier musical
n’est créé pendant la compilation ou l’exécution.

Le gestionnaire dispose de quatre emplacements musicaux et de 24
emplacements d’effets, dont huit pour les flux. La capture réserve un
lecteur de flux. Les entrées SSEQ et SSAR partagent un ordonnanceur de
16 pistes par séquence et 24 canaux de synthèse au total. Le lecteur
rapide reste utilisé pour les effets simples. La sélection des pistes
pendant un fondu suit l’ordre d’arrivée. L’attribution des voix tient
compte de la priorité, du slot demandé et des limites de répétition.

Les banques SBNK gèrent l’instrument direct et les sélections par plage
ou par seuil. Les SWAR utilisent le prédicteur ADPCM sauvegardé au retour
de boucle. Le lecteur accepte aussi les échantillons PCM8 et PCM16.
Les neuf flux STRM EUR ont un bloc PCM8 stéréo sans boucle. Le port conserve
une phase rationnelle, des rangées de 512 échantillons et un suivi de réserve.
La pause gèle les curseurs résidents. Une demande différée peut démarrer
directement quand le chargement est déjà terminé.

Le fil de jeu alimente les tampons stéréo PCM16 à 22 050 Hz. WinMM garde
les blocs en vol. Le lecteur Linux peut envoyer les trames à ALSA et
conserve les trames partiellement écrites. Le mode silencieux avance le
même mélangeur au rythme de l’affichage. La sortie WinMM est activée
par défaut avec `--play`. `GX_TEST_SFX=0` coupe le périphérique.

## Vérification reproductible

Dans `native`, avec la chaîne Win64 et le lanceur Wine hors réseau
configurés, les commandes suivantes ne nécessitent aucune donnée musicale.

```sh
make -f pc/release.mk all windows release-windows
make -f tests/effect_audio.mk audio-synthetic
make -f tests/effect_audio.mk build/direct/host/effect-device
GX_ALSA_DEVICE=null build/direct/host/effect-device
make -f tests/effect_audio.mk effect-device
python3 tests/audio_inventory.py build/direct
```

La cible reproductible `release-windows` requiert `SOURCE_DATE_EPOCH`.
L’inventaire Python lit les symboles et lance `nm` après compilation.
Le jeu n’en dépend pas.

Le test synthétique met en mémoire des impulsions diagnostiques. Il
contrôle neuf combinaisons de format et de banque, deux pistes, les
appels et répétitions, le décodage ADPCM, la continuité entre blocs,
la fin de voix, le tempo et la hauteur, la pause, le panoramique, les
gains, les fondus, les huit lecteurs, la saturation et les quatre modes
de capture. Les tests de périphériques envoient du silence.

## Portée des résultats

Les compteurs d’ouverture sont fournis par `GX_AUDIO_INVENTORY=1` dans le
lecteur de jeu. Le contrôle parcourt les définitions et vérifie les
références d’ouverture. Il ne rend pas les 205 ressources en entier.
Les instruments, commandes et boucles rencontrés en cours de jeu sont
résolus à la demande. Le pilote de test signale une erreur de séquence
au lieu de valider seulement la sauvegarde.

Les enveloppes, la modulation, les courbes de gain et le partage des
canaux sont des approximations logicielles. Les octets de piste 25 et 26
sont conservés sans interprétation acoustique inventée. Aucun appelant
solo identifié ne demande de valeur non nulle. L’atténuation matérielle
de sortie et la réverbération DS ne sont pas reproduites. La latence
dépend de la cadence de rendu. La validation ne couvre ni l’écoute sur
Windows physique ni l’équivalence acoustique avec la console.

## Mesures du lot

Les deux compilations ont utilisé une archive Git de `6dd6874a1` sans
répertoire Git et sans récupération de sources historiques. Les fichiers
de dépendances donnent 3 535 sources C amont par cible, soit 15 de plus
qu’au checkpoint. Le seizième corps audio direct était déjà inclus par
`io_clock.c`. Les exécutables Linux de campagne et Win64 de distribution
sont identiques octet pour octet à ceux du worktree correspondant.

| Contrôle | Linux | Win64 sous Wine hors réseau |
|---|---|---|
| Ouverture des définitions par le jeu | 205/205 | 205/205 |
| SSEQ, effets simples, effets composés, STRM | 40, 101, 55, 9 | 40, 101, 55, 9 |
| Impulsions et banques | 9/9 | 9/9 |
| Ouverture, alimentation et fermeture | 2 cycles ALSA null | 2 cycles WinMM |
| Jour 3, génération 5, cinq résultats accélérés | 27 600 images | 27 600 images |
| Reprise de la génération 128 | 1 692 images | 1 692 images |
| Témoins liés des cinq corrections solo | Réussis | Réussis |

Les deux relectures du jour 3 retrouvent le journal de référence hors fins
de ligne, les 2 870 DP et la sauvegarde de génération 5 octet pour octet.
Le témoin vérifie aussi l’absence d’erreur du séquenceur.

La fenêtre de distribution lancée avec `--play` et la stéréo activée
retrouve les quatre transitions avec zéro écart de commande. Son journal
de fenêtre et la sauvegarde de 262 144 octets correspondent exactement
au checkpoint. Un avertissement PulseAudio a été observé pendant la
première passe Wine. Les contrôles WinMM isolés et la reprise ont réussi.

Sur Linux, les mêmes impulsions passent aussi avec le contrôle des
comportements indéfinis de GCC en mode arrêt immédiat. L’environnement
ne fournit pas la bibliothèque d’exécution AddressSanitizer. Aucun
résultat ASan n’est revendiqué.

L’inventaire historique conserve 1 487 justifications, 112 restaurations
et 28 écarts ouverts. La passe audio n’a pas rejoué les 128 générations
de la campagne ni relancé les cas exclus.

Empreinte SHA-256 du binaire Win64 de distribution compilé pendant cette passe

`1017206fe501cdfbb29cbf29a1fe0a3ddf7dbac9393f1bcef2fb7bd37d66f458`

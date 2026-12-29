# Textures compressées et transparence du plateau EUR

Base locale `c88479eed`. Le seul repère de diagnostic est le compteur 4 200 de disk, progression g085. L'oracle reste DeSmuME 2015 SoftRasterizer, un cœur, résolution native, sans filtre. Le lot utilise les boutons de solo_visual au compteur logique. Aucun changement de cadence.

## Ce qui est observable

La sérialisation locale restitue le même bloc 90 de 1 001 828 octets que le témoin précédent. Elle expose les commandes, les registres et un bloc 91 de 8 680 octets. L'oracle fournit les écrans composés. Aucun historique de fragments ni tampon brut 3D exploitable n'a été identifié dans ces traces. Le module installé est dépourvu de symboles de débogage et d'interface de lecture des fragments. Aucune valeur intermédiaire EUR n'est présumée observée.

Sur PC, une sonde temporaire a suivi 79 902 écritures de fragments, couvrant les 49 152 pixels. Elle a relevé l'ordre, les identifiants, les profondeurs, les coordonnées, le texel, la couleur du fond et le résultat de fusion. Pour contrôler le diagnostic, conserver les 7 523 positions où la composition initiale diffère du tampon brut et substituer le nouveau tampon aux autres positions reproduit exactement l'empreinte LCD obtenue au rejeu complet. Cette vérification hors production ne remplace pas le rejeu. Les deux traces PC ont les mêmes positions, le même ordre, les mêmes profondeurs, attributs, UV et alpha.

## Première différence isolée

Au point (34,65), le fragment opaque 57 écrit à profondeur 119 118. Le fragment 58 à profondeur 88 690, alpha 9, utilise le texel (68,5). Le vert du fond vaut 37 sur six bits. Le vert de la source modulée en blanc passait à 52. Le mode 3 pondère en RGB8 puis ramène le résultat en RGB555. En répliquant le bit fort du canal de cinq bits, 26 devient 53 sur six bits. Le mélange donne alors (53 × 10 + 37 × 22) divisé par 64, soit 21 sur cinq bits au lieu de 20. Le mot RGB555 final passe de 8 842 à 8 874, valeur lue sur l'écran EUR.

La seule modification de production concerne block dans native/pc/texel.c. Elle conserve le RGB555 et change le bit bas destiné à la modulation pour les deux entrées interpolées du mode 3. Le calcul de fusion reste inchangé.

| Traitement du bit bas dans la sonde | Écarts haut | Dont texture 0x56430000 alpha 9 |
|---|---:|---:|
| Base | 5 405 | 2 130 |
| Demi-somme seule (mode 1) | 5 428 | 2 143 |
| Modes 1 et 3 | 3 187 | 32 |
| Pondérations 5/3 et 3/5 seules (mode 3) | 3 164 | 19 |

Sur les 8 399 positions du dernier groupe de texture 0x56430000, 2 111 pixels redeviennent exacts et aucun ne perd son exactitude. Sur tout le haut, 2 285 pixels sont corrigés et 44 deviennent différents. Le bas reste exact. La correction est étayée par la sortie EUR et par l'isolement de la variable sur PC. Elle ne démontre pas la représentation interne de l'émulateur.

Le test de rampe corrige l'ancienne attente du bit bas rouge (62 devient 63), contrôle séparément le RGB555 des deux pondérations et conserve la demi-somme à 62. Le test modifié échoue avec le décodeur précédent. Les unités visuelles passent sous Linux et Win64 Wine hors réseau.

## Limite restante

Les deux groupes translucides de texture 0x56d30200 présentent encore 1 994 écarts à alpha 9 et 928 à alpha 3. Leur attribuer une cause précise exigerait un oracle instrumenté capable de fournir, à quelques coordonnées, les fragments acceptés et rejetés, leur profondeur et les deux couleurs avant fusion. Cela demanderait une compilation instrumentée de la version épinglée et une vérification de ses écrans contre le binaire actuel. Le module installé ne donne pas ces informations. Aucun autre moteur n'a été substitué.

## Contrôles de parcours

Même procédure que solo-stable.md avec les quatre préfixes de 5 050, 7 078, 1 948 et 1 580 images. Le CSV compte les intervalles SCENES après exclusion des préambules. Les colonnes better et worse dénombrent les paires dont le total d'écarts diminue et augmente. L'intervalle board s'améliore sur 224/224 paires comparables, summon sur 339/339 et return sur 118/118. L'ouverture à 3 602 passe de 41 345 à 41 374 pixels différents en haut. Aucun plateau de board ne devient exact.

Empreintes SHA-256

- Linux title-run `6beddf84e1354703658427ac49af5f9a2f2cbace8588126edeab0604c2ffba85`
- Win64 title-run `48a3b2d63b6c867de313c4b6010de784bcdc6046d0b390c3275b2574d9fb939e`
- Win64 gx-duel `331b1f5596d2471a88816a0efbd3dc3cbd5046146954c8dc8eb00feb656620e2`

Les 15 656 compteurs par cible concordent entre Linux et Win64 Wine hors réseau sur les deux écrans. Les quatre journaux et sauvegardes de chaque cible sont identiques à la base. Le lancement fenêtré gx-duel --play a terminé normalement après 1 692 images, quatre scènes et zéro divergence signalée, sauvegarde inchangée.

Sur 6 291 compteurs retenus, 92 absents, 114 répétés et 2 exclus donnent 6 083 paires comparables. Les paires exactes passent de 4 082 à 4 088, six gains en boutique et aucune perte. Le total diminue sur 1 603 paires et augmente sur dix (une ouverture et neuf en boutique). Le haut passe de 24 024 952 à 19 577 717 pixels divergents cumulés. Le bas reste à 2 252 828. Windows physique et la totalité du jeu ne sont pas couverts.

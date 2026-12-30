# Éclairage, ordre des faces et profondeur du solo EUR

Base f929e3f16. Oracle DeSmuME 2015 af397ff3d1f208c27f3922cc8f2b8e08884ba893, SoftRasterizer à 256 × 192 sans filtre. Le critère est zéro différence RGB555 sur chacun des deux écrans. Les sondes locales restent hors production. Les contrôles utilisent le même parcours g085, le puzzle gagné et les quatre autres jeux d'entrées du lot précédent. Aucun changement de cadence, d'OAM, de règle métier ou de fichier de progression.

## Témoin naturel g085

Le rapprochement de diagnostic EUR 4200 et PC 4195 repose sur la phase du groupe 57. Il consomme les soumissions 4198 et 4193. Les matrices du groupe 56 divergent, les groupes 57, 58, 60 et 61 concordent. Les 3 233 sommets ont les mêmes empreintes de projection, positions locales, références de texture, palette et attributs de polygones. Les 121 écarts de l'écran haut initial ne décrivent que cette paire. Parmi eux 107 ont le même RGB555 brut de la 3D. Ces 107 positions du bandeau ne servent ni à recaler les images ni à juger la fidélité des sprites sur le reste de la séquence.

| Étape mesurée | Différences du haut | Hors des 107 positions |
|---|---:|---:|
| Base | 121 | 14 |
| Normales et éclairage diffus | 119 | 12 |
| Ordre et bords orientés | 113 | 6 |
| Expansion des texels | 110 | 3 |

* Éclairage. Les 634 commandes de normale du groupe 57 ont les mêmes valeurs brutes, matériaux, masques, directions, demi-vecteurs et couleurs de lumière. L'ancienne transformation perdait trois bits avant le produit scalaire. Sur la commande 137 (origine zéro), la normale passait à (1232, −3488, 1760) au lieu de (1237, −3485, 1761). Le premier calcul donnait 28 au lieu de 27. Corriger la normale seule laisse six divergences de couleur aux sommets, le produit scalaire seul en laisse sept. La conversion en douze bits fractionnaires avant la matrice et le décalage signé avant négation rétablissent les 634 couleurs. Les pixels (129,34) et (130,35) concordent.
* Ordre. À (111,36), deux triangles opaques partagent exactement la profondeur 221271 et les mêmes U et V. Le premier accepté porte la couleur 57 côté EUR et 63 côté PC. Le tampon rejette le second. Le tri par bornes verticales projetées, maximum puis minimum avant découpage, conserve l'ordre de soumission en cas d'égalité. En mode manuel les faces translucides conservent leur ordre. Les quatre conflits du groupe 57 sont résolus. Le moteur collecte les faces d'une seule lecture du flux et libère la liste après rendu.
* Couverture. À (226,51) le fragment 148188 gagne sur EUR. Le port ajoutait un fragment 145093 sur le lobe inversé d'un quadrilatère croisé. Les deux intersections sont à 226,178 et 225,932. Les permuter par minimum et maximum remplissait une portée vide. Le sens des arêtes détermine maintenant gauche et droite. Les deux pixels en cause concordent.
* Texture. À (103,58), l'objet 60 a les mêmes coordonnées (14,3125 et 12,2788), profondeur 122357 et couleur blanche. Le décodage donnait (9,0,3) au lieu de (9,1,3). L'oracle développe les textures non compressées en 2c+1 même pour zéro. Le chemin compressé conserve son interpolation propre. Les trois fonds sous le groupe 58 concordent.
* Les trois différences restantes à (169,9), (169,10) et (175,20) concernent le groupe 56. Quand on reprend PC 4200 à soumission identique à EUR, U passe de 179,179,182 à 180,180,183 et les trois texels concordent. Les profondeurs PC sont 941894, 944052 et 958347 contre 941894, 944053 et 958348. Ces deux écarts unitaires de W ne changent pas le gagnant observé. La pose du groupe 57 diverge alors. Aucun recalage du jeu.

## Puzzle et reflets

La première validation a fait apparaître une forte dégradation de l'ouverture. À 6770 et 6779, les changements de tri et de profondeur n'expliquent aucun changement de couleur dans les sondes isolées. Les soumissions 6768 et 6777 ont chacune 771 normales dans le groupe 57. Pour six appels à entrées égales, y compris la normale (0,3878,1292), le reflet donnait un niveau final de 30 contre 29. Le calcul du demi-vecteur négatif en virgule fixe, le décalage du carré avant doublement et la saturation sur douze bits reproduisent le calcul de l'oracle. Le test unitaire isole la frontière 3173/4096. Les autres normales peuvent dépendre de la pose. Cette comparaison ne suppose pas des poses identiques pour tout le groupe.

## Boutique et éditeur

Aux six compteurs 6422, 6423, 6582, 6583, 6630 et 6632, les empreintes des 40 sommets, matrices, positions transformées, textures, palettes et attributs concordent. La profondeur Z du port départageait à tort des polygones superposés. À (145,100) au compteur 6582, les identifiants 7 et 4 donnent 16642291 et 16642083 avant correction. L'oracle donne 16641536 pour les deux. Le premier gagne. Le calcul natif interpole maintenant le Z normalisé par incréments en simple précision puis compare le Z sur 15 bits étendu à 24. Le mode W reste distinct. Les six paires sont exactes, 718 pixels corrigés.

Les quatre paires boutique restantes ont les mêmes empreintes que lors de la [mesure des bascules](solo-shop-empty.md). À 6245, la fin de chargement reste partiellement attribuée. À 6360, la liste précédente et une bascule 2D interviennent pendant le balayage. À 6709, la palette change à la ligne 142. À 6991, le secondaire change de plans, de palette et d'OAM. L'éditeur conserve les 23 paires non exactes déjà mesurées, dont 11 fondus, 3 sélections de texture, 5 palettes et 4 transitions courtes partiellement attribuées. Une écriture pendant le balayage ne fournit pas une frontière native fiable. Aucune découpe artificielle de l'écran.
## Validation finale

Les compteurs avant et après proviennent des mêmes entrées et sauvegardes. Les chiffres de cette table comparent les deux écrans à compteur identique. Les résultats à pose décalée ci-dessus restent séparés.

| Parcours | Paires comparables | Exactes avant | Exactes après | Améliorées | Dégradées | Gain net de pixels |
|---|---:|---:|---:|---:|---:|---:|
| Duel g085 | 4377 | 2751 | 2751 | 1470 | 19 | 244050 |
| Puzzle | 12313 | 6192 | 6192 | 1492 | 447 | 215518 |
| Boutique | 833 | 823 | 829 | 6 | 0 | 718 |
| Éditeur | 741 | 718 | 718 | 0 | 0 | 0 |

Gain cumulé de 460286 pixels sur ces quatre populations. Les lignes par scène du CSV se recouvrent, elles ne doivent pas être additionnées aux totaux. Les nombres de l'éditeur et des quatre résidus de la boutique reposent sur les empreintes antérieures inchangées. Le courrier et la leçon sont contrôlés en non-régression. Les 35 456 paires des six parcours concordent entre Linux et Win64 sous Wine hors réseau, avec les mêmes journaux logiques et les mêmes sauvegardes finales que la base sur chaque cible.

Les présentations 4150–5049 de g085 consomment les mêmes 900 soumissions que sur la base, 899 avancées unitaires dont la séquence complète de 62 présentations de l'invocation. Le contrôle observe la sélection, indépendamment de la couleur. La paire au compteur 4200 conserve zéro écart en bas et passe de 3123 à 3112 en haut. Le plateau en mouvement reste très différent à compteur identique. Il subsiste des dégradations sur des paires déjà divergentes, notamment +236 en haut à 3748 lors d'une transition de chargement, sans preuve suffisante pour attribuer chaque pixel au seul timing.

Les tests visual-units et review-blank passent sur les deux cibles, y compris les mires de lumière, de couleur nulle, de profondeur, de tri, de quadrilatère croisé, de résidence et de publication atomique. Aucune temporisation ou commande propre à une scène dans le moteur. Le tri ajoute du travail et une allocation temporaire proportionnelle aux faces. La fluidité de la fenêtre sur matériel Windows reste à mesurer.

SHA-256 de title-run.exe 4f60536bab6e845c950b7e2496a426d2829a4dc9eb8846d8b9766c7c9f7469fb, de gx-duel.exe 82d8e79270229f48f58ef5e5263d52f13db4b90e60c1be50aab9749f5d9e415f et du lecteur Linux en flux 47dae8d1e905c2e9606401f52da445e52540df5f876e638fac1fbe4a23505de9.

Après correction des reflets, la fenêtre du puzzle 6762–6784 gagne trois pixels par rapport à la base. Au même compteur, 6770 revient à 25 585 et 6779 passe de 25 408 à 25 405. Les deux poses de contrôle EUR 7200 et 7201 face à PC 7196 et 7197 gardent respectivement 0/0 et 0/188 écarts haut/bas. À compteur identique, chacune de ces deux paires se dégrade d'un pixel en haut. Le pire sur le parcours puzzle est +373 à 8234. Le CSV changements contient les compteurs comparables du duel et du puzzle dont le nombre de différences change. Un delta positif désigne une dégradation. Les 466 dégradations nécessiteraient une attribution par pose avant toute correction supplémentaire. Le nombre de paires intégralement exactes reste de 1/1 615 dans la partie duel de g085 et de 1/6 100 dans celle du puzzle.

Le lanceur Win64 gx-duel.exe --play reprend Clear en 1 692 images et quatre scènes, zéro désaccord de touches et sauvegarde inchangée. Sur Windows physique, contrôler les temps de présentation en phase de duel et les coordonnées tactiles aux quatre coins après redimensionnement à 125 % de DPI.

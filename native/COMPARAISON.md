# Comparaison EUR de 0b004dd12 à 34a5ddd1a

Cette branche séparée ne remplace pas le port stable. Le Makefile historique
référence encore des chemins disparus, dont func_0200197c.c (Text_LoadFontsTo).
Les commandes suivantes se lancent depuis native, en Bash avec Zig de la
branche stable, GCC, Wine, Python, NumPy et le cœur indépendant du README.
Le répertoire build/replay doit être neuf. Les ressources restent privées.

```sh
set -eo pipefail
export ROM="$(realpath ../../../orig/baserom_eur.nds)"
export TOOL="$(realpath ../../worker-win64/native/build/tool/ziglang/zig)"
mkdir -p build
mkdir build/replay
git -C .. archive bd704e19f -- src/main src/overlay000 src/overlay002 src/overlay005 src/overlay011 src/overlay012 src/overlay014 src/overlay018 config/eur include libs native gx-spirit-caller_eur.sha1 | tar -x -C build/replay
python3 -B host_scene.py --headers-only
python3 -B duel_audit.py --zig "$TOOL" --out build/raw34
(
  cd build/replay/native
  mkdir -p build
  python3 -B host_scene.py
  python3 -B duel_audit.py --zig "$TOOL" --out build/raw0
)
python3 -B upstream.py
export WINEPREFIX="$PWD/build/replay/native/build/wine-test" WINEDEBUG=-all WINEDLLOVERRIDES='mscoree,mshtml='
(
  cd build/replay/native
  export CC="python3 -B ../../../hybrid.py cc" ZIG="python3 -B ../../../hybrid.py $TOOL"
  make -s resources ROM="$ROM"
  make -s -j2 build/native build/gx.exe
  make -s bundle
  for c in title skip touch sea portrait crossing chapter; do
    for exe in native win64/gx.exe; do
      python3 -Bu tests/compare.py "$ROM" build/$exe "$c" >"build/run-$c-${exe##*/}.log" 2>&1
    done
  done
)
python3 -B verify_replay.py build/replay/native/build/run-*.log
```

Les rapports build/comparison associent module, adresse EUR et type.
Les classifications par jetons et les contrôles d’arité servent à trier
les risques. Les prototypes, les pointeurs et les accès indirects restent à
vérifier. Sur 269 unités C directement invoquées, le pilote compile 129
fichiers amont avec les en-têtes historiques et des alias -D, dont 99
renommés, 29 identiques et SysWork_GetWeekday après vérification de son
appel avec zéro. Les 116 modifiés restants, 24 regroupés et les adaptations
générées restent historiques. Voir les deux fichiers provenance.tsv dans
build/replay/native/build/*-comparison. Un échec de compilation arrête le test.
Les empreintes viennent des exécutions de référence indépendantes sur la
branche stable. Conserver tout journal divergent avant de relancer un cas.

## Carte avec les nouveaux en-têtes

```sh
make -f map_probe.mk probe probe-win ZIG="$TOOL" ROM="$ROM"
for arch in arm-freestanding-eabi x86_64-windows-gnu; do
  "$TOOL" cc -target "$arch" -std=c11 -I../include -I../libs/nitro/include -I../libs/runtime/include -S layout_probe.c -o build/layout-$arch.s
  grep -A8 '^layout:' build/layout-$arch.s
done
```

Le test Windows nécessite libLLVM-22.so. LLVM élimine les fonctions sans
chemin depuis main dans cette sonde seule, avant la liaison COFF. Linux
utilise les unités séparées et UBSan. Les deux tests partagent un objet
MapScene hôte et évitent l’hypothèse de contiguïté des deux tables de
dimensions. MapWork passe de 0x624 à 0x760 octets, view de 0x264 à 0x384,
hitMap de 0x290 à 0x3b8 et MapPerson de 0x28 à 0x38.

Le test lit les six chemins à partir de 0x021d38e8 dans l’overlay 11 EUR.
Il regroupe en une seule table les symboles contigus de la DS. Les fonctions
C d’origine Ov011_LoadHitMap et Ov011_FreeHitMap remplacent puis libèrent
les blocs, avec un compteur des allocations vivantes. GraphicsFile_FindBlock
et GraphicsFile_GetBackgroundTiles sont compilées directement. map_bgdt.c
préserve les pointeurs dans les deux accesseurs déclarés int sur la DS.
Le test compare les empreintes FNV-1a des 1 376 256 valeurs de collision
avec un décodage Python distinct des données brutes (quatre bits utiles sur
l’île). Il couvre les deux tailles d’entrée, 2 et 4 octets. Ce contrôle des
données ne valide ni le rendu visuel ni le changement de vue complet.

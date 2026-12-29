/* EUR NitroFS names. Each array is a real C object used by the original
 * overlay tables. No asset data or host addresses in the private ROM. */
#define PATH(name, file) char gOv011_Path##name[] = file
#define BG(name, file) PATH(name, "map/" file ".LZ5bg")
#define SPRITES(name, file) \
    PATH(name##Ncer, "map/" file ".LZNCER"); \
    PATH(name##Nanr, "map/" file ".LZNANR"); \
    PATH(name##Ncgr, "map/" file ".LZNCGR"); \
    PATH(name##Nclr, "map/" file ".LZNCLR")
#define REGION(name) \
    PATH(name##Map, "/map/" #name "_Map.LZ5bg"); \
    BG(name##Atari, #name "_Atari"); \
    BG(Sima##name, "Sima_" #name)

REGION(Tyuou);
REGION(Nisi);
REGION(Minami);
REGION(Higasi);
REGION(Kita);
PATH(MapSita01, "/map/Map_Sita_01.LZ5bg");
PATH(AreaAtari, "/map/Area_Atari.LZ5bg");
BG(TyuouArukiAtari, "Tyuou_ArukiAtari");
BG(NisiArukiAtari2, "Nisi_ArukiAtari_2");
BG(MinamiArukiAtari, "Minami_ArukiAtari");
BG(HigasiArukiAtari, "Higasi_ArukiAtari");
char gOv011_PathKitaArukiAtari[] = "map/Kita_ArukiAtari.LZ5bg";

BG(TAcademy, "T_Academy");
BG(TMichi, "T_Michi");
BG(TMori1, "T_Mori1");
BG(TMori2, "T_Mori2");
BG(NMichi, "N_Michi");
BG(NMori2, "N_Mori2");
BG(NKaigan1, "N_Kaigan1");
BG(NKaigan2, "N_Kaigan2");
BG(NMori1, "N_Mori1");
BG(NMinato, "N_Minato");
BG(NGake, "N_Gake");
BG(MMichi, "M_Michi");
BG(MKawa2, "M_Kawa2");
BG(MKohan, "M_Kohan");
BG(MKaigan3, "M_Kaigan3");
BG(MKaigan2, "M_Kaigan2");
BG(MKawa1, "M_Kawa1");
BG(MKaigan1, "M_Kaigan1");
BG(MMori1, "M_Mori1");
BG(MMori2, "M_Mori2");
BG(MMori3, "M_Mori3");
BG(HMiti, "H_Miti");
BG(HMori, "H_Mori");
BG(HKaigan, "H_Kaigan");
BG(HSunahama, "H_Sunahama");
BG(KMori, "K_Mori");
BG(KKaigan, "K_Kaigan");
BG(KYama, "K_Yama");

SPRITES(Youbi, "Youbi_#");
SPRITES(HitoObj, "HitoObj");
SPRITES(SitaMapButton, "SitaMapButton");
SPRITES(RadarObj, "Radar_Obj");
SPRITES(EventKun, "EventKun");
SPRITES(TyuouObj1, "Tyuou_Obj_1");
SPRITES(NisiObj, "Nisi_Obj");
SPRITES(MinamiObj, "Minami_Obj");
SPRITES(HigasiObj, "Higasi_Obj");
SPRITES(KitaObj, "Kita_Obj");
PATH(SatelliteNsbmd, "TEST/Satellite.LZnsbmd");
PATH(SatelliteNsbma, "TEST/Satellite.LZnsbma");
PATH(SatelliteNsbca, "TEST/Satellite.LZnsbca");
PATH(Empty, "");
PATH(NoPerson, "BSC/SYSMSG_STR_NO_PERSON.bysc");

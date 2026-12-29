extern int Duelist_GetPerson(int);
extern int Duelist_GetDeckChapterTier(int);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Deck_ChooseForPerson(int a, int b, int c, int d, int e);

int Duelist_ChooseDeck(int arg0, int unused1) {
    (void)unused1;
    int v1 = Duelist_GetPerson(arg0);
    int v3;
    int v4;
    int v5;

    v3 = Duelist_GetDeckChapterTier(Story_GetChapter());
    v4 = Story_GetChapter();
    v5 = Story_GetPart();
    return Deck_ChooseForPerson(v1, v3, v4, v5, 0);
}

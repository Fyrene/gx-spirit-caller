#include "game/ov013_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void append_choice(char *text, char *choice) {
    if (!choice || strlen(text) + strlen(choice) + strlen(gOv013_LineBreak) >= sizeof gOv013_MenuText) {
        fputs("Invalid Academy menu text\n", stderr);
        abort();
    }
    STD_ConcatenateString(text, choice);
    STD_ConcatenateString(text, gOv013_LineBreak);
}

/* Opens the menu "Where will you go?" with the open places of a page. If there are more, or this is
 * not the first page, the last choice is "Go to a different location". */
void Ov013_OpenPlaceMenu(int page) {
    char *text = gOv013_MenuText;
    AcademyWork *work = &gOv013_Work;
    int places = (int)Academy_GetOpenPlaces();
    int count = 0;
    int i = 0;
    int place = page * PLACES_ON_PAGE;
    int first = place;
    int size;
    char *heading;

    *text = 0;
    places >>= place;
    while (places != 0 && count < MENU_CHOICES) {
        if (places & 1) {
            int message;

            if (count == MENU_CHOICES - 1 && (places & ~1)) {
                work->choices[count] = CHOICE_NEXT_PAGE;
                message = TEXT_ANOTHER_PLACE;
            } else {
                message = TEXT_PLACES + i + first;
                work->choices[count] = place;
            }
            append_choice(text, GameText_Get(message));
            count++;
        }
        places >>= 1;
        place++;
        i++;
    }
    if (page != 0 && count < MENU_CHOICES) {
        append_choice(text, GameText_Get(TEXT_ANOTHER_PLACE));
        work->choices[count] = CHOICE_NEXT_PAGE;
        count++;
    }
    switch (count) {
    case 2:
        size = 0;
        break;
    case 3:
        size = 1;
        break;
    case 4:
        size = 2;
        break;
    default:
        fprintf(stderr, "Academy menu page %d has %d choices\n", page, count);
        abort();
    }
    heading = Ov000_FillInNames(GameText_Get(TEXT_WHERE_WILL_YOU_GO));
    Ov000_OpenMenu(size, heading, Ov000_FillInNames(text), 1);
}

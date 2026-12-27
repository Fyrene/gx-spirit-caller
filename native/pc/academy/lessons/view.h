#pragma once

/* Read-only list state. Position and extent are scroll Y and tile rows
 * in a lesson, selected puzzle and difficulty in a puzzle. */
typedef struct {
    int page, row, chosen, position, extent, weight;
} PcLessonView;
PcLessonView pc_tutorial_view(void);
PcLessonView pc_puzzle_view(void);

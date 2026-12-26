#pragma once
/* Transfer ownership between the story loader and the active scene. */
struct Instruction;
void pc_queue_story_code(void *code);
struct Instruction *pc_take_story_code(void);

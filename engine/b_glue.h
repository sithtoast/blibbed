// doom-blood: new file. What the C files here that start with b_ share.
#ifndef B_GLUE_H
#define B_GLUE_H
#include <stddef.h>
#include <stdint.h>
// Zeroed memory that is never freed. Ends the program if there is none.
void *glue_make(uint64_t size);
// The screen, a byte for each of its 320 by 200 pixels (src/video.blood).
enum { SCREEN_SIZE = 320 * 200 };
extern uint8_t *glue_screen_at;
// Reports an error and ends the program (src/leaving.blood).
void glue_error(const uint8_t *text, size_t len);
#endif

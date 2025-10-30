#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

void display_init(void);
void display_clear(void);
void display_show_str(uint8_t x, uint8_t page, const char* str);

#endif

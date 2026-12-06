#ifndef PIC_H
#define PIC_H

#include <stdint.h>

void pic_remap(void);
void pic_send_eoi(uint8_t irq);
void irq_set_mask(uint8_t irw_line);
void irq_clear_mask(uint8_t irq_line);

#endif
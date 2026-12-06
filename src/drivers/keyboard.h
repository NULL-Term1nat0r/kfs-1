#ifndef KEYBOARD_H
#define KEYBOARD_H

#define KEY_F1  0x3B
#define KEY_F8  0x42
#define KEY_F11 0x57
#define KEY_F12 0x58

#define TILDE_MAKE 0x29

#define ALT     0x38
#define LSHIFT_MAKE  0x2A
#define RSHIFT_MAKE  0x36

#define LCTLR_MAKE      0x1D
#define RCTLR_MAKE      0x0
#define LSHIFT_BREAK (LSHIFT_MAKE | 0x80)
#define RSHIFT_BREAK (RSHIFT_MAKE | 0x80)

#define LCTLR_BREAK (LCTLR_MAKE  | 0x80)
#define RCTLR_BREAK (RCTLR_MAKE  | 0x80)

void keyboard_init(void);
void keyboard_handler(void);

#endif
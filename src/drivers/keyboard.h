#ifndef KEYBOARD_H
#define KEYBOARD_H

#define KEY_EXTENDED 0xE0

#define KEY_F1       0x3B
#define KEY_F8       0x42
#define KEY_F11      0x57
#define KEY_F12      0x58

#define TILDE_MAKE   0x29

// 1-byte standard keys
#define LALT_MAKE    0x0038
#define LALT_BREAK   (LALT_MAKE | 0x80)   // 0x00B8

#define LSHIFT_MAKE  0x002A
#define RSHIFT_MAKE  0x0036
#define LSHIFT_BREAK (LSHIFT_MAKE | 0x80) // 0x00AA
#define RSHIFT_BREAK (RSHIFT_MAKE | 0x80) // 0x00B6

#define LCTLR_MAKE   0x001D
#define LCTLR_BREAK  (LCTLR_MAKE | 0x80)  // 0x009D

// 2-byte extended keys (0xE0 prefix combined into upper byte)
#define RALT_MAKE    0xE038
#define RALT_BREAK   (RALT_MAKE | 0x80)   // 0xE0B8

#define RCTLR_MAKE   0xE01D
#define RCTLR_BREAK  (RCTLR_MAKE | 0x80)  // 0xE09D

// Dedicated Arrow Keys (Extended 0xE0 prefix)
#define KEY_UP_MAKE      0xE048
#define KEY_UP_BREAK     (KEY_UP_MAKE | 0x80)     // 0xE0C8

#define KEY_DOWN_MAKE    0xE050
#define KEY_DOWN_BREAK   (KEY_DOWN_MAKE | 0x80)   // 0xE0D0

#define KEY_LEFT_MAKE    0xE04B
#define KEY_LEFT_BREAK   (KEY_LEFT_MAKE | 0x80)   // 0xE0CB

#define KEY_RIGHT_MAKE   0xE04D
#define KEY_RIGHT_BREAK  (KEY_RIGHT_MAKE | 0x80)  // 0xE0CD

void keyboard_init(void);
void keyboard_handler(void);

#endif

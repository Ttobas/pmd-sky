#include "overlay_29_022E0C2C.h"

#include "dungeon.h"

extern struct unk_0237C6A4 ov29_0237C6A4;

extern void sub_02006564();
extern void sub_02006BFC(struct unk_0237C6A4*);

void ov29_022E0C2C(u8 param) {
    ov29_0237C6A4.field_0x2c = param;
}

u8 ov29_022E0C3C() {
    return ov29_0237C6A4.field_0x2c;
}

void ov29_022E0C4C() {
    sub_02006564();
    sub_02006BFC(&ov29_0237C6A4);
}

void ov29_022E0C64(struct unk_0237C6A8 *param) {
    *param = ov29_0237C6A4.field_0x04;
}

void ov29_022E0C80(struct unk_0237C6B0 *param) {
    *param = ov29_0237C6A4.field_0x0c;
}

void ov29_022E0C9C(struct unk_0237C6B8 *param) {
    *param = ov29_0237C6A4.field_0x14;
}

u16 CheckTouchscreenArea(s32 lower_x, s32 lower_y, s32 upper_x, s32 upper_y) {
    struct unk_0237C6B8* touch_position = &ov29_0237C6A4.field_0x14;
    if (lower_x > touch_position->x || upper_x < touch_position->x || lower_y > touch_position->y || upper_y < touch_position->y) {
        return 0;
    }

    return 1;
}

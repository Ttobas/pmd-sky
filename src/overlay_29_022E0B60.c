#include "overlay_29_022E0B60.h"

#include "main_0201BCCC.h"
#include "directory_file_mngr.h"
#include "options.h"

extern struct unk_0201BCCC *OBJ_GRAPHICS_CONTROLS_PTR;
extern const s16 _020AFC28[4];

extern void sub_02006564();
extern void sub_02006BFC(struct stylus_manager*);
extern void GetReleasedStylus(struct stylus_manager*);
extern void sub_020091CC();
extern void ov29_022E0E8C();
extern void sub_02009454();
extern void sub_020094C4();
extern void sub_02009194();
extern void sub_020091B0();
extern void sub_020091CC();
extern void sub_020090A0(); 
extern void sub_02008F3C(s32, s16); 

struct stylus_manager STYLUS_MANAGER = {0};

void TouchScreenProcessInput(void) { 
    if (IsTouchScreenUseAnywhere()) {
        GetReleasedStylus(&STYLUS_MANAGER);

        if (STYLUS_MANAGER.unknown_flag != 0) {
            if (!(STYLUS_MANAGER.status_flags & 0x40)) {
                STYLUS_MANAGER.unknown_flag = 0;
            }
        }

        u16 status_flags = STYLUS_MANAGER.status_flags;
        STYLUS_MANAGER.pressed_status = 0;

        if (status_flags & 0x80) {
            STYLUS_MANAGER.pressed_status |= 0x80;
            STYLUS_MANAGER.timer = 0;
            if (status_flags & 0x1000) {
                STYLUS_MANAGER.held_status = 1;
            }
        } else if (status_flags & 0x40) {
            if (STYLUS_MANAGER.timer > 3) {
                STYLUS_MANAGER.pressed_status |= 0x40;
                if (status_flags & 0x1000) {
                    STYLUS_MANAGER.held_status = 1;
                }
            } else {
                STYLUS_MANAGER.timer++;
            }
        } else {
            STYLUS_MANAGER.held_status = 0;
            STYLUS_MANAGER.timer = 0;
        }
    } else {
        sub_02006BFC(&STYLUS_MANAGER);
    }
}

void ov29_022E0C2C(u8 param) {
    STYLUS_MANAGER.unknown_flag = param;
}

u8 ov29_022E0C3C() {
    return STYLUS_MANAGER.unknown_flag;
}

void ov29_022E0C4C() {
    sub_02006564();
    sub_02006BFC(&STYLUS_MANAGER);
}

void GetTouchScreenCurrentStylusPos(struct stylus_position *param) {
    *param = STYLUS_MANAGER.cur_stylus_pos;
}

void GetTouchScreenLastStylusPos(struct stylus_position *param) {
    *param = STYLUS_MANAGER.last_stylus_pos;
}

void GetTouchScreenLastStylusTapPos(struct stylus_position *param) {
    *param = STYLUS_MANAGER.last_stylus_tap_pos;
}

u16 CheckTouchscreenArea(s32 lower_x, s32 lower_y, s32 upper_x, s32 upper_y) {
    struct stylus_position* tap_position = &STYLUS_MANAGER.last_stylus_tap_pos;
    if (lower_x > tap_position->x || upper_x < tap_position->x || lower_y > tap_position->y || upper_y < tap_position->y) {
        return 0;
    }

    return 1;
}

void ov29_022E0CFC() {
    sub_020091CC(0);
    sub_020091CC(1);
    ov29_022E0E8C();
    sub_02009454(0, 1, 0);
    sub_02009454(1, 2, 0);
    sub_02009454(2, 2, 0);
    sub_02009454(3, 2, 0);
    sub_02009454(4, 2, 0);
    sub_020094C4(64, 64, 0);
    sub_02009454(0, 2, 1);
    sub_02009454(1, 2, 1);
    sub_02009454(2, 2, 1);
    sub_02009454(3, 2, 1);
    sub_02009454(4, 2, 1);
    sub_020094C4(64, 64, 1);
}

void ov29_022E0DD8() {
    sub_02009194();
}

void ov29_022E0DE4() {
    sub_020091B0();
}

void ov29_022E0DF0() {
    sub_020091CC();
}

void ov29_022E0DFC() {
    sub_020090A0(0, 0, 0);
    sub_020090A0(1, 1, 0);
    sub_020090A0(2, 2, 0);
    sub_020090A0(3, 3, 0);
}

void ov29_022E0E44() {
    sub_020090A0(0, 1, 0);
    sub_020090A0(1, 0, 0);
    sub_020090A0(2, 2, 0);
    sub_020090A0(3, 3, 0);
}

void ov29_022E0E8C() {
    sub_020090A0(0, 1, 0);
    sub_020090A0(1, 0, 0);
    sub_020090A0(2, 2, 0);
    sub_020090A0(3, 3, 0);
    sub_020090A0(0, 0, 1);
    sub_020090A0(1, 1, 1);
    sub_020090A0(2, 2, 1);
    sub_020090A0(3, 3, 1);
}

void ov29_022E0F14(s32 param1, s32 param2) {
    sub_02008F3C(param2, param1 << 4);
}

u32* OamTileNumberToVramAddressOv29(s16 oam_tile_num, u8 screen_index) {
    struct unk_oam_sub *oam_sub = &OBJ_GRAPHICS_CONTROLS_PTR->field_0x0[screen_index];

    return (u32*)(oam_sub->base_vram_addr + (oam_tile_num * _020AFC28[oam_sub->field_0x0C % 4]));
}
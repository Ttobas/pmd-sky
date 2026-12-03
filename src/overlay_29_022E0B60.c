#include "overlay_29_022E0B60.h"

#include "options.h"

extern void sub_02006564();
extern void sub_02006BFC(struct stylus_manager*);
extern void GetReleasedStylus(struct stylus_manager*);

struct stylus_manager STYLUS_MANAGER = {0};

void ov29_022E0B60(void) { //Touch_ProcessInput 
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
        sub_02006BFC(&STYLUS_MANAGER); //Touch_ResetStylusManager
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

void ov29_022E0C64(struct stylus_position *param) {
    *param = STYLUS_MANAGER.cur_stylus_pos;
}

void ov29_022E0C80(struct stylus_position *param) {
    *param = STYLUS_MANAGER.last_stylus_pos;
}

void ov29_022E0C9C(struct stylus_position *param) {
    *param = STYLUS_MANAGER.last_stylus_tap_pos;
}

u16 CheckTouchscreenArea(s32 lower_x, s32 lower_y, s32 upper_x, s32 upper_y) {
    struct stylus_position* tap_position = &STYLUS_MANAGER.last_stylus_tap_pos;
    if (lower_x > tap_position->x || upper_x < tap_position->x || lower_y > tap_position->y || upper_y < tap_position->y) {
        return 0;
    }

    return 1;
}

#include "overlay_29_022E0A18.h"

#include "overlay_29_0233A218.h"
#include "overlay_29_022E9FC0.h"
#include "overlay_29_0234B104.h"

#include "dungeon.h"
#include "options.h"

extern struct dungeon *DUNGEON_PTR;

struct dungeon_button_input DUNGEON_BUTTON_INPUT = {0};
struct stylus_manager STYLUS_MANAGER = {0};

extern void AnimationDelayOrSomething(bool8 param_1);
extern void ov29_022E8BFC(bool8 value);
extern void FadeToBlack(void);
extern void GetHeldButtons(s32 index, u16 *out);
extern void GetPressedButtons(u32 index, u16 *out);
extern void sub_020063F4(s32 index, u16 *out);
extern void sub_02006564();
extern void sub_02006BFC(struct stylus_manager*);
extern void GetReleasedStylus(struct stylus_manager*);

/*
    unk_fade_to_black_tracker is set to 1 and documented to be only used when failing a dungeon, perhaps this is related to dying?
*/
void ov29_022E0A18() {
    AnimationDelayOrSomething(FALSE);
    ov29_0234B1A4(0);
    ov29_022E8BFC(0);
    SetMinimapDataE447(0);
    DUNGEON_PTR->display_data.unk_fade_to_black_tracker = 1;
    FadeToBlack();
    ov29_022E9FD0(0);
}

void GetAndStoreButtonInput(void) {
    GetHeldButtons(0, &DUNGEON_BUTTON_INPUT.cur_held_buttons);
    GetPressedButtons(0, &DUNGEON_BUTTON_INPUT.cur_pressed_buttons);
    sub_020063F4(0, &DUNGEON_BUTTON_INPUT.field_0x4);

    DUNGEON_BUTTON_INPUT.cur_released_buttons_2 = 0;

    if (DUNGEON_BUTTON_INPUT.cur_held_buttons & 2) {
        if (DUNGEON_BUTTON_INPUT.b_frames_counter < 0x64) {
            DUNGEON_BUTTON_INPUT.b_frames_counter++;
        }
    } else {
        if (DUNGEON_BUTTON_INPUT.b_frames_counter >= 2 && DUNGEON_BUTTON_INPUT.b_frames_counter < 0xC) {
            DUNGEON_BUTTON_INPUT.cur_released_buttons_2 |= 2;
        }
        DUNGEON_BUTTON_INPUT.b_frames_counter = 0;
    }
    if (DUNGEON_BUTTON_INPUT.cur_held_buttons & 0x100) {
        if (DUNGEON_BUTTON_INPUT.r_frames_counter < 0x64) {
            DUNGEON_BUTTON_INPUT.r_frames_counter++;
        }
    } else {
        if (DUNGEON_BUTTON_INPUT.r_frames_counter >= 2 && DUNGEON_BUTTON_INPUT.r_frames_counter < 0xC) {
            DUNGEON_BUTTON_INPUT.cur_released_buttons_2 |= 0x100;
        }
        DUNGEON_BUTTON_INPUT.r_frames_counter = 0;
    }
    DUNGEON_BUTTON_INPUT.cur_released_buttons = DUNGEON_BUTTON_INPUT.cur_released_buttons_2;
}

void ov29_022E0B44() {
    DUNGEON_BUTTON_INPUT.b_frames_counter = 999;
    DUNGEON_BUTTON_INPUT.r_frames_counter = 999;
}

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

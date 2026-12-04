#ifndef PMDSKY_OVERLAY_29_022E0B60_H
#define PMDSKY_OVERLAY_29_022E0B60_H

struct stylus_position {
    s32 x;
    s32 y;
};

// A stylus press is a tap, followed by some optional movement, finished by a release.
//
// A "double press" is a press where the tap occured less than 9 frames since the last release,
// and the tap position is close enough to the previous release location.
// This double press can only follow a "normal" (single) press,
// if a tap occurs less than 9 frames after a double press release, it'll count as a single press.
//
// A press will be considered held if it is not released for 14 frames since the tap frame.
// The last frame before a held (13th frame since the tap) seems special for status_flags,
// it'll be refered at "the 13th frame" for documentation purpose.
struct stylus_manager {
    // 0x00: bitwise enum, low bytes stores informations about the current press,
    //                     high bytes stores informations about the hold
    // 1 << 0:  Set if the stylus is currently pressed
    // 1 << 1:  Set only during the tap frame
    // 1 << 2:  Set only during the release frame
    // 1 << 3:  Set only during the release frame of a single press,
    //          only if it is not an held press.
    // 1 << 4:  Set for one frame, 12 frames after the release frame of a single press
    // 1 << 5:  Set only during the release frame of a double press,
    //          only if it is not an held press.
    // 1 << 6:  Set if the stylus is currently pressed, only during a single press
    // 1 << 7:  Set if the stylus is currently pressed, only during a double press
    // 1 << 8:  Set if the stylus is currently held from a single press
    // 1 << 9:  Set if the stylus is currently held from a double press
    // 1 << 10: Set for one frame during the 13th frame of a single press,
    //          only if the stylus has not moved since the tap frame
    // 1 << 11: Set for one frame during the 13th frame of a double press,
    //          only if the stylus has not moved since the tap frame
    // 1 << 12: Set after 60 frames since the tap frame occured
    // 1 << 13: Set for one frame during the 13th frame of a single press
    // 1 << 14: Set for one frame during the 13th frame of a double press
    // 1 << 15: Set for one frame 60 frames after the tap frame
    u16 status_flags;
    u16 filler_0x02; // 0x02: unknown
    // 0x04: Current position of the stylus, 
    // both values set to -1 if not currently pressed.
    struct stylus_position cur_stylus_pos;
    // 0x0C: Last known position of the stylus,
    // this is it's current position if pressed,
    // otherwise it is the last release.
    // Kept even after the stylus is not pressed.
    struct stylus_position last_stylus_pos;
    // 0x14: Last known position for the tap.
    // Changed for both a single press and a double press.
    // Kept even after the stylus is not pressed
    struct stylus_position last_stylus_tap_pos;
    // 0x1C: Last known position for the tap of a double press.
    // Changed only for a double press.
    // Kept even after the stylus is not pressed
    struct stylus_position last_stylus_double_tap_pos;
    u16 pressed_status; // 0x24: mirrors bits 6 and 7 of status (set if pressing single, set if pressing double)
    u8 held_status;     // 0x26: set to 1 if bit 12 of status is set (after 60 frames have elapsed since tap)
    u8 filler_0x27;     // 0x27: unknown
    u32 timer;          // 0x28: set to 1 on tap frame then increments each frame after, caps at 4
    u8  unknown_flag;   // 0x2C: flag cleared on release
    u8  padding2D[3];   // 0x2D: unknown
};

extern struct stylus_manager STYLUS_MANAGER;

void TouchScreenProcessInput();
void ov29_022E0C2C(u8 param);
u8 ov29_022E0C3C();
void ov29_022E0C4C();
void GetTouchScreenCurrentStylusPos(struct stylus_position *param);
void GetTouchScreenLastStylusPos(struct stylus_position *param);
void GetTouchScreenLastStylusTapPos(struct stylus_position *param);
u16 CheckTouchscreenArea(s32 lower_x, s32 lower_y, s32 upper_x, s32 upper_y);
void ov29_022E0CFC();
void ov29_022E0DD8();
void ov29_022E0DE4();
void ov29_022E0DF0();
void ov29_022E0DFC();
void ov29_022E0E44();
void ov29_022E0E8C();
void ov29_022E0F14(s32 param1, s32 param2);
u32* OamTileNumberToVramAddressOv29(s16 oam_tile_num, u8 screen_index);

#endif
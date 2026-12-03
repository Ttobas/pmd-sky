#ifndef PMDSKY_OVERLAY_29_022E0C2C_H
#define PMDSKY_OVERLAY_29_022E0C2C_H

struct unk_0237C6A8 {
    u32 field_0x0;
    u32 field_0x4;
};

// Perhaps the same struct as unk_0237C6A8
struct unk_0237C6B0 {
    u32 field_0x0;
    u32 field_0x4;
};

// Perhaps the same struct as unk_0237C6A8
struct unk_0237C6B8 {
    s32 x;
    s32 y;
};

struct unk_0237C6A4 {
    u16 field_0x00;
    u16 field_0x02;
    struct unk_0237C6A8 field_0x04;
    struct unk_0237C6B0 field_0x0c;
    struct unk_0237C6B8 field_0x14;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u8 field_0x2c;
};

void ov29_022E0C2C(u8 param);
u8 ov29_022E0C3C();
void ov29_022E0C4C();
void ov29_022E0C64(struct unk_0237C6A8 *param);
void ov29_022E0C80(struct unk_0237C6B0 *param);
void ov29_022E0C9C(struct unk_0237C6B8 *param);
u16 CheckTouchscreenArea(s32 lower_x, s32 lower_y, s32 upper_x, s32 upper_y);

#endif
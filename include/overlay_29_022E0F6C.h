#ifndef PMDSKY_OVERLAY_29_022E0F6C_H
#define PMDSKY_OVERLAY_29_022E0F6C_H

#include "directory_file_mngr.h"
#include "file.h"

struct palette_init_info {
    struct rgba* palette_bytes; // 0x0
    // 0x4: 0 if 16-color standard, 1 if 256-color extended. See
    // https://problemkaputt.de/gbatek.htm#dsvideoextendedpalettes
    u16 palette_mode;
    u16 nb_colors_or_palettes; // 0x6
    u16 ext_palette_start;     // 0x8: Starting position in 256-color extended palette
    s8 palette_num_custom;      // 0xA: If not -1, overwrites palette_num in LoadObjPalette
    // 0xB: If 1, splits the palette in chunks of 0x10 across multiple
    // extended palettes starting from palette_num
    u8 multi_ext_palettes;
    u32 unk5; // Normally always 0
};

struct oam_tile {
    u16 tile_number;
    s16 size;
};

struct unk_02353540 {
    u32* field_0x0;
    struct directory_open_result file_result;
};

extern struct unk_02353540 ov29_02353540;

void ov29_022E0F6C();

#endif
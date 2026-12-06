#ifndef PMDSKY_FILE_H
#define PMDSKY_FILE_H

struct file_stream {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    void* start_address;
    void* end_address;
    void* current_address;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
};

struct iovec {
    void* iov_base;
    u32 iov_len;
};  

struct rect16_xywh {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};

/*  Handle to a memory-allocated WTE file.

    The WTE file format is a simple file format found both in file directories
    and in the ROM filesystem. This format specializes in storing texture data,
    and is closely linked to the 3D engine, as well as the 3D resource manager!

    While EoS is not a 3D game, the game still utilizes the 3D hardware to draw
    graphics onto the screen. Examples of its usage are the Dungeon Mode GUI
    (DUNGEON/dungeon.bin+0x3F4) and the fog (DUNGEON/dungeon.bin+0x401) */
struct wte_handle {
    void* content; // Pointer to the heap-allocated WTE data. Only stored for freeing the data
    struct wte_header* header;
};

struct wte_header {
    char signature[4];                // 0x0: Signature bytes (must be "\x57\x54\x45\x00")
    void* texture;                    // 0x4
    u32 texture_size;                 // 0x8
    u16 params;                       // 0xC
    u16 _padding_0xe;
    /*  These bounds are NOT used by the game, but they prove useful to extract the texture out
        of the file. The offsets are redundant and should be zero

        The width specified here should always be the same as the one specified in the texture
        params, but the height may be lower. The reason is that just like the width, the height
        needs to be a power of 2 in the range of 8..1024. The actual texture can have a lower
        height, but not a lower width, as the width is required to properly read the image */
    struct rect16_xywh texture_bounds; // 0x10
    struct rgba* palette;              // 0x18
    u16 color_amt;                     // 0x1C: How many colors are stored in the palette
    u16 _padding_0x1e;
};


#endif

#include "overlay_29_022E0F6C.h"

#include "directory_file_mngr.h"
#include "file.h"
#include "main_0200330C.h"
#include "main_0201BCCC.h"
#include "main_0201E380.h"
#include "overlay_29_022E0B60.h"

extern struct unk_0201BCCC *OBJ_GRAPHICS_CONTROLS_PTR;
extern u8 *_020AFC70;
extern void HandleSir0Translation(void*, struct directory_open_result*);
extern void FillPaletteInitInfo(struct palette_init_info*, u32*, u32, u32, u32, u32);
extern void LoadObjPalette(struct unk_0201BCCC*, void*, u32);
extern void UnloadFile(struct directory_open_result*);
extern void CopyAndInterleaveWrapper(u32*, u32*, s32, u32);
extern void LoadWteFromFileDirectory(struct wte_handle*, u32, u32, u32);
extern void UnloadWte(struct wte_handle*);
extern void LoadTextureUi();
extern void ov29_02335774();

// This one should? place the structure in .data, but in reality it doesn't seem to exist anywhere
/*
#pragma define_section data ".data" ".data" RW
#pragma section data begin
struct unk_02353540 ov29_02353540 = { 0, { 0, 0 } };
#pragma section data end
*/

// This one correctly places the structure at the correct location in memory, but it's not all 0
// struct unk_02353540 ov29_02353540 = { 0, { 0, 0xAABBCCDD } };

// This one places the structure in .bss
// struct unk_02353540 ov29_02353540 = { 0, { 0, 0 } };

void ov29_022E0F6C() {
    struct palette_init_info paletteInfo2;
    struct palette_init_info paletteInfo1;

    struct oam_tile oam_tiles[11] = {
        { 0x01D0, 0x0020 },
        { 0x01D1, 0x0040 },
        { 0x01D2, 0x0080 },
        { 0x01D4, 0x0020 },
        { 0x01D5, 0x0040 },
        { 0x01D6, 0x0100 },
        { 0x01DA, 0x0020 },
        { 0x01DB, 0x0020 },
        { 0x01DC, 0x0020 },
        { 0x01DD, 0x0020 },
        { 0x01DE, 0x0080 }
    };
    
    struct wte_handle wte_hndl;
    
    u32 *FILE_LOC_0x3E6;
    u32 *FILE_LOC_0x3E7;
    u32 *FILE_LOC_0x3E5;
    u32 *FILE_LOC_0x3E3;

    struct directory_open_result file_result;
    
    DirectoryFileMngr_OpenDirectoryFile(PACK_ARCHIVE_DUNGEON, 0x3E5, &file_result, 0);
    HandleSir0Translation(&FILE_LOC_0x3E5, file_result.data);
    FillPaletteInitInfo(&paletteInfo1, FILE_LOC_0x3E5, 1, 0x20, 0xB0, 0xFF);
    LoadObjPalette(OBJ_GRAPHICS_CONTROLS_PTR, &paletteInfo1, 0);
    UnloadFile(&file_result);
    
    DirectoryFileMngr_OpenDirectoryFile(PACK_ARCHIVE_DUNGEON, 0x3E3, &file_result, 0);
    HandleSir0Translation(&FILE_LOC_0x3E3, file_result.data);
    FILE_LOC_0x3E3++;
    OamTileNumberToVramAddressOv29(0x1D0, 0);
    
    for (u32 i = 0; i < 11; i++) {
        s32 oam_tile_size = oam_tiles[i].size;
        u32 *vramAddress = OamTileNumberToVramAddressOv29(oam_tiles[i].tile_number, 0);
        CopyAndInterleaveWrapper(vramAddress, FILE_LOC_0x3E3, oam_tile_size * 2, 11);
        FILE_LOC_0x3E3 += oam_tile_size / 4;
    }
    
    UnloadFile(&file_result);
    
    DirectoryFileMngr_OpenDirectoryFile(PACK_ARCHIVE_DUNGEON, 0x3E7, &file_result, 0);
    HandleSir0Translation(&FILE_LOC_0x3E7, file_result.data);
    FillPaletteInitInfo(&paletteInfo2, FILE_LOC_0x3E7, 0, 0x10, 0, 0xFF);
    LoadObjPalette((struct unk_0201BCCC* ) &OBJ_GRAPHICS_CONTROLS_PTR->field_0x0[1], &paletteInfo2, 0xC);
    UnloadFile(&file_result);
    
    DirectoryFileMngr_OpenDirectoryFile(PACK_ARCHIVE_DUNGEON, 0x3E6, &file_result, 0);
    HandleSir0Translation(&FILE_LOC_0x3E6, file_result.data);
    FILE_LOC_0x3E6++;
    Memcpy32(OamTileNumberToVramAddressOv29(0x70, 1), FILE_LOC_0x3E6, 0x80);
    UnloadFile(&file_result);
    
    DirectoryFileMngr_OpenDirectoryFile(PACK_ARCHIVE_DUNGEON, 0x3E4, &ov29_02353540.file_result, 0);
    HandleSir0Translation(&ov29_02353540, ov29_02353540.file_result.data);
    
#ifdef JAPAN
    LoadWteFromFileDirectory(&wte_hndl, 4, 0x3f4, 0);
#else
    LoadWteFromFileDirectory(&wte_hndl, 4, 0x400, 0);
#endif
    
    for (s16 k = 0; k < (s16)wte_hndl.header->color_amt; k++) {
        sub_0201E380((struct unk_0201E380*)(_020AFC70 + 0xcc), (u32*)&wte_hndl.header->palette[k], 0, k);
    }
    
    UnloadWte(&wte_hndl);
    LoadTextureUi();
    ov29_02335774();
}
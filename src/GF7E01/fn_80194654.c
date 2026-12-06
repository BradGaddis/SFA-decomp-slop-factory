#include "types.h"

typedef struct {
    u8 pad00[0x3C];
    s32 f3C;
    u32 f40;
    u32 f44;
    s32 f48;
    u8 pad4C[0x0C];
    s32 f58;
} Entry;

extern Entry lbl_803358E8[];
extern s32 lbl_8038B098;
extern s32 lbl_8038B0A0;
extern s32 lbl_8038B0A4;
extern s32 lbl_8038B0AC;
extern s32 DVDConvertPathToEntrynum(char *);
extern s32 DVDFastOpen(s32, void *);
extern s32 fn_80196FC8(s32, s32, char *, u32, u32, u32, u32);
extern int strncmp(const char *, const char *, u32);

s32 fn_80194654(char *path, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 i;
    s32 n;

    for (i = 0; i < 16; i++) {
        if (lbl_803358E8[i].f3C == -1) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    if (strncmp(path, (char *)&lbl_8038B098, 4) == 0) {
        path += 4;
        lbl_803358E8[i].f58 = 0;
    } else if (strncmp(path, (char *)&lbl_8038B0A0, 3) == 0) {
        path += 3;
        lbl_803358E8[i].f58 = 1;
    } else if (strncmp(path, (char *)&lbl_8038B0A4, 5) == 0) {
        path += 5;
        lbl_803358E8[i].f58 = 2;
    } else if (strncmp(path, (char *)&lbl_8038B0AC, 5) == 0) {
        path += 5;
        lbl_803358E8[i].f58 = 3;
    } else {
        return -1;
    }
    lbl_803358E8[i].f40 = arg3;
    lbl_803358E8[i].f48 = 0;
    lbl_803358E8[i].f44 = arg1;
    switch (lbl_803358E8[i].f58) {
    case 0:
    case 1:
    case 4:
        if (arg1 != 1) {
            return -1;
        }
        lbl_803358E8[i].f3C = DVDConvertPathToEntrynum(path);
        n = DVDConvertPathToEntrynum(path);
        lbl_803358E8[i].f3C = n;
        if (n < 0 || DVDFastOpen(lbl_803358E8[i].f3C, &lbl_803358E8[i]) != 1) {
            return -1;
        }
        return i;
    case 2:
    case 3:
        n = fn_80196FC8(i, lbl_803358E8[i].f58 - 2, path, arg1, arg2, arg3, arg4);
        if (n < 0) {
            return n;
        }
        lbl_803358E8[i].f3C = n;
        return i;
    default:
        return i;
    }
}

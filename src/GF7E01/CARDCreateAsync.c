#include "types.h"

extern u32 strlen(const char *);

typedef struct {
    u8 pad00[0xc];
    u32 f0c;
    u8 pad10[0xac];
    u16 fbc;
    u32 *fc0;
    u8 padc4[0xc];
    u32 fd0;
    u8 pad[0x38];
    u8 *f10c;
} SaveFile;

typedef struct {
    u8 f0;
    u8 pad04[7];
    char name[0x20];
    u8 pad28[0x10];
    u16 f38;
    u8 pad3a[6];
} Slot;

extern s32 __CARDGetControlBlock(u32 chan, SaveFile **pfile);
extern Slot *fn_801515F4(SaveFile *file);
extern s32 memcmp(const void *a, const void *b, u32 n);
extern s32 __CARDCompareFileName(Slot *slot, const char *name);
extern s32 __CARDPutControlBlock(SaveFile *file, s32 err);
extern u8 *fn_801511F0(SaveFile *file);
extern void fn_801FA8A0(char *dst, const char *src, u32 n);
extern s32 fn_80151394(u32 chan, u32 blocks, void *cb);
extern void fn_8014E7DC(void);
extern void fn_80154020(void);

s32 CARDCreateAsync(u32 chan, const char *name, u32 size, u32 *out, void *cb) {
    SaveFile *file;
    Slot *slots;
    Slot *slot;
    u16 i;
    u16 free_slot;
    s32 e;
    s32 r;

    if (strlen(name) > 0x20) {
        return -0xc;
    }
    e = __CARDGetControlBlock(chan, &file);
    if (e < 0) {
        return e;
    }
    if (size == 0 || size % file->f0c != 0) {
        return -0x80;
    }
    free_slot = 0xffff;
    slots = fn_801515F4(file);
    slot = slots;
    for (i = 0; i < 0x7f; i++) {
        if (slot->f0 == 0xff) {
            if (free_slot == 0xffff) {
                free_slot = i;
            }
        } else if (memcmp(slot, file->f10c, 4) == 0 &&
                   memcmp((u8 *)slot + 4, file->f10c + 4, 2) == 0) {
            if (__CARDCompareFileName(slot, name) != 0) {
                return __CARDPutControlBlock(file, -7);
            }
        }
        slot++;
    }
    if (free_slot == 0xffff) {
        return __CARDPutControlBlock(file, -8);
    }
    {
        u16 n = *(u16 *)(fn_801511F0(file) + 6);
        if (file->f0c * n < size) {
            return __CARDPutControlBlock(file, -9);
        }
    }
    file->fd0 = cb ? (u32)cb : (u32)&fn_8014E7DC;
    slot = &slots[free_slot];
    file->fbc = free_slot;
    slot->f38 = size / file->f0c;
    fn_801FA8A0(slot->name, name, 0x20);
    file->fc0 = out;
    out[0] = chan;
    out[1] = free_slot;
    r = fn_80151394(chan, size / file->f0c, &fn_80154020);
    if (r < 0) {
        return __CARDPutControlBlock(file, r);
    }
    return r;
}

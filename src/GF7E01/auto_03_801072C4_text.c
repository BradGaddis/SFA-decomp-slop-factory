#include "types.h"

typedef struct Unk801072C4_hdr {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Unk801072C4_hdr;

typedef struct Unk801072C4_entry {
    s32 unk0;
    char pad[0x1C];
} Unk801072C4_entry;

extern Unk801072C4_hdr *lbl_80386370;

u8 *fn_801072C4(s32 arg0) {
    Unk801072C4_hdr *p;
    u8 *base;

    p = lbl_80386370;
    base = (u8 *) p + p->unk10;
    if (p == NULL) {
        return NULL;
    }
    if ((arg0 < 0) || (arg0 >= p->unk20)) {
        return NULL;
    }
    return base + (arg0 << 10);
}

u8 *fn_80107308(s32 arg0) {
    Unk801072C4_hdr *p;
    u8 *base;

    p = lbl_80386370;
    base = (u8 *) p + p->unk8;
    if (p == NULL) {
        return NULL;
    }
    if ((arg0 < 0) || (arg0 >= p->unk18)) {
        return NULL;
    }
    return base + (arg0 * 0x2D90);
}

u8 *fn_8010734C(s32 arg0) {
    Unk801072C4_hdr *p;
    u8 *base;

    p = lbl_80386370;
    base = (u8 *) p + p->unkC;
    if (p == NULL) {
        return NULL;
    }
    if ((arg0 < 0) || (arg0 >= p->unk1C)) {
        return NULL;
    }
    return base + (arg0 * 0x1440);
}

u8 *fn_80107390(void) {
    return (u8 *) lbl_80386370 + lbl_80386370->unk4;
}

u32 fn_801073A0(s32 arg0) {
    s32 i;
    s32 result;
    s32 count;
    s8 *flags;
    Unk801072C4_entry *tab;
    s32 j;

    count = lbl_80386370->unk20;
    tab = (Unk801072C4_entry *) ((u8 *) lbl_80386370 + lbl_80386370->unk10);
    flags = (s8 *) ((u8 *) lbl_80386370 + lbl_80386370->unk4);
    if ((count > 0) && (flags[0x26] == 0)) {
        count = 0;
    }
    result = 0;
    i = 0;
    for (j = 0; j < count; j++) {
        if (tab->unk0 >= arg0) {
            result = i;
            break;
        }
        tab++;
        i++;
    }
    return (u32) result;
}

s32 fn_8010740C(void) {
    s32 count;
    s8 *flags;

    count = lbl_80386370->unk20;
    flags = (s8 *) ((u8 *) lbl_80386370 + lbl_80386370->unk4);
    if ((count > 0) && (flags[0x26] == 0)) {
        return 0;
    }
    return count;
}

s32 fn_80107438(void) {
    s32 count;
    s8 *flags;

    count = lbl_80386370->unk1C;
    flags = (s8 *) ((u8 *) lbl_80386370 + lbl_80386370->unk4);
    if ((count > 0) && (flags[0x13] == 0)) {
        return 0;
    }
    return count;
}

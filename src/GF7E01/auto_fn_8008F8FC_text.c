#include "types.h"

typedef struct Sub Sub;
struct Sub {
    u8  pad0[0x38];
    s16 unk_38;
    u8  pad3A[4];
    s16 unk_3E;
    u8  pad40[4];
    s32 unk_44;
};

typedef struct Obj Obj;
struct Obj {
    u8  pad0[0x38];
    Sub *unk_38[2];
    s16 unk_40[2];
    s16 unk_44;
    s16 unk_46;
    s16 mode;
    u8  pad4A[2];
    s32 unk_4C;
    u8  pad50[4];
    u32 unk_54;
};

extern s16 lbl_80385F14;
extern u8 lbl_8020B43C[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802A2B60[];
extern s16 lbl_8022CC50[];

void fn_8008F8FC(Obj *obj);
void fn_800902B0(Obj *, s32, s32);
void fn_80090154(Obj *, s32, s32);
void fn_8018E7A8(s32);
void fn_8018DB88(s32);
void fn_8018E1B8(s32, s32);
void fn_8018E0AC(s32);
void fn_8001747C(u8 *, ...);

void fn_8008F8FC(Obj *obj) {
    Sub *node;
    s32 v6;
    Sub *node6;
    s16 idx;

    switch (obj->mode) {
    case 3:
        node = obj->unk_38[lbl_80385F14];
        if (node == NULL) {
            goto out3;
        }
        if (obj->unk_40[lbl_80385F14] == 1) {
            if (node == NULL) {
                goto out3;
            }
            if (node->unk_3E == 5) {
                fn_8018E7A8(node->unk_38);
                fn_8018DB88(node->unk_38);
                node->unk_3E = 0;
            } else if (node->unk_3E == 7) {
                fn_8018E7A8(node->unk_38);
                fn_8018DB88(node->unk_38);
                node->unk_3E = 0;
            } else {
                if (node == NULL) {
                    goto out3;
                }
                node->unk_3E = 0;
            }
        } else {
            if (node == NULL) {
                goto out3;
            }
            if (node->unk_3E == 5) {
                fn_8018E1B8(node->unk_38, 0x7D0);
                node->unk_3E = 7;
                node->unk_44 = 0x1FFE0;
            } else {
                if (node->unk_3E == 7) {
                    goto out3;
                }
                if (node == NULL) {
                    goto out3;
                }
                node->unk_3E = 0;
            }
        }
    out3:
        idx = 1 - lbl_80385F14;
        lbl_80385F14 = idx;
        fn_800902B0(obj, obj->unk_4C, idx);
        obj->unk_40[lbl_80385F14] = 1;
        obj->unk_46 = 8;
        obj->unk_54 = 0x50000;
        break;

    case 4:
        node = obj->unk_38[lbl_80385F14];
        if (node != NULL) {
            if (node->unk_3E == 2 || node->unk_3E == 1) {
                fn_8018E0AC(node->unk_38);
                node->unk_3E = 3;
            } else {
                fn_8001747C(lbl_8020B43C);
            }
        }
        obj->unk_46 = 0xA;
        break;

    case 5:
        if (obj->unk_46 == 7) {
            break;
        }
        node = obj->unk_38[lbl_80385F14];
        if (node == NULL) {
            goto out5;
        }
        if (node == NULL) {
            goto out5;
        }
        if (node->unk_3E == 5) {
            fn_8018E7A8(node->unk_38);
            fn_8018DB88(node->unk_38);
            node->unk_3E = 0;
        } else if (node->unk_3E == 7) {
            fn_8018E7A8(node->unk_38);
            fn_8018DB88(node->unk_38);
            node->unk_3E = 0;
        } else {
            if (node == NULL) {
                goto out5;
            }
            node->unk_3E = 0;
        }
    out5:
        lbl_80385F14 = 1 - lbl_80385F14;
        if (lbl_802A2D20[0xA8] != 0) {
            if ((s8)lbl_802A2D20[0] > 0) {
                goto do5;
            }
            if ((s8)lbl_802A2D20[1] != 0) {
                break;
            }
        }
    do5:
        fn_800902B0(obj, lbl_8022CC50[lbl_802A2B60[0x13C] + obj->unk_4C],
                     lbl_80385F14);
        obj->unk_40[lbl_80385F14] = 0;
        obj->unk_46 = 0xB;
        obj->unk_54 = 0x50000;
        break;

    case 6:
        node6 = obj->unk_38[lbl_80385F14];
        if (node6 == NULL) {
            goto out6;
        }
        v6 = obj->unk_4C * 0x3C;
        if (node6 == NULL) {
            goto out6;
        }
        if (node6->unk_3E == 5) {
            if (v6 <= 0) {
                fn_8018E7A8(node6->unk_38);
                fn_8018DB88(node6->unk_38);
                node6->unk_3E = 0;
            } else {
                fn_8018E1B8(node6->unk_38, v6 * 0x3E8 / 60);
                node6->unk_3E = 7;
                node6->unk_44 = v6 * 0x444;
            }
        } else if (node6->unk_3E == 7) {
            if (v6 <= 0) {
                fn_8018E7A8(node6->unk_38);
                fn_8018DB88(node6->unk_38);
                node6->unk_3E = 0;
            }
        } else {
            if (node6 == NULL) {
                goto out6;
            }
            node6->unk_3E = 0;
        }
    out6:
        lbl_80385F14 = 1 - lbl_80385F14;
        obj->unk_46 = 0xC;
        break;

    case 7:
        if (obj->unk_46 != 0xC) {
            break;
        }
        if (lbl_802A2B60[0x13C] != 0xE) {
            break;
        }
        idx = 1 - lbl_80385F14;
        lbl_80385F14 = idx;
        fn_80090154(obj, lbl_8022CC50[lbl_802A2B60[0x13C] + obj->unk_4C], idx);
        obj->unk_46 = 7;
        break;
    }
}

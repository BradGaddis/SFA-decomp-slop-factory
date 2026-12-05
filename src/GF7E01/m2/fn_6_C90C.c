#include "types.h"

extern u8 lbl_6_data_0[];
extern u8 lbl_8021D06C[];
extern u8 lbl_802995E0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E40[];

void fn_8001D904();
s32 fn_8001CAB4(s32);
u32 fn_8001C924(u32);
char *fn_801FA8E4(char *, char *);
s32 fn_8001E43C();

void fn_6_C90C(u8 *arg0) {
    u8 *src;
    u8 *srcl;
    u8 *dst;
    u8 *dst2;
    u32 *data;
    u8 *p;
    u8 *ps;
    u8 *pd;
    u8 *pd2;
    u8 *pt;
    u8 *ret;
    s32 i;
    u32 t;
    u8 v;

    data = (u32 *) lbl_6_data_0;
    fn_8001D904();
    src = lbl_802995E0;
    t = data[0x157 + ((s8) M2C_FIELD(src, u8 *, 0x4)) * 2];
    dst = lbl_802A2E40;
    M2C_FIELD(src, u8 *, 0x3) = (u8) t;
    M2C_FIELD(dst, u8 *, 0x0) = (u8) t;
    M2C_FIELD(dst, u8 *, 0x1) = M2C_FIELD(src, u8 *, 0x6);
    M2C_FIELD(dst, u8 *, 0x2) = M2C_FIELD(src, u8 *, 0x8);
    M2C_FIELD(dst, u8 *, 0x5) = 4;
    M2C_FIELD(dst, u8 *, 0x4) = M2C_FIELD(src, u8 *, 0xF);
    M2C_FIELD(dst, u8 *, 0x7) = M2C_FIELD(src, u8 *, 0xC);
    M2C_FIELD(dst, u8 *, 0x3) = M2C_FIELD(src, u8 *, 0xD);
    M2C_FIELD(dst, u8 *, 0xF) = M2C_FIELD(src, u8 *, 0xE);
    M2C_FIELD(dst, u8 *, 0x8) = M2C_FIELD(src, u8 *, 0xA);
    M2C_FIELD(dst, u8 *, 0x9) = 0;
    M2C_FIELD(dst, u8 *, 0xA) = M2C_FIELD(src, u8 *, 0xB);
    M2C_FIELD(dst, u8 *, 0x10) = 0;
    switch ((s32) (s8) M2C_FIELD(src, u8 *, 0x10)) {
    case 0:
        M2C_FIELD(dst, u8 *, 0x11) = 1;
        break;
    case 1:
        v = M2C_FIELD(src, u8 *, 0x11);
        M2C_FIELD(dst, u8 *, 0x11) = 1;
        switch ((s32) (s8) v) {
        case 0:
            M2C_FIELD(dst, u8 *, 0x12) = 2;
            break;
        case 1:
            M2C_FIELD(dst, u8 *, 0x12) = 1;
            break;
        }
    case 2:
        switch ((s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x11)) {
        case 0:
            M2C_FIELD(lbl_802A2E40, u8 *, 0x11) = 1;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x12) = 2;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x13) = 3;
            break;
        case 1:
            M2C_FIELD(lbl_802A2E40, u8 *, 0x11) = 1;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x12) = 1;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x13) = 1;
            break;
        case 2:
            M2C_FIELD(lbl_802A2E40, u8 *, 0x11) = 0;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x12) = 1;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x13) = 1;
            break;
        case 3:
            M2C_FIELD(lbl_802A2E40, u8 *, 0x11) = 1;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x12) = 2;
            M2C_FIELD(lbl_802A2E40, u8 *, 0x13) = 2;
            break;
        }
        break;
    }
    dst2 = lbl_802A2B60;
    M2C_FIELD(dst2, u8 *, 0x152) = 0;
    srcl = lbl_802995E0;
    pd = lbl_802A2E40;
    pd2 = dst2;
    p = arg0 + 0x2DC;
    ps = srcl;
    pt = (u8 *) data + 0x650;
    i = 0;
    for (; i < (s32) (s8) M2C_FIELD(srcl, u8 *, 0x1A); i++) {
        ret = (u8 *) fn_8001CAB4((s32) (s8) M2C_FIELD(p, u8 *, 0x21));
        M2C_FIELD(pd, u8 *, 0xB) = M2C_FIELD(p, u8 *, 0x11);
        M2C_FIELD(pd2, u8 *, 0x120) = (u8) ((u32 *) pt)[(s8) M2C_FIELD(ret, u8 *, 0x10)];
        M2C_FIELD(pd2, u8 *, 0x124) = ((s32) M2C_FIELD(pd2, u8 *, 0x120) == 2) ? 0 : 2;
        M2C_FIELD(pd2, u8 *, 0x121) = (u8) (((s8) M2C_FIELD(ret, u8 *, 0x17)) == 0);
        M2C_FIELD(pd2, u8 *, 0x122) = (u8) (((s8) M2C_FIELD(ret, u8 *, 0x15)) == 0);
        M2C_FIELD(pd2, u8 *, 0x123) = (u8) (((s8) M2C_FIELD(ret, u8 *, 0x16)) == 0);
        M2C_FIELD(pd2, u8 *, 0x125) = M2C_FIELD(ret, u8 *, 0x18);
        M2C_FIELD(pd2, u8 *, 0x126) = M2C_FIELD(ps, u8 *, 0x13);
        fn_801FA8E4((char *) (p + 0x2A), (char *) fn_8001C924((u32) (s8) M2C_FIELD(p, u8 *, 0x21)));
        if (M2C_FIELD(p, u32 *, 0x0) == 0xB) {
            M2C_FIELD(dst2, u8 *, 0x152) = (u8) (M2C_FIELD(dst2, u8 *, 0x152) | (1 << i));
        }
        ps += 1;
        pd += 1;
        pd2 += 7;
        p += 0x3C;
    }
    M2C_FIELD(lbl_802A2E40, u8 *, 0x6) = (u8) (M2C_FIELD(lbl_8021D06C + (((s8) M2C_FIELD(src, u8 *, 0x4)) * 7) + 4, u8 *, 0)
                                   | (M2C_FIELD(lbl_8021D06C + (((s8) M2C_FIELD(src, u8 *, 0x4)) * 7) + 1, u8 *, 0)
                                      & ((u8 *) ((u8 *) data + 0x5DC))[(((s8) M2C_FIELD(src, u8 *, 0x6)) * 0xC) + 1]));
    M2C_FIELD(lbl_802995E0, u32 *, 0x24) = (u32) fn_8001E43C();
}

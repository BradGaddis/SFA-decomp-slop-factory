#include "types.h"

void fn_8019EA08(void *);
void fn_801A3D24();
s32 fn_801A282C(void *);
s32 fn_801A2E28(void *);
s32 fn_801A18F8(u32);
s32 fn_801A55AC(u32);
s32 fn_801A55CC(u32);
void fn_801A55EC(u32, s32);
void fn_801A560C(u32, s32);
s32 fn_801A829C(u32);
s32 fn_80198114(u32);
s32 fn_8019815C(u32);
void fn_80198E40(u32);
s32 fn_80198EB4(u32);
void *memset(void *, s32, u32);

extern u8 lbl_80217A48[];
extern u8 lbl_80350B70[];
extern u32 lbl_8034AEB0;

void fn_801A3A1C(u8 *arg0) {
    u32 buf[2];
    u8 *p;
    u8 *g;
    s32 i;
    s32 n;
    s32 n2;
    s32 r;
    s32 st;
    u32 v4;

    g = lbl_80350B70;
    if (arg0 == NULL) {
        fn_8019EA08(lbl_80217A48);
        return;
    }
    st = M2C_FIELD(arg0, s8 *, 1);
    if (st == 3) {
        if (fn_80198EB4(M2C_FIELD(arg0, u32 *, 4)) != 3) {
            goto tail;
        }
        n = fn_8019815C(M2C_FIELD(arg0, u32 *, 4));
        p = arg0;
        M2C_FIELD(g, s32 *, 0xC) = n;
        i = 0;
        while (i < n) {
            r = (*(s32 (**)(void *, u32)) ((u8 *) (*(u32 **) M2C_FIELD(p, u32 *, 0x18)) + 0x24))(M2C_FIELD(p, void **, 0x18), 1);
            M2C_FIELD(g, s32 *, 8) = r;
            if (r >= 0x40) {
                break;
            }
            p += 4;
            i++;
        }
        if (i != n) {
            goto tail;
        }
        fn_801A560C(M2C_FIELD(arg0, u32 *, 0xC), 0);
        M2C_FIELD(arg0, s8 *, 1) = 4;
    } else if (st == 1) {
        fn_801A3D24();
    } else if (st == 2) {
        n = M2C_FIELD(arg0, u32 *, 0xC);
        v4 = M2C_FIELD(arg0, u32 *, 4);
        n2 = fn_801A55CC(n);
        i = fn_801A55AC(n);
        if (n2 >= M2C_FIELD(arg0, s32 *, 0x48) * 2 || i <= fn_80198114(v4) || fn_80198EB4(M2C_FIELD(arg0, u32 *, 4)) == 3) {
            if (M2C_FIELD(arg0, s8 *, 0x70) == 0) {
                if (M2C_FIELD(arg0, s8 *, 0x72) == 0) {
                    fn_801A55EC(n, 1);
                    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                    M2C_FIELD(arg0, u32 *, 0xA0) = lbl_8034AEB0;
                }
                M2C_FIELD(arg0, s8 *, 1) = 3;
            }
            M2C_FIELD(arg0, u8 *, 0x71) = 1;
        }
        if (fn_80198EB4(M2C_FIELD(arg0, u32 *, 4)) != 3) {
            goto tail;
        }
        n2 = fn_801A282C(arg0);
        p = arg0;
        i = 0;
        n = M2C_FIELD(arg0, s32 *, 0x48) * n2 * 2;
        while (i < n2) {
            u32 *obj;

            obj = M2C_FIELD(p, u32 **, 0x18);
            r = (*(s32 (**)(void *, s32, s32, void *)) ((u8 *) (*(u32 **) obj) + 0x18))((void *) obj, 0, n, buf);
            memset((void *) buf[0], 0, buf[1]);
            (*(s32 (**)(void *, s32, void *)) ((u8 *) (*(u32 **) obj) + 0x20))((void *) obj, 1, buf);
            p += 4;
            i++;
        }
    } else if (st == 4) {
        M2C_FIELD(g, s32 *, 4) = fn_801A55CC(M2C_FIELD(arg0, u32 *, 0xC));
        if (fn_801A55CC(M2C_FIELD(arg0, u32 *, 0xC)) <= 0) {
            fn_801A55EC(M2C_FIELD(arg0, u32 *, 0xC), 0);
            M2C_FIELD(arg0, s8 *, 1) = 5;
        }
    }
tail:
    if (M2C_FIELD(arg0, u32 *, 8) != 0 && fn_801A2E28(arg0) != 0) {
        switch (M2C_FIELD(arg0, s8 *, 2)) {
        case 0:
        case 1:
            if (fn_801A18F8(M2C_FIELD(arg0, u32 *, 8)) == 3) {
                fn_80198E40(M2C_FIELD(arg0, u32 *, 4));
            }
            break;
        case 2:
            fn_80198E40(M2C_FIELD(arg0, u32 *, 4));
            break;
        }
    }
    if (M2C_FIELD(arg0, u32 *, 8) != 0 && fn_801A18F8(M2C_FIELD(arg0, u32 *, 8)) == 4) {
        M2C_FIELD(arg0, s16 *, 0x60) = -1;
        M2C_FIELD(arg0, s8 *, 1) = 6;
    }
    if (M2C_FIELD(arg0, u32 *, 0x94) != 0 && fn_801A829C(M2C_FIELD(arg0, u32 *, 0x94)) == 3) {
        M2C_FIELD(arg0, s16 *, 0x60) = -1;
        M2C_FIELD(arg0, s8 *, 1) = 6;
    }
}

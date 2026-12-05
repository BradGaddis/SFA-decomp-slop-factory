#pragma ppc_unroll_factor_limit 4
#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_6_data_5DC;
extern M2C_UNK lbl_8021D06C;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_8029E460;

void fn_6_CC68(u8 *arg0) {
    u8 *q;
    u8 *p3;
    u8 *p2;
    u8 *p1;
    u8 r;
    u8 temp;
    s32 k;
    s32 j;
    s32 i;
    s8 zero;
    s8 neg2;
    u32 eight;

    fn_80177900(0x80000001U);
    memcpy(arg0 + 0x2DC, &lbl_802995E0 + 0x44, 0xF0);
p2 = p3 = (u8 *)&lbl_8029E460;
     p1 = (u8 *)&lbl_6_data_5DC;
    for (i = 0; i < 8; i++) {
        temp = M2C_FIELD(p1, u8 *, 2);
        if (temp != 0) {
            M2C_FIELD(p2, u8 *, 0xBA) = temp;
        }
        p1 += 0xC;
        p2 += 1;
    }
    p1 = (u8 *)&lbl_8021D06C;
    for (j = 0; j < 16; j++) {
        temp = M2C_FIELD(p1, u8 *, 5);
        if (temp != 0) {
            M2C_FIELD(p3, u8 *, 0xAA) = temp;
        }
        p1 += 7;
        p3 += 1;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0) == 0) {
        q = arg0 + 0x2DC;
        zero = 0;
        neg2 = -2;
        eight = 8;
        for (k = 0; k < 4; k++) {
            M2C_FIELD(q, s32 *, 0) = zero;
            M2C_FIELD(q, s8 *, 0x21) = neg2;
            M2C_FIELD(q, s8 *, 0x22) = neg2;
            M2C_FIELD(q, s32 *, 8) = zero;
            M2C_FIELD(q, s8 *, 0x12) = zero;
            M2C_FIELD(q, s32 *, 4) = eight;
            M2C_FIELD(q, s8 *, 0x10) = (s8) k;
            M2C_FIELD(q, s8 *, 0x11) = (s8) k;
            M2C_FIELD(&lbl_802995E0, s8 *, 0x13 + k) = zero;
            q += 0x3C;
        }
    } else {
        q = arg0 + 0x2DC;
        for (k = 0; k < 4; k++) {
            r = fn_8001C7CC(q + 0x2A);
            M2C_FIELD(q, s8 *, 0x21) = r;
            M2C_FIELD(q, s8 *, 0x22) = r;
            M2C_FIELD(q, s32 *, 8) = 0;
            M2C_FIELD(q, s8 *, 0x12) = 0;
            M2C_FIELD(q, s32 *, 0) = 1;
            q += 0x3C;
        }
        switch (M2C_FIELD(arg0, s32 *, 0xAC)) {
          case 2:
            M2C_FIELD(arg0, s32 *, 0x2DC) = 0;
            M2C_FIELD(arg0, s32 *, 0x318) = 0;
            M2C_FIELD(arg0, s32 *, 0x354) = 0;
            M2C_FIELD(arg0, s32 *, 0x390) = 0;
            break;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = -1;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0) == 0) {
        M2C_FIELD(&lbl_802995E0, s8 *, 0xD) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xE) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xF) = 9;
        M2C_FIELD(&lbl_802995E0, s8 *, 8) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 9) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xB) = 1;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xC) = 1;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xA) = 1;
    }
}

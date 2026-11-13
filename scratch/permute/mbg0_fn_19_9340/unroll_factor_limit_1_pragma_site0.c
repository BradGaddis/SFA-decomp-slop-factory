#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_19_bss_18;

u8 fn_19_9340(u16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    u8 *b = (u8 *) &lbl_19_bss_18;
    u8 v5 = arg2;
    u8 v6 = arg3;
    u8 v7 = arg4;
    u8 t0;
    u8 t1;
    u8 t2;

    if (arg0 == 0x5015) {
        if (*(u8 *) (b + 0x358 + 6) == 0) {
            v5 = *(u8 *) (b + 0x178);
        }
        if (*(u8 *) (b + 0x358 + 7) == 0) {
            v6 = *(u8 *) (b + 0x1C4);
        }
        if (*(u8 *) (b + 0x358 + 8) == 0) {
            v7 = *(u8 *) (b + 0x210);
        }
        return (u8) (v5 | ((v7 << 2) | (v6 << 1)));
    }
    if (arg0 == 0x4015) {
        t0 = *(u8 *) (b + 0x358);
        v7 = *(u8 *) (b + 0x24);
        if (t0 != 0) {
            v7 = t0 - 1;
        }
        t1 = *(u8 *) (b + 0x358 + 1);
        v6 = *(u8 *) (b + 0x70);
        if (t1 != 0) {
            v6 = t1 - 1;
        }
        t2 = *(u8 *) (b + 0x358 + 2);
        v5 = *(u8 *) (b + 0xBC);
        if (t2 != 0) {
            v5 = t2 - 1;
        }
        t1 = *(u8 *) (b + 0x358 + 3);
        t0 = *(u8 *) (b + 0x108);
        if (t1 != 0) {
            t0 = t1 - 1;
        }
        t1 = *(u8 *) (b + 0x358 + 4);
        t2 = *(u8 *) (b + 0x154);
        if (t1 != 0) {
            t2 = t1 - 1;
        }
        return (u8) ((((*(u8 *) (b + 0x154 + 0x20) << 7) | (t2 << 4)) | (t0 << 3))
                     | (v5 << 2) | (v6 << 1) | v7);
    }
    switch ((u8) arg0) {
    case 0x90:
        return *(u8 *) (b + 0x2F4 + 0x2D);
    case 0x91:
        break;
    case 0x92:
        return *(u8 *) (b + 0x2F4 + 0x39);
    }
    return 0;
}

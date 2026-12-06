#include "types.h"

extern u32 fn_800A0984(s32, u32);
extern u32 strlen(const char *);
extern u8 *lbl_6_bss_260;
extern u8 lbl_6_data_4C[];

s32 fn_6_9954(u8 *arg0) {
    u32 ret;
    s32 iv;
    s32 d;
    s32 m;
    s32 id;
    s32 toff;
    u8 b;
    u8 *tbl;

    iv = *(u8 *)(arg0 + 0x141);
    toff = (s8) * (u8 *)(arg0 + 0x142) << 3;
    id = (s8) * (u8 *)(arg0 + 0x13D);
    d = iv / 12;
    m = iv % 12;
    tbl = lbl_6_data_4C;

    ret = fn_800A0984(id, 1);
    if (ret != 0) {
        *(s32 *)(lbl_6_bss_260 + 0xB0) = 0;
    }
    if (ret != 0) {
        b = *(u8 *)(arg0 + 0x141);
        if (b < 0x64) {
            if (m != 0) {
                *(u8 *)(arg0 + 0x141) = b - 1;
                goto end;
            }
            if (*(u8 *)(arg0 + 0x141) + 0xB <
                strlen((char *)*(u32 *)(tbl + toff)) / (u32) * (s8 *)(arg0 + 0x14B)) {
                *(u8 *)(arg0 + 0x141) = *(u8 *)(arg0 + 0x141) + 0xB;
                goto end;
            }
            *(u8 *)(arg0 + 0x141) =
                strlen((char *)*(u32 *)(tbl + toff)) / (u32) * (s8 *)(arg0 + 0x14B) - 1;
            goto end;
        }
        if (b < 0xC8) {
            if (b >= 0x67) {
                *(u8 *)(arg0 + 0x141) = b - 1;
                goto end;
            }
            return -1;
        }
        if (b >= 0xC9) {
            *(u8 *)(arg0 + 0x141) = b - 1;
            goto end;
        }
        *(u8 *)(arg0 + 0x141) = 0x67;
        goto end;
    }

    ret = fn_800A0984(id, 2);
    if (ret != 0) {
        *(s32 *)(lbl_6_bss_260 + 0xB0) = 0;
    }
    if (ret != 0) {
        b = *(u8 *)(arg0 + 0x141);
        if (b < 0x64) {
            if (m == 0xB) {
                *(u8 *)(arg0 + 0x141) = b - 0xB;
                goto end;
            }
            if (*(u8 *)(arg0 + 0x141) + 1 <
                strlen((char *)*(u32 *)(tbl + toff)) / (u32) * (s8 *)(arg0 + 0x14B)) {
                *(u8 *)(arg0 + 0x141) = *(u8 *)(arg0 + 0x141) + 1;
                goto end;
            }
            *(u8 *)(arg0 + 0x141) = (s32) * (u8 *)(arg0 + 0x141) / 12 * 12;
            goto end;
        }
        if (b < 0xC8) {
            if (b <= 0x66) {
                *(u8 *)(arg0 + 0x141) = b + 1;
                goto end;
            }
            *(u8 *)(arg0 + 0x141) = 0xC8;
            goto end;
        }
        if (b <= 0xC8) {
            *(u8 *)(arg0 + 0x141) = b + 1;
            goto end;
        }
        return -1;
    }

    ret = fn_800A0984(id, 8);
    if (ret != 0) {
        *(s32 *)(lbl_6_bss_260 + 0xB0) = 0;
    }
    if (ret != 0) {
        b = *(u8 *)(arg0 + 0x141);
        if (b == 0x64) {
            *(u8 *)(arg0 + 0x141) = 0x31;
            goto end;
        }
        if (b == 0x65) {
            *(u8 *)(arg0 + 0x141) = 0x32;
            goto end;
        }
        if (b == 0x66) {
            *(u8 *)(arg0 + 0x141) = 0x32;
            goto end;
        }
        if (b == 0x67) {
            *(u8 *)(arg0 + 0x141) = 0x34;
            goto end;
        }
        if (b == 0xC8) {
            *(u8 *)(arg0 + 0x141) = 0x37;
            goto end;
        }
        if (b == 0xC9) {
            *(u8 *)(arg0 + 0x141) = 0x3A;
            goto end;
        }
        if (d != 0) {
            *(u8 *)(arg0 + 0x141) = b - 0xC;
            goto end;
        }
        return -1;
    }

    ret = fn_800A0984(id, 4);
    if (ret != 0) {
        *(s32 *)(lbl_6_bss_260 + 0xB0) = 0;
    }
    if (ret != 0) {
        if (*(u8 *)(arg0 + 0x141) + 0xC <
            strlen((char *)*(u32 *)(tbl + toff)) / (u32) * (s8 *)(arg0 + 0x14B)) {
            *(u8 *)(arg0 + 0x141) = *(u8 *)(arg0 + 0x141) + 0xC;
            goto end;
        }
        if (*(u8 *)(arg0 + 0x141) >= 0x64) {
            return -1;
        }
        if (m <= 2) {
            *(u8 *)(arg0 + 0x141) = 0x66;
        } else if (m <= 5) {
            *(u8 *)(arg0 + 0x141) = 0x67;
        } else if (m <= 8) {
            *(u8 *)(arg0 + 0x141) = 0xC8;
        } else {
            *(u8 *)(arg0 + 0x141) = 0xC9;
        }
        goto end;
    }
    return 0;

end:
    id = *(u8 *)(arg0 + 0x141);
    tbl = lbl_6_data_4C;
    toff = (s8) * (u8 *)(arg0 + 0x142) << 3;
    if ((u32)id < 0x64) {
        if ((u32)id >= strlen((char *)*(u32 *)(tbl + toff)) / (u32) * (s8 *)(arg0 + 0x14B)) {
            do {
                id = (u8)(*(u8 *)(arg0 + 0x141) - 0xC);
                *(u8 *)(arg0 + 0x141) = id;
            } while ((u32)id >=
                     strlen((char *)*(u32 *)(tbl + toff)) / (u32) * (s8 *)(arg0 + 0x14B));
        }
    }
    return 1;
}

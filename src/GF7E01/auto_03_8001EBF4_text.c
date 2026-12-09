#include "types.h"

__declspec(section ".data") extern u8 lbl_80223560[];
__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802A3050[];

u32 fn_8001EBF4(u32 arg0, u8 *arg1) {
    u32 acc = 0xFFFFFFFFU;
    u32 crc;
    u32 n;
    u32 zero = 0;

    for (n = arg0; n > zero; n--) {
        acc ^= (u32)*arg1 << 24;
        if (acc & 0x80000000U) {
            crc = (acc << 1) ^ 0x04C11DB7U;
        } else {
            crc = acc << 1;
        }
        if (crc & 0x80000000U) {
            crc = (crc << 1) ^ 0x04C11DB7U;
        } else {
            crc = crc << 1;
        }
        if (crc & 0x80000000U) {
            crc = (crc << 1) ^ 0x04C11DB7U;
        } else {
            crc = crc << 1;
        }
        if (crc & 0x80000000U) {
            crc = (crc << 1) ^ 0x04C11DB7U;
        } else {
            crc = crc << 1;
        }
        if (crc & 0x80000000U) {
            crc = (crc << 1) ^ 0x04C11DB7U;
        } else {
            crc = crc << 1;
        }
        if (crc & 0x80000000U) {
            crc = (crc << 1) ^ 0x04C11DB7U;
        } else {
            crc = crc << 1;
        }
        if (crc & 0x80000000U) {
            crc = (crc << 1) ^ 0x04C11DB7U;
        } else {
            crc = crc << 1;
        }
        if (crc & 0x80000000U) {
            crc = (crc << 1) ^ 0x04C11DB7U;
        } else {
            crc = crc << 1;
        }
        acc = crc;
        arg1++;
    }
    return ~acc;
}

u32 fn_8001ECC4(u32 arg0, u32 arg1) {
    if ((s32)arg0 < 0 || (s32)arg0 >= 0x3B) {
        return 0U;
    }
    return (((1 << arg1) & lbl_80223560[arg0 * 0x14 + 6]) != 0);
}

u32 fn_8001ED0C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6) {
    s32 i = arg0;
    s32 end = arg6;
    u32 flags = arg2;
    u8 *p;

    if (flags & 8) {
        flags |= 4;
    }
    switch (i) {
    case 0:
        i = 0;
        end = 0x2A;
        break;
    case 1:
        i = 0x2B;
        end = 0x3A;
        break;
    }
    for (; i <= end; i++) {
        p = (u8 *)lbl_80223560 + i * 0x14;
        if ((s32)arg1 == p[2] && (flags & 7 & p[6])) {
            break;
        }
    }
    if (i <= end) {
        return i;
    }
    return 0xFFFFFFFFU;
}

u32 fn_8001EDAC(u32 arg0) {
    u32 idx = arg0;

    if ((s32)idx < 0 || (s32)idx >= 0x3B) {
        idx = 0;
    }
    return (u32)lbl_80223560[idx * 0x14];
}

u32 fn_8001EDD4(u32 arg0) {
    u32 idx = arg0;

    if ((s32)idx < 0 || (s32)idx >= 0x3B) {
        idx = 0;
    }
    return (u32)lbl_80223560[idx * 0x14 + 2];
}

u32 fn_8001EE00(u32 arg0) {
    u8 *t;
    if ((s32)arg0 < 0 || (s32)arg0 >= 0x3B) {
        return 0U;
    }
    t = (u8 *)lbl_80223560;
    return (u32)t[arg0 * 0x14 + 4];
}

u32 fn_8001EE30(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 idx = *(u16 *)((u8 *)arg0 + 0x28);
    u8 *e;
    s32 v;
    u8 t;

    if (idx >= 0xA8U) {
        idx = 0;
    }
    e = &lbl_802A3050[idx * 0x28];
    if (*(u16 *)(lbl_802A2B60 + 0x14A) & 0x40) {
        return 0U;
    }
    if (*(u8 *)((u8 *)arg0 + 0x20) == 3) {
        v = *(s16 *)(e + 0x12);
    } else {
        v = -*(s16 *)(e + 0x18);
    }
    t = *(u8 *)((u8 *)arg0 + 0x2A);
    if (t < 4U && lbl_802A2B60[t * 7 + 0x126] >= 2U) {
        v *= 2;
    }
    return (u32)v;
}

u32 fn_8001EEC0(u32 arg0, u32 arg1) {
    u16 idx = *(u16 *)((u8 *)arg0 + 0x28);
    u8 *e;

    if (idx >= 0xA8U) {
        idx = 0;
    }
    e = &lbl_802A3050[idx * 0x28];
    if (*(u8 *)((u8 *)arg0 + 0x20) == 3) {
        return (u32)*(s16 *)(e + 0xE);
    }
    return (u32)*(s16 *)(e + 0x14);
}

u32 fn_8001EF00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 idx = *(u16 *)((u8 *)arg0 + 0x28);
    u8 *e;
    u8 t;
    s32 v;

    if (idx >= 0xA8U) {
        idx = 0;
    }
    e = &lbl_802A3050[idx * 0x28];
    if (*(u16 *)(lbl_802A2B60 + 0x14A) & 0x40) {
        return 0U;
    }
    if (*(u8 *)((u8 *)arg0 + 0x20) == 3) {
        v = *(s16 *)(e + 0x12);
    } else {
        v = *(s16 *)(e + 0x18);
    }
    t = *(u8 *)((u8 *)arg0 + 0x2A);
    if (t < 4U && lbl_802A2B60[t * 7 + 0x126] >= 2U && t != (u8)arg1) {
        v *= 2;
    }
    if ((u8)arg1 >= 4U) {
        v /= 5;
    }
    return (u32)v;
}

u32 fn_8001EFBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 idx = *(u16 *)((u8 *)arg0 + 0x28);
    u16 i0;
    u8 *e;
    u8 t;
    s32 v;

    if ((s32)idx < 0 || (s32)idx >= 0xA8) {
        return 0U;
    }
    if (*(u16 *)(lbl_802A2B60 + 0x14A) & 0x40) {
        return 0U;
    }
    i0 = idx;
    if (idx >= 0xA8U) {
        i0 = 0;
    }
    e = &lbl_802A3050[i0 * 0x28];
    if (*(u8 *)((u8 *)arg0 + 0x20) == 3) {
        v = *(s16 *)(e + 0x10);
    } else {
        if (((s32)idx == 0x17 || (s32)idx == 0x20) && (u8)arg1 == *(u8 *)((u8 *)arg0 + 0x2A)) {
            return 0U;
        }
        v = *(s16 *)(e + 0x16);
    }
    t = *(u8 *)((u8 *)arg0 + 0x2A);
    if (t < 4U && lbl_802A2B60[t * 7 + 0x126] >= 2U && t != (u8)arg1) {
        v *= 2;
    }
    if ((u8)arg1 >= 4U) {
        v /= 5;
    }
    return (u32)v;
}

u32 fn_8001F0BC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 idx = *(u16 *)((u8 *)arg0 + 0x28);
    u8 *e;
    s32 v;
    u8 t;

    if (idx >= 0xA8U) {
        idx = 0;
    }
    e = &lbl_802A3050[idx * 0x28];
    if (*(u16 *)(lbl_802A2B60 + 0x14A) & 0x40) {
        return 0U;
    }
    if (*(u8 *)((u8 *)arg0 + 0x20) == 3) {
        v = *(s16 *)(e + 0xE);
    } else {
        v = *(s16 *)(e + 0x14);
    }
    if (lbl_802A2B60[0x13D] == 0 && *(u8 *)((u8 *)arg0 + 0x2A) == (u8)arg1) {
        v /= 10;
    } else {
        t = *(u8 *)((u8 *)arg0 + 0x2A);
        if (t < 4U && lbl_802A2B60[t * 7 + 0x126] >= 2U && t != (u8)arg1) {
            v *= 2;
        }
    }
    return (u32)v;
}

u32 fn_8001F194(u32 arg0, u32 arg1) {
    u32 idx = arg0;

    if ((u16)idx >= 0xA8U) {
        idx = 0;
    }
    return (u32)((u8 *)lbl_802A3050 + (u16)idx * 0x28);
}

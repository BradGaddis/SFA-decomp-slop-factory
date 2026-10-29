#include "types.h"

extern u8 fn_800B4BE8[];
extern u8 fn_800B624C[];
extern u8 fn_800B76E8[];
extern u8 fn_800BD640[];

__declspec(section ".data") u32 jumptable_80259F3C[0x1] = {
    (u32)((u8 *)&fn_800B4BE8 + 0x117C),
};
__declspec(section ".data") u32 blob_80259F40[0x1] = {
    (u32)((u8 *)&fn_800B4BE8 + 0x1188),
};
__declspec(section ".data") u32 blob_80259F44[0x1] = {
    (u32)((u8 *)&fn_800B4BE8 + 0x1194),
};
__declspec(section ".data") u32 blob_80259F48[0x1] = {
    (u32)((u8 *)&fn_800B4BE8 + 0x11A0),
};
__declspec(section ".data") u32 blob_80259F4C[0x1] = {
    (u32)((u8 *)&fn_800B4BE8 + 0x11AC),
};
__declspec(section ".data") u32 blob_80259F50[0x1] = {
    (u32)((u8 *)&fn_800B4BE8 + 0x11B8),
};
__declspec(section ".data") u32 blob_80259F54[0x1] = {
    (u32)((u8 *)&fn_800B4BE8 + 0x11C4),
};

__declspec(section ".data") u32 jumptable_80259F58[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x360),
};
__declspec(section ".data") u32 blob_80259F5C[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x36C),
};
__declspec(section ".data") u32 blob_80259F60[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x378),
};
__declspec(section ".data") u32 blob_80259F64[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x384),
};
__declspec(section ".data") u32 blob_80259F68[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x390),
};
__declspec(section ".data") u32 blob_80259F6C[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x39C),
};
__declspec(section ".data") u32 blob_80259F70[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3A8),
};
__declspec(section ".data") u32 blob_80259F74[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3B4),
};
__declspec(section ".data") u32 blob_80259F78[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3C0),
};
__declspec(section ".data") u32 blob_80259F7C[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3CC),
};
__declspec(section ".data") u32 blob_80259F80[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3D8),
};
__declspec(section ".data") u32 blob_80259F84[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3E4),
};
__declspec(section ".data") u32 blob_80259F88[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3F0),
};
__declspec(section ".data") u32 blob_80259F8C[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x3FC),
};
__declspec(section ".data") u32 blob_80259F90[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x408),
};
__declspec(section ".data") u32 blob_80259F94[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x414),
};
__declspec(section ".data") u32 blob_80259F98[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x420),
};
__declspec(section ".data") u32 blob_80259F9C[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x42C),
};
__declspec(section ".data") u32 blob_80259FA0[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x438),
};
__declspec(section ".data") u32 blob_80259FA4[0x1] = {
    (u32)((u8 *)&fn_800B624C + 0x444),
};

__declspec(section ".data") u32 jumptable_80259FA8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x134),
};
__declspec(section ".data") u32 blob_80259FAC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x154),
};
__declspec(section ".data") u32 blob_80259FB0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x114),
};
__declspec(section ".data") u32 blob_80259FB4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x808),
};
__declspec(section ".data") u32 blob_80259FB8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_80259FBC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_80259FC0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_80259FC4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x558),
};
__declspec(section ".data") u32 blob_80259FC8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_80259FCC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x274),
};
__declspec(section ".data") u32 blob_80259FD0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x174),
};
__declspec(section ".data") u32 blob_80259FD4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1C0),
};
__declspec(section ".data") u32 blob_80259FD8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x244),
};
__declspec(section ".data") u32 blob_80259FDC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x294),
};
__declspec(section ".data") u32 blob_80259FE0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x2B4),
};
__declspec(section ".data") u32 blob_80259FE4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x300),
};
__declspec(section ".data") u32 blob_80259FE8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x320),
};
__declspec(section ".data") u32 blob_80259FEC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x360),
};
__declspec(section ".data") u32 blob_80259FF0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_80259FF4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x340),
};
__declspec(section ".data") u32 blob_80259FF8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_80259FFC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A000[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x578),
};
__declspec(section ".data") u32 blob_8025A004[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x538),
};
__declspec(section ".data") u32 blob_8025A008[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x518),
};
__declspec(section ".data") u32 blob_8025A00C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x598),
};
__declspec(section ".data") u32 blob_8025A010[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x758),
};
__declspec(section ".data") u32 blob_8025A014[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x7BC),
};
__declspec(section ".data") u32 blob_8025A018[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x4B4),
};
__declspec(section ".data") u32 blob_8025A01C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x4F8),
};
__declspec(section ".data") u32 blob_8025A020[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A024[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x3A4),
};
__declspec(section ".data") u32 blob_8025A028[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x3C4),
};
__declspec(section ".data") u32 blob_8025A02C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x3E4),
};
__declspec(section ".data") u32 blob_8025A030[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x5B8),
};
__declspec(section ".data") u32 blob_8025A034[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x5FC),
};
__declspec(section ".data") u32 blob_8025A038[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x61C),
};
__declspec(section ".data") u32 blob_8025A03C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A040[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x404),
};
__declspec(section ".data") u32 blob_8025A044[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x63C),
};
__declspec(section ".data") u32 blob_8025A048[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x65C),
};
__declspec(section ".data") u32 blob_8025A04C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x6A0),
};
__declspec(section ".data") u32 blob_8025A050[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x6C0),
};
__declspec(section ".data") u32 blob_8025A054[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x70C),
};
__declspec(section ".data") u32 blob_8025A058[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xD8),
};
__declspec(section ".data") u32 blob_8025A05C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1E0),
};
__declspec(section ".data") u32 blob_8025A060[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x224),
};
__declspec(section ".data") u32 blob_8025A064[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A068[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x7DC),
};
__declspec(section ".data") u32 blob_8025A06C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x8B8),
};
__declspec(section ".data") u32 blob_8025A070[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x8F4),
};
__declspec(section ".data") u32 blob_8025A074[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x914),
};
__declspec(section ".data") u32 blob_8025A078[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x934),
};
__declspec(section ".data") u32 blob_8025A07C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A080[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A084[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A088[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A08C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A090[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A094[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A098[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x954),
};
__declspec(section ".data") u32 blob_8025A09C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0A0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0A4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0A8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0AC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xA40),
};
__declspec(section ".data") u32 blob_8025A0B0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0B4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0B8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0BC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0C0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xAF8),
};
__declspec(section ".data") u32 blob_8025A0C4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0C8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0CC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0D0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0D4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0D8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0DC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0E0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0E4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0E8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0EC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0F0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xDB8),
};
__declspec(section ".data") u32 blob_8025A0F4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xDD8),
};
__declspec(section ".data") u32 blob_8025A0F8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A0FC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A100[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A104[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A108[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xDF8),
};
__declspec(section ".data") u32 blob_8025A10C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xE18),
};
__declspec(section ".data") u32 blob_8025A110[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A114[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xE38),
};
__declspec(section ".data") u32 blob_8025A118[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xE58),
};
__declspec(section ".data") u32 blob_8025A11C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xE78),
};
__declspec(section ".data") u32 blob_8025A120[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A124[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xE98),
};
__declspec(section ".data") u32 blob_8025A128[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xEB8),
};
__declspec(section ".data") u32 blob_8025A12C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xF38),
};
__declspec(section ".data") u32 blob_8025A130[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xED8),
};
__declspec(section ".data") u32 blob_8025A134[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A138[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xEF8),
};
__declspec(section ".data") u32 blob_8025A13C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xF18),
};
__declspec(section ".data") u32 blob_8025A140[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A144[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xC30),
};
__declspec(section ".data") u32 blob_8025A148[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A14C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xA2C),
};
__declspec(section ".data") u32 blob_8025A150[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xA18),
};
__declspec(section ".data") u32 blob_8025A154[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A158[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A15C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A160[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A164[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xF58),
};
__declspec(section ".data") u32 blob_8025A168[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xFB4),
};
__declspec(section ".data") u32 blob_8025A16C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A170[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A174[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1014),
};
__declspec(section ".data") u32 blob_8025A178[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A17C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x12F0),
};
__declspec(section ".data") u32 blob_8025A180[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A184[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A188[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A18C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A190[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A194[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1388),
};
__declspec(section ".data") u32 blob_8025A198[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A19C[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1A0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1A4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1A8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1AC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1B0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1B4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1B8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1BC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1C0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xF94),
};
__declspec(section ".data") u32 blob_8025A1C4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1C8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1CC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0xFD4),
};
__declspec(section ".data") u32 blob_8025A1D0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1458),
};
__declspec(section ".data") u32 blob_8025A1D4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1518),
};
__declspec(section ".data") u32 blob_8025A1D8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1DC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1110),
};
__declspec(section ".data") u32 blob_8025A1E0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1E4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1130),
};
__declspec(section ".data") u32 blob_8025A1E8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1150),
};
__declspec(section ".data") u32 blob_8025A1EC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A1F0[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1170),
};
__declspec(section ".data") u32 blob_8025A1F4[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1190),
};
__declspec(section ".data") u32 blob_8025A1F8[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x11B0),
};
__declspec(section ".data") u32 blob_8025A1FC[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A200[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1534),
};
__declspec(section ".data") u32 blob_8025A204[0x1] = {
    (u32)((u8 *)&fn_800B76E8 + 0x1034),
};

__declspec(section ".data") u32 jumptable_8025A208[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x2060),
};
__declspec(section ".data") u32 blob_8025A20C[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x206C),
};
__declspec(section ".data") u32 blob_8025A210[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x2094),
};
__declspec(section ".data") u32 blob_8025A214[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x20A0),
};
__declspec(section ".data") u32 blob_8025A218[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x20AC),
};
__declspec(section ".data") u32 blob_8025A21C[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x20B8),
};
__declspec(section ".data") u32 blob_8025A220[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x20E0),
};
__declspec(section ".data") u32 blob_8025A224[0x1] = {
    (u32)((u8 *)&fn_800BD640 + 0x2108),
};


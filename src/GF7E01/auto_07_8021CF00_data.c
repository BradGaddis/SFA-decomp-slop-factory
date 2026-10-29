#include "types.h"

extern u8 fn_8000ECC8[];
extern u8 main[];

__declspec(section ".data") u32 lbl_8021CF00[0x4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

__declspec(section ".data") u32 jumptable_8021CF10[0x1] = {
    (u32)((u8 *)&main + 0x3F0),
};
__declspec(section ".data") u32 blob_8021CF14[0x1] = {
    (u32)((u8 *)&main + 0x410),
};
__declspec(section ".data") u32 blob_8021CF18[0x1] = {
    (u32)((u8 *)&main + 0x488),
};
__declspec(section ".data") u32 blob_8021CF1C[0x1] = {
    (u32)((u8 *)&main + 0x534),
};
__declspec(section ".data") u32 blob_8021CF20[0x1] = {
    (u32)((u8 *)&main + 0x570),
};
__declspec(section ".data") u32 blob_8021CF24[0x1] = {
    (u32)((u8 *)&main + 0x5AC),
};
__declspec(section ".data") u32 blob_8021CF28[0x1] = {
    (u32)((u8 *)&main + 0x5C4),
};
__declspec(section ".data") u32 blob_8021CF2C[0x1] = {
    (u32)((u8 *)&main + 0x5E8),
};
__declspec(section ".data") u32 blob_8021CF30[0x1] = {
    (u32)((u8 *)&main + 0x600),
};

__declspec(section ".data") u32 lbl_8021CF34[0x1] = {
    0x00000000,
};

__declspec(section ".data") u32 lbl_8021CF38[0x4D] = {
    0x00020000, 0x00010001, 0x02000102, 0x03000102, 0x00000000, 0x00000304, 0x00010400, 0x00000000, 0x00040501, 0x00030700, 0x00000000, 0x05060000, 0x08000000, 0x00000106, 0x07000009, 0x00000000, 0x00000708, 0x00010A00, 0x00000000, 0x00080901, 0x000B0C00, 0x00000000, 0x090A0001, 0x0D000000, 0x0000010A, 0x0B01000E, 0x0F000000, 0x00000B0C, 0x00011000, 0x00000000, 0x010C0D00, 0x01110000, 0x00000000, 0x0D0E0001, 0x12000000, 0x0000000E, 0x0F010013, 0x15000000, 0x00000F12, 0x00010000, 0x00000000, 0x01121301, 0x00161700, 0x00000000, 0x13140100, 0x00000003, 0x00000114, 0x15000118, 0x00000400, 0x00011516, 0x00011900, 0x00000000, 0x00161801, 0x001A1C00, 0x00000000, 0x18190001, 0x1D000000, 0x00000119, 0x1A00011E, 0x00000000, 0x00001A1B, 0x01001F20, 0x00000000, 0x001B1C00, 0x01000000, 0x05000001, 0x1C1D0100, 0x00000000, 0x0000001D, 0x1E000122, 0x00000600, 0x00001E1F, 0x00012324, 0x00000000, 0x001FFF02, 0x00000000, 0x00000700,
};

__declspec(section ".data") u32 lbl_8021D06C[0x1C] = {
    0x07070700, 0x00010101, 0x01010101, 0x00000404, 0x04040401, 0x01070707, 0x00000000, 0x07070700, 0x00000007, 0x07070000, 0x00000404, 0x04040400, 0x00070707, 0x00000000, 0x01010101, 0x01000007, 0x07070000, 0x00000404, 0x04040401, 0x01070707, 0x01010101, 0x07070701, 0x01010101, 0x01010101, 0x01010606, 0x06000000, 0x00070707, 0x00000000,
};

__declspec(section ".data") u32 jumptable_8021D0DC[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0xF8),
};
__declspec(section ".data") u32 blob_8021D0E0[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x2280),
};
__declspec(section ".data") u32 blob_8021D0E4[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x2280),
};
__declspec(section ".data") u32 blob_8021D0E8[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x4C8),
};
__declspec(section ".data") u32 blob_8021D0EC[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x134),
};
__declspec(section ".data") u32 blob_8021D0F0[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x18C),
};
__declspec(section ".data") u32 blob_8021D0F4[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1C8),
};
__declspec(section ".data") u32 blob_8021D0F8[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x4EC),
};
__declspec(section ".data") u32 blob_8021D0FC[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x634),
};
__declspec(section ".data") u32 blob_8021D100[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x6A0),
};
__declspec(section ".data") u32 blob_8021D104[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x6F4),
};
__declspec(section ".data") u32 blob_8021D108[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x7FC),
};
__declspec(section ".data") u32 blob_8021D10C[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x814),
};
__declspec(section ".data") u32 blob_8021D110[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x8B4),
};
__declspec(section ".data") u32 blob_8021D114[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x90C),
};
__declspec(section ".data") u32 blob_8021D118[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0xA0C),
};
__declspec(section ".data") u32 blob_8021D11C[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0xA20),
};
__declspec(section ".data") u32 blob_8021D120[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x114C),
};
__declspec(section ".data") u32 blob_8021D124[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1190),
};
__declspec(section ".data") u32 blob_8021D128[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1440),
};
__declspec(section ".data") u32 blob_8021D12C[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x14C4),
};
__declspec(section ".data") u32 blob_8021D130[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1710),
};
__declspec(section ".data") u32 blob_8021D134[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1924),
};
__declspec(section ".data") u32 blob_8021D138[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x19F0),
};
__declspec(section ".data") u32 blob_8021D13C[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1A64),
};
__declspec(section ".data") u32 blob_8021D140[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1B20),
};
__declspec(section ".data") u32 blob_8021D144[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1DD0),
};
__declspec(section ".data") u32 blob_8021D148[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x1EC0),
};
__declspec(section ".data") u32 blob_8021D14C[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x217C),
};
__declspec(section ".data") u32 blob_8021D150[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x21B8),
};
__declspec(section ".data") u32 blob_8021D154[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x21F4),
};
__declspec(section ".data") u32 blob_8021D158[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x223C),
};
__declspec(section ".data") u32 blob_8021D15C[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x2264),
};
__declspec(section ".data") u32 blob_8021D160[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x2280),
};
__declspec(section ".data") u32 blob_8021D164[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x2280),
};
__declspec(section ".data") u32 blob_8021D168[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0x48),
};
__declspec(section ".data") u32 blob_8021D16C[0x1] = {
    (u32)((u8 *)&fn_8000ECC8 + 0xC8),
};


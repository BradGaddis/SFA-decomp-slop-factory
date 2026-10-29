#include "types.h"

extern u8 fn_8003BF68[];

__declspec(section ".data") u32 jumptable_802268EC[0x1] = {
    (u32)((u8 *)&fn_8003BF68 + 0x3C),
};
__declspec(section ".data") u32 blob_802268F0[0x1] = {
    (u32)((u8 *)&fn_8003BF68 + 0x40),
};
__declspec(section ".data") u32 blob_802268F4[0x1] = {
    (u32)((u8 *)&fn_8003BF68 + 0x68),
};
__declspec(section ".data") u32 blob_802268F8[0x1] = {
    (u32)((u8 *)&fn_8003BF68 + 0x84),
};
__declspec(section ".data") u32 blob_802268FC[0x1] = {
    (u32)((u8 *)&fn_8003BF68 + 0xF0),
};
__declspec(section ".data") u32 blob_80226900[0x1] = {
    (u32)((u8 *)&fn_8003BF68 + 0x118),
};
__declspec(section ".data") u32 blob_80226904[0x1] = {
    (u32)((u8 *)&fn_8003BF68 + 0x18C),
};


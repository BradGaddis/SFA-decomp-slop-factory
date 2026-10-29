#include "types.h"

extern u8 fn_8003BAB4[];

__declspec(section ".data") u32 jumptable_802268B4[0x1] = {
    (u32)((u8 *)&fn_8003BAB4 + 0x44),
};
__declspec(section ".data") u32 blob_00000004[0x1] = {
    (u32)((u8 *)&fn_8003BAB4 + 0x48),
};
__declspec(section ".data") u32 blob_00000008[0x1] = {
    (u32)((u8 *)&fn_8003BAB4 + 0x70),
};
__declspec(section ".data") u32 blob_0000000C[0x1] = {
    (u32)((u8 *)&fn_8003BAB4 + 0x8C),
};
__declspec(section ".data") u32 blob_00000010[0x1] = {
    (u32)((u8 *)&fn_8003BAB4 + 0xF8),
};
__declspec(section ".data") u32 blob_00000014[0x1] = {
    (u32)((u8 *)&fn_8003BAB4 + 0x120),
};
__declspec(section ".data") u32 blob_00000018[0x1] = {
    (u32)((u8 *)&fn_8003BAB4 + 0x194),
};


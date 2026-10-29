#include "types.h"

extern u8 fn_8003B5A8[];

__declspec(section ".data") u32 jumptable_8022687C[0x1] = {
    (u32)((u8 *)&fn_8003B5A8 + 0x44),
};
__declspec(section ".data") u32 blob_80226880[0x1] = {
    (u32)((u8 *)&fn_8003B5A8 + 0x48),
};
__declspec(section ".data") u32 blob_80226884[0x1] = {
    (u32)((u8 *)&fn_8003B5A8 + 0x70),
};
__declspec(section ".data") u32 blob_80226888[0x1] = {
    (u32)((u8 *)&fn_8003B5A8 + 0x8C),
};
__declspec(section ".data") u32 blob_8022688C[0x1] = {
    (u32)((u8 *)&fn_8003B5A8 + 0xF8),
};
__declspec(section ".data") u32 blob_80226890[0x1] = {
    (u32)((u8 *)&fn_8003B5A8 + 0x120),
};
__declspec(section ".data") u32 blob_80226894[0x1] = {
    (u32)((u8 *)&fn_8003B5A8 + 0x194),
};


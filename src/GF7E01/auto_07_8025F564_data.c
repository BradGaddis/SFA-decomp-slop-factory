#include "types.h"

extern u8 fn_80113B30[];

__declspec(section ".data") u32 jumptable_8025F564[0x1] = {
    (u32)((u8 *)&fn_80113B30 + 0x74),
};
__declspec(section ".data") u32 blob_8025F568[0x1] = {
    (u32)((u8 *)&fn_80113B30 + 0xA0),
};
__declspec(section ".data") u32 blob_8025F56C[0x1] = {
    (u32)((u8 *)&fn_80113B30 + 0xE8),
};
__declspec(section ".data") u32 blob_8025F570[0x1] = {
    (u32)((u8 *)&fn_80113B30 + 0x124),
};
__declspec(section ".data") u32 blob_8025F574[0x1] = {
    (u32)((u8 *)&fn_80113B30 + 0x178),
};
__declspec(section ".data") u32 blob_8025F578[0x1] = {
    (u32)((u8 *)&fn_80113B30 + 0x1AC),
};
__declspec(section ".data") u32 blob_8025F57C[0x1] = {
    (u32)((u8 *)&fn_80113B30 + 0x1F4),
};


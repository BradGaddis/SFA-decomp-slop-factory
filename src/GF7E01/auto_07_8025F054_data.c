#include "types.h"

extern u8 fn_8010B99C[];

__declspec(section ".data") u32 jumptable_8025F054[0x1] = {
    (u32)((u8 *)&fn_8010B99C + 0x43C),
};
__declspec(section ".data") u32 blob_8025F058[0x1] = {
    (u32)((u8 *)&fn_8010B99C + 0x494),
};
__declspec(section ".data") u32 blob_8025F05C[0x1] = {
    (u32)((u8 *)&fn_8010B99C + 0x51C),
};
__declspec(section ".data") u32 blob_8025F060[0x1] = {
    (u32)((u8 *)&fn_8010B99C + 0x570),
};
__declspec(section ".data") u32 blob_8025F064[0x1] = {
    (u32)((u8 *)&fn_8010B99C + 0x5C8),
};
__declspec(section ".data") u32 blob_8025F068[0x1] = {
    (u32)((u8 *)&fn_8010B99C + 0x61C),
};
__declspec(section ".data") u32 blob_8025F06C[0x1] = {
    (u32)((u8 *)&fn_8010B99C + 0x674),
};


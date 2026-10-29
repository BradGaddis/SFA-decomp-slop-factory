#include "types.h"

extern u8 fn_8011FBC8[];

__declspec(section ".data") u32 jumptable_8025FF6C[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x78),
};
__declspec(section ".data") u32 blob_8025FF70[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x12C),
};
__declspec(section ".data") u32 blob_8025FF74[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x164),
};
__declspec(section ".data") u32 blob_8025FF78[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x19C),
};
__declspec(section ".data") u32 blob_8025FF7C[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x1DC),
};
__declspec(section ".data") u32 blob_8025FF80[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x294),
};
__declspec(section ".data") u32 blob_8025FF84[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x384),
};
__declspec(section ".data") u32 blob_8025FF88[0x1] = {
    (u32)((u8 *)&fn_8011FBC8 + 0x468),
};

__declspec(section ".data") u32 lbl_8025FF8C[0x1] = {
    0x00000000,
};

__declspec(section ".data") u32 lbl_8025FF90[0x40] = {
    0x0000055D, 0x0000055E, 0x0000055F, 0x0000055E, 0x00000560, 0x00000561, 0x00000562, 0x00000563, 0x00000671, 0x00000672, 0x00000673, 0x00000674, 0x000005BB, 0x000005BC, 0x000005BD, 0x00000561, 0x000016C0, 0x00000561, 0x000016C0, 0x000016C1, 0x00000586, 0x00000561, 0x00000560, 0x00000588, 0x0000058B, 0x00000589, 0x0000058B, 0x0000058C, 0x000016BF, 0x00000560, 0x00000561, 0x00000562, 0x00000587, 0x00000560, 0x00000561, 0x00000562, 0x0000058A, 0x00000560, 0x00000561, 0x00000562, 0x000016B7, 0x000016B6, 0x000016B9, 0x00000561, 0x00000590, 0x0000058F, 0x0000058E, 0x00000561, 0x000003CB, 0x000003E1, 0x000003CD, 0x000003CB, 0x00000623, 0x00000623, 0x00000623, 0x00000623, 0x00000665, 0x00000664, 0x00000663, 0x00000561, 0x00000669, 0x00000668, 0x00000667, 0x00000561,
};


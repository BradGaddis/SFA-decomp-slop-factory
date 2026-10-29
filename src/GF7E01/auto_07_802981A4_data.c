#include "types.h"

extern u8 TRKDispatchMessage[];
extern u8 fn_801E1238[];
extern u8 fn_801E4398[];
extern u8 fn_801E44B0[];
extern u8 fn_801E4620[];
extern u8 fn_801E48B4[];
extern u8 fn_801E4E14[];
extern u8 fn_801E4F3C[];
extern u8 fn_801E4F90[];
extern u8 fn_801E4FE0[];
extern u8 fn_801E506C[];
extern u8 fn_801E50E4[];
extern u8 fn_801E51B4[];
extern u8 fn_801E54D4[];
extern u8 fn_801E5690[];
extern u8 lbl_8021B150[];
extern u8 lbl_8021B174[];
extern u8 lbl_8021B198[];
extern u8 lbl_8021BF78[];

__declspec(section ".data") u32 lbl_802981A4[0x1] = {
    0x00000000,
};

__declspec(section ".data") u32 lbl_802981A8[0x3] = {
    0x00000000, 0x00000000, 0x00000000,
};
__declspec(section ".data") u32 blob_802981B4[0x1] = {
    (u32)&fn_801E5690,
};
__declspec(section ".data") u32 blob_802981B8[0x1] = {
    (u32)&fn_801E54D4,
};
__declspec(section ".data") u32 blob_802981BC[0x1] = {
    (u32)&fn_801E1238,
};
__declspec(section ".data") u32 blob_802981C0[0x1] = {
    (u32)&fn_801E4E14,
};
__declspec(section ".data") u32 blob_802981C4[0x1] = {
    (u32)&fn_801E44B0,
};
__declspec(section ".data") u32 blob_802981C8[0x1] = {
    (u32)&fn_801E51B4,
};
__declspec(section ".data") u32 blob_802981CC[0x1] = {
    (u32)&fn_801E50E4,
};
__declspec(section ".data") u32 blob_802981D0[0x1] = {
    (u32)&fn_801E4398,
};
__declspec(section ".data") u32 blob_802981D4[0x1] = {
    (u32)&fn_801E506C,
};
__declspec(section ".data") u32 blob_802981D8[0x1] = {
    (u32)&fn_801E4FE0,
};
__declspec(section ".data") u32 blob_802981DC[0x1] = {
    (u32)&fn_801E4F90,
};
__declspec(section ".data") u32 blob_802981E0[0x1] = {
    (u32)&fn_801E4F3C,
};
__declspec(section ".data") u32 blob_802981E4[0x1] = {
    (u32)&fn_801E4620,
};
__declspec(section ".data") u32 blob_802981E8[0x1] = {
    (u32)&fn_801E48B4,
};
__declspec(section ".data") u32 blob_802981EC[0x1] = {
    (u32)&lbl_8021B150,
};
__declspec(section ".data") u32 blob_802981F0[0x10] = {
    0x00000000, 0x00010000, 0x00050800, 0x00012000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000800, 0x00000003, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000,
};
__declspec(section ".data") u32 blob_80298230[0x1] = {
    (u32)&lbl_8021B174,
};
__declspec(section ".data") u32 blob_80298234[0x10] = {
    0x00000000, 0x00010000, 0x00050800, 0x00012000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000800, 0x00000003, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000,
};
__declspec(section ".data") u32 blob_80298274[0x1] = {
    (u32)&lbl_8021B198,
};
__declspec(section ".data") u32 blob_80298278[0x22] = {
    0x00000000, 0x00010000, 0x00050800, 0x00012000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000800, 0x00000003, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x000000C0, 0x000000F0, 0x00000160, 0x000001E0, 0x00000000, 0x00000160, 0x000001E0, 0x00000004, 0x00000000, 0x00005DCC, 0x00000120, 0x00000000, 0x00000002, 0x0000BB80, 0x0000C1C0, 0x00000000, 0x00000800, 0x00000000,
};

__declspec(section ".data") u32 lbl_80298300[0x2] = {
    0x00000000, 0x00000000,
};

__declspec(section ".data") u32 lbl_80298308[0x1] = {
    (u32)&lbl_8021BF78,
};
__declspec(section ".data") u32 blob_8029830C[0x1] = {
    0x00000000,
};

__declspec(section ".data") u32 lbl_80298310[0x9] = {
    0x3E9A0000, 0x3F160000, 0x3DE80000, 0xBE300000, 0xBEAE0000, 0x3F030000, 0x3F030000, 0xBEDC0000, 0xBDA80000,
};

__declspec(section ".data") u32 lbl_80298334[0x9] = {
    0x3E839581, 0x3F010625, 0x3DC8B439, 0xBE178D50, 0xBE94FDF4, 0x3EE0C49C, 0x3EE0C49C, 0xBEBC6A7F, 0xBD916873,
};

__declspec(section ".data") u32 jumptable_80298358[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_8029835C[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x60),
};
__declspec(section ".data") u32 blob_80298360[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x70),
};
__declspec(section ".data") u32 blob_80298364[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x80),
};
__declspec(section ".data") u32 blob_80298368[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0xA0),
};
__declspec(section ".data") u32 blob_8029836C[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0xB0),
};
__declspec(section ".data") u32 blob_80298370[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_80298374[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x90),
};
__declspec(section ".data") u32 blob_80298378[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_8029837C[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_80298380[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_80298384[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_80298388[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_8029838C[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_80298390[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_80298394[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_80298398[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0xC0),
};
__declspec(section ".data") u32 blob_8029839C[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0xD0),
};
__declspec(section ".data") u32 blob_802983A0[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0xE0),
};
__declspec(section ".data") u32 blob_802983A4[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0xF0),
};
__declspec(section ".data") u32 blob_802983A8[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_802983AC[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_802983B0[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x13C),
};
__declspec(section ".data") u32 blob_802983B4[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x130),
};
__declspec(section ".data") u32 blob_802983B8[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x100),
};
__declspec(section ".data") u32 blob_802983BC[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x110),
};
__declspec(section ".data") u32 blob_802983C0[0x1] = {
    (u32)((u8 *)&TRKDispatchMessage + 0x120),
};

__declspec(section ".data") u32 lbl_802983C4[0x1] = {
    0x00000000,
};


#include "types.h"

extern "C" {
extern u32 lbl_803861DC;
extern u32 lbl_803861E0;
extern f32 lbl_803894F0;
extern u32 fn_800DABE8(int);
extern u32 fn_800DC5BC(void);
extern u32 fn_800DD68C(int, int, int);
}

extern "C" void fn_800DED4C(int param_1)
{
    unsigned char cVar1;
    u32 bVar2;
    u32 bVar3;
    int iQ;
    int uVar5;
    int iVar4;

    if ((*(u8 *)(param_1 + 4) & 1) != 0) {
        iQ = lbl_803861E0;
        cVar1 = *(unsigned char *)(iQ + 0x71);
        if (cVar1 == '\x02') {
            fn_800DC5BC();
        }
        else if (cVar1 == '\x05') {
            bVar2 = 0;
            if (*(unsigned char *)(iQ + 0x70) != '\0') {
                if (*(float *)(iQ + 0x6c) != lbl_803894F0) {
                    bVar2 = 1;
                }
            }
            if ((u8)bVar2) {
                fn_800DABE8(param_1);
            }
            else {
                fn_800DD68C(param_1, 0, 1);
            }
        }
        else {
            if (cVar1 == '\x04') {
                uVar5 = 1;
            }
            else if (cVar1 == '\x01') {
                bVar2 = bVar3 = 0;
                if (*(unsigned char *)(iQ + 0x70) != '\0') {
                    if (*(float *)(iQ + 0x6c) != lbl_803894F0) {
                        bVar2 = 1;
                    }
                }
                if (((u8)bVar2) &&
                   (*(char *)(param_1 + *(u8 *)(lbl_803861DC + 0x55) + 9) != '\0')) {
                    bVar3 = 1;
                }
                if ((u8)bVar3) {
                    uVar5 = (u32)*(u8 *)(param_1 + *(u8 *)(lbl_803861DC + 0x55) + 9);
                }
                else {
                    uVar5 = 1;
                }
            }
            else {
                bVar2 = 0;
                if (*(unsigned char *)(iQ + 0x70) != '\0') {
                    if (*(float *)(iQ + 0x6c) != lbl_803894F0) {
                        bVar2 = 1;
                    }
                }
                uVar5 = (((u8)bVar2) ? (u32)*(u8 *)(param_1 + *(u8 *)(lbl_803861DC + 0x55) + 9) : 0) + 1;
            }
            for (iVar4 = 0; iVar4 < (int)uVar5; iVar4 = iVar4 + 1) {
                fn_800DD68C(param_1, iVar4, uVar5);
            }
        }
    }
    return;
}

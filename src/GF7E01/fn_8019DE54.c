typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

int fn_8019DE54(u8 *param_1, int param_2, s32 *param_3, s16 *param_4, u16 *param_5,
                u32 *param_6, u32 *param_7, u32 *param_8, u32 *param_9)
{
    int iVar1;
    int iVar2;
    u8 r12;
    u8 *q;

    *param_4 = iVar2 = 0;
    if (param_2 < 0x14) {
        iVar2 = -1;
    }
    else if (*(u16 *)param_1 != 0x8000) {
        iVar2 = -2;
    }
    else if (*(s16 *)(param_1 + 2) < 0x10) {
        iVar2 = -1;
    }
    else {
        r12 = param_1[0x12];
    }
    if (iVar2 != 0) {
        return iVar2;
    }
    iVar2 = 0x30;
    if (r12 == 4) {
        iVar2 = 0x3c;
    }
    if (param_2 < iVar2) {
        return -1;
    }
    if (*(u16 *)param_1 != 0x8000) {
        return -2;
    }
    if (*(s16 *)(param_1 + 2) < iVar2 + -4) {
        return -1;
    }
    iVar1 = 0x14;
    if (r12 == 4) {
        iVar1 = 0x20;
    }
    *param_3 = *(s16 *)(param_1 + iVar1);
    q = (u8 *)((u32)iVar1 + (u32)param_1);
    *param_4 = *(s16 *)(q + 2);
    if (*param_4 != 1) {
        return -2;
    }
    *param_5 = *(s16 *)(q + 6);
    *param_6 = *(u32 *)(q + 8);
    *param_7 = *(u32 *)(q + 0xc);
    *param_8 = *(u32 *)(q + 0x10);
    *param_9 = *(u32 *)(q + 0x14);
    return 0;
}

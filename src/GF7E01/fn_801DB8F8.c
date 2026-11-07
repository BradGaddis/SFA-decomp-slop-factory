#include "types.h"

extern u32 fn_801CD30C();

u32 fn_801DB8F8(int param_1)
{
    int iVar3;
    int iVar2;
    u32 uVar1;
    int z;

    z = 0;
    iVar3 = z;
    iVar2 = param_1 + 0x3490;
    *(int *)(param_1 + 0x2150) = iVar2;
    uVar1 = *(u32 *)(param_1 + 0x2158);
    *(u32 *)(param_1 + 0x3490) = z;
    do {
        *(u32 *)(iVar2 + 4) = z;
        *(u32 *)(iVar2 + 8) = z;
        *(u32 *)(iVar2 + 0xc) = z;
        *(u32 *)(iVar2 + 0x10) = z;
        fn_801CD30C(param_1, uVar1, iVar3, iVar2 + 4);
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 0x10;
    } while (iVar3 < 3);
    return 0;
}

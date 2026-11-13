#include "types.h"

typedef struct Block Block;
struct Block {
    Block *next;
    Block *prev;
    u32 size;
};

extern u8 lbl_80385AD8;
extern u32 OSDisableInterrupts();
extern u32 OSRestoreInterrupts();
extern int fn_802005C4();
extern int fn_80200828();
u32 fn_80200048(u32 param_1,u32 param_2)

{
  u8 bVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  int iVar5;
  int unaff_r13;
  u32 local_3c [2];
  u32 local_34 [2];
  u32 local_2c;
  u32 local_28;
  u32 local_24;
  
  uVar2 = OSDisableInterrupts();
  do {
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 & 0x405 | 0xc0;
    local_28 = 0x40000000;
    fn_80200828(&local_28,2,1);
    do {
    } while ((*(u32 *)0xCC006834 & 1) != 0);
    fn_80200828(&local_24,4,0);
    do {
    } while ((*(u32 *)0xCC006834 & 1) != 0);
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 & 0x405;
  } while ((local_24 & 2) != 0);
  lbl_80385AD8 = lbl_80385AD8 + '\x01';
  if ((*(u8 *)(u8 *)&lbl_80385AD8 & 1) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = 0x1000;
  }
  do {
    iVar4 = fn_802005C4(uVar3 | 0x1c000,param_1,param_2 + 3 & 0xfffffffc);
  } while (iVar4 == 0);
  do {
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 & 0x405 | 0xc0;
    local_2c = 0x40000000;
    fn_80200828(&local_2c,2,1);
    do {
    } while ((*(u32 *)0xCC006834 & 1) != 0);
    fn_80200828(&local_24,4,0);
    do {
    } while ((*(u32 *)0xCC006834 & 1) != 0);
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 & 0x405;
  } while ((local_24 & 2) != 0);
  bVar1 = *(u8 *)(u8 *)&lbl_80385AD8;
  do {
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 | 0xc0;
    local_34[0] = (u32)bVar1 << 0x10 | 0x1f000000 | param_2 & 0x1fffffff | 0xc0000000;
    iVar4 = fn_80200828(local_34,4,1);
    do {
    } while ((*(u32 *)0xCC006834 & 1) != 0);
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 & 0x405;
  } while (iVar4 == 0);
  do {
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 | 0xc0;
    local_3c[0] = 0x40000000;
    iVar4 = fn_80200828(local_3c,2,1);
    do {
    } while ((*(u32 *)0xCC006834 & 1) != 0);
    iVar5 = fn_80200828(&local_24,4,0);
    do {
    } while ((*(u32 *)0xCC006834 & 1) != 0);
    *(u32 *)0xCC006828 = *(u32 *)0xCC006828 & 0x405;
  } while ((iVar4 == 0 || iVar5 == 0) || ((local_24 & 2) != 0));
  OSRestoreInterrupts(uVar2);
  return 0;
}

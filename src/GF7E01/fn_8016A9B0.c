typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int int3;
typedef unsigned int uint3;
typedef unsigned char undefined;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef int size_t;
typedef int ssize_t;
typedef unsigned char bool;
typedef unsigned char byte;
typedef int BOOL;
typedef int M2C_UNK;
typedef signed char M2C_UNK8;
typedef short M2C_UNK16;
typedef int M2C_UNK32;
typedef long long M2C_UNK64;
typedef void code;
#define true 1
#define false 0
#define NULL ((void *)0)
extern u8 lbl_80386A7C;
typedef struct {
    u8  pad0[0x6c];
    s32 f6c;
    s32 i70;
    u8  pad74[0xb4 - 0x74];
    u32 a0[20];
    u32 a1[20];
    u32 a2[20];
} UnkA9B0;

void fn_8016A9B0(int param_1)

{
  UnkA9B0 *p = (UnkA9B0 *) param_1;
  
  *(undefined4 *)(param_1 + 0x6c) = 1;
  if (*(int *)(param_1 + 8) == 0) {
    p->a0[p->i70] = 0xff;
    p->a1[p->i70] = 0xff;
    p->a2[p->i70] = 4;
    fn_80185370(*(undefined4 *)(param_1 + 0x70),0xf,0,10,0xf,0,0,
                *(undefined4 *)(&lbl_80386A7C),1,0);
    fn_801855BC(*(undefined4 *)(param_1 + 0x70),7,0,5,7,0,0,0,1,0,0,0);
    *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x70) + 1;
    if (*(char *)(*(int *)(*(int *)(param_1 + 0x8c) + 0x20) + 0x1e) == '\x01') {
      p->a0[p->i70] = 0xff;
      p->a1[p->i70] = 0xff;
      p->a2[p->i70] = 0xff;
      fn_80185370(*(undefined4 *)(param_1 + 0x70),0xf,0,1,0xf,0,0,0,1,0);
      fn_801855BC(*(undefined4 *)(param_1 + 0x70),7,7,7,0,0,0,0,1,0,0,0);
      *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x70) + 1;
    }
  }
  return;
}

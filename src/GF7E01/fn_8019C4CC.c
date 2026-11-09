typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

extern int fn_8019C664();
extern int nandIsPrivatePath(u16 *path);
extern int fn_80199264(u16 *path);
extern int fn_8019AA4C(u16 *path);
extern int fn_8019B98C(u16 *path);
extern int fn_8019D790(int a, u16 *path, int c);
extern int fn_80199D4C(int a, u16 *path, int c);
extern int fn_8019A8C8(int a, u16 *path, int c);
extern int fn_8019B814(int a, u16 *path, int c);

int fn_8019C4CC(int param_1, u16 *param_2, int param_3)
{
  int uVar1;

  if (*param_2 == 0x8000) {
    uVar1 = fn_8019C664();
  }
  else if (nandIsPrivatePath(param_2) != 0) {
    uVar1 = fn_8019D790(param_1, param_2, param_3);
  }
  else if (fn_80199264(param_2) != 0) {
    uVar1 = fn_80199D4C(param_1, param_2, param_3);
  }
  else if (fn_8019AA4C(param_2) != 0) {
    uVar1 = fn_8019A8C8(param_1, param_2, param_3);
  }
  else if (fn_8019B98C(param_2) != 0) {
    uVar1 = fn_8019B814(param_1, param_2, param_3);
  }
  else {
    uVar1 = -1;
  }
  return uVar1;
}

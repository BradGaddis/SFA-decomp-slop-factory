#include "types.h"
typedef struct { s32 field_0, field_4, field_8, field_C; } T;
__declspec(section ".data") extern const T lbl_8021A300;
void fn_801BE2A8(u8 *arg0) { *(T *)(arg0 + 0x34) = lbl_8021A300; }

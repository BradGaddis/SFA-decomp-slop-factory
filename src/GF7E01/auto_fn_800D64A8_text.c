#include "types.h"
typedef struct Obj Obj;
struct Obj { u8 pad[0x44]; u16 unk44; u8 pad46[0x9A]; void* unkE0; };
extern u8 lbl_8025ACA0[];
extern void fn_800D5E48(Obj* obj);
void fn_800D64A8(Obj* obj, void* arg)
{
    obj->unkE0 = arg ? arg : (void*)lbl_8025ACA0;
    obj->unk44 &= ~0x80;
    fn_800D5E48(obj);
}

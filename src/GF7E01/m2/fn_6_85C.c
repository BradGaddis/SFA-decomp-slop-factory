typedef unsigned char u8;
typedef float f32;

typedef struct {
    u8 pad[0x44];
    f32 unk44;
} Obj;

extern void fn_800C6924(f32);

void fn_6_85C(Obj *self)
{
    fn_800C6924(self->unk44);
}

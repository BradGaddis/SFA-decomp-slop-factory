typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1c;
} Obj;

extern u32 lbl_80386A40;
extern u32 lbl_80386A44;
extern u32 lbl_80386A48;
__declspec(section ".data") extern Obj lbl_802FBA80;
__declspec(section ".data") extern Obj lbl_802FBAC0;
u32 fn_8015FFD4(u32);

u32 fn_801766C0(u32 arg0, u32 arg1) {
    u32 hi;

    lbl_80386A44 = arg1;
    lbl_80386A40 = arg0;
    lbl_802FBA80.unk1c = fn_8015FFD4(arg0 * 8);
    lbl_802FBAC0.unk1c = fn_8015FFD4(lbl_80386A44 * 8);
    hi = lbl_80386A44;
    if (lbl_80386A40 > hi) {
        hi = lbl_80386A40;
    }
    return lbl_80386A48 = fn_8015FFD4((hi * 4) & 0xFFFFFFF8);
}

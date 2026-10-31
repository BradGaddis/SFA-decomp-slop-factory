typedef unsigned char u8;
typedef float f32;
typedef signed int s32;

typedef struct {
    u8 pad000[0x3D8];
    f32 unk3D8;
    f32 unk3DC;
    f32 unk3E0;
} Obj;

typedef struct {
    Obj *v[2];
} Tbl;

extern Tbl lbl_803853D0;
extern const f32 lbl_80388414;
extern const f32 lbl_80388434;

void fn_800896BC(s32 idx, f32 a, f32 b) {
    if (lbl_803853D0.v[idx & 1] == 0) {
        return;
    }
    lbl_803853D0.v[idx & 1]->unk3DC = a;
    if (b > lbl_80388414) {
        lbl_803853D0.v[idx & 1]->unk3E0 =
            (a - lbl_803853D0.v[idx & 1]->unk3D8) * __fres(b) / lbl_80388434;
    } else {
        lbl_803853D0.v[idx & 1]->unk3D8 = a;
        lbl_803853D0.v[idx & 1]->unk3E0 = lbl_80388414;
    }
}

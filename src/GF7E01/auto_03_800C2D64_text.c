typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 pad00[0x04];
    u16 unk04;
    u8 pad06[0x20 - 0x06];
} Elem;

typedef struct {
    u8 pad00[0x40];
    Elem *arr[6];
    u32 cnt[4];
    u8 unk68;
} Base;

extern Base *lbl_80386118;

void *fn_800C2D64(s32 want) {
    Base *b = lbl_80386118;
    s32 i;
    u8 *p = (u8 *)b;
    Elem **q;
    for (i = 0, q = (Elem **)((u8 *)b + 0x40); i < b->unk68; i++, q++) {
        u32 n = *(u32 *)(p + 0x58);
        Elem *e = *q;
        u32 j;

        for (j = 0; j < n; j++) {
            if (e->unk04 == want) {
                return e;
            }
            e++;
        }
        p += 4;
    }
    return 0;

}

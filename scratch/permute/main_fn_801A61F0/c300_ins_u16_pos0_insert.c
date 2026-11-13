typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;

typedef struct {
    s8 state;      /* 0x00 */
    u8 phase;      /* 0x01 */
    s8 flag;       /* 0x02 */
    s8 flag2;      /* 0x03 */
    u32 f04;       /* 0x04 */
    u32 f08;       /* 0x08 */
    u8 pad0C[0x14 - 0x0C];
    u32 f14;       /* 0x14 */
    u8 pad18[0x20 - 0x18];
    u32 f20;       /* 0x20 */
    u32 f24;       /* 0x24 */
    u32 f28;       /* 0x28 */
    u8 pad2C[0x44 - 0x2C];
} Entry;

extern u8 lbl_80359130[];
extern s32 lbl_80358D2C;

void fn_8019DBD0(void);
void fn_8019DBB0(void);
s32 fn_801A18F8(u32);
u32 fn_801A18BC(u32);
void fn_801A5F40(u32, u32);

void fn_801A61F0(void) {
    u16 s0;
    Entry *e = (Entry *)lbl_80359130;
    s32 i;
    u32 *o;

    fn_8019DBD0();
    for (i = 0; i < 0x10; i++, e++) {
        if (e->state != 1) continue;
        if (e->phase == 2) {
            e->phase = (s8)fn_801A18F8(e->f04);
            e->f20 = fn_801A18BC(e->f04) - e->f14;
            if (e->phase == 3 || e->phase == 4) {
                e->f14 += e->f20;
                if (e->f08 != 0 && e->flag == 0) {
                    if (lbl_80358D2C == 1) fn_801A5F40(e->f24, e->f28);
                    o = (u32 *)e->f08;
                    e->f08 = 0;
                    (*(void (**)(u32 *))(*(u32 *)o + 0xC))(o);
                }
            }
        }
        if (e->flag2 == 1) {
            if (fn_801A18F8(e->f04) == 1) {
                e->f20 = fn_801A18BC(e->f04) - e->f14;
                if (e->f08 != 0 && e->flag == 0) {
                    if (lbl_80358D2C == 1) fn_801A5F40(e->f24, e->f28);
                    o = (u32 *)e->f08;
                    e->f08 = 0;
                    (*(void (**)(u32 *))(*(u32 *)o + 0xC))(o);
                }
                e->phase = 1;
                e->flag2 = 0;
            }
        }
    }
    fn_8019DBB0();
}

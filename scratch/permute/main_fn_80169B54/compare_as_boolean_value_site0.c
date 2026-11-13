typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
extern u32 lbl_8038593C;
extern u32 lbl_8038696C;
extern u32 lbl_80386970;
extern u32 lbl_80386974;
u32 OSGetTick(void);
void fn_80169B54(void) {
    u32 hi, divisor, tick, now, prev, diff, total;
    if (lbl_8038593C == 0) return;
    lbl_80386970 = lbl_8038696C;
    tick = OSGetTick();
    hi = __mulhwu((*(volatile u32 *)0x800000F8) >> 2, 0x1B4E81B5u);
    divisor = hi >> 5;
    now = tick / divisor;
    prev = lbl_80386970;
    lbl_8038696C = now;
    diff = now - prev;
    total = lbl_80386974 + diff;
    if ((now < prev) != 0) {
        total = lbl_80386974 + (now + 0x7C46 - prev);
    }
    lbl_80386974 = total;
    if (lbl_80386974 > 0x12C00000u) {
        lbl_80386974 = lbl_80386974 - 0x12C00000u;
    }
}

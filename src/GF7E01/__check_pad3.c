typedef unsigned short u16;
typedef unsigned long u32;

void OSResetSystem(u32 reset, u32 param, u32 forceMenu);

__declspec(section ".init") void __check_pad3_80003100(void)
{
    if (((*(volatile u16 *)0x800030E4) & 0x0EEF) == 0x0EEF) {
        OSResetSystem(0, 0, 0);
    }
}

#include "types.h"

extern void PPCHalt(void);
extern u8 EndofProgramInstruction_162_8021C5A8[];
extern void fn_80003488(u8 *, u8 *, u32);
extern void ICInvalidateRange(u8 *, u32);
extern void DCFlushRange(u8 *, u32);

void InitializeProgramEndTrap(void) {
    u8 *halt = (u8 *)PPCHalt;

    fn_80003488(halt + 4, EndofProgramInstruction_162_8021C5A8, 4);
    ICInvalidateRange(halt + 4, 4);
    DCFlushRange(halt + 4, 4);
}

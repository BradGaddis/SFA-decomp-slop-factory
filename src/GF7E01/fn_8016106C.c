#include "types.h"

typedef struct {
	u8 pad00[0x18];
	u8 field18;
	u8 pad19[0x07];
} Item;

typedef struct {
	u8 pad00[0x1B];
	u8 count;
	u8 pad1C[0x04];
	Item *items;
	u8 pad24[0x5B];
	u8 flag7F;
} Group;

typedef struct {
	u8 pad00[0x0A];
	u16 numGroups;
	u8 pad0C[0x14];
	Group groups[];
} Root;

extern Root *fn_80169320(u32 idx);

void fn_8016106C(u32 idx, u32 mode)
{
	Root *root;
	u32 modeBits;
	s32 num;
	s32 i;
	s32 j;
	Group *group;

	root = fn_80169320(idx);
	if (root == NULL) {
		return;
	}
	group = root->groups;
	modeBits = mode & 3;
	num = root->numGroups;
	for (i = 0; i < num; i++) {
		for (j = 0; j < group->count; j++) {
			group->items[j].field18 &= 0xFC;
			group->items[j].field18 |= modeBits;
		}
		group->flag7F = 0;
		group++;
	}
}

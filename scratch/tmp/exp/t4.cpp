typedef unsigned char u8;
typedef unsigned int u32;
extern u8 lbl[];
extern void fn(u32,u32,u32,u32,u32,u32,u32);
void t1(void){ u8 *base = lbl; u8 *p; p = base; p += 0x6CB0; p += 0x1000;
  fn((u32)(base+0x970),0x11,0,(u32)p,0x1000,base[4],1); }
void t2(void){ u8 *base = lbl; u8 *p = base + 0x6CB0;
  fn((u32)(base+0x970),0x11,0,(u32)(p+0x1000),0x1000,base[4],1); }
void t3(void){ u8 *base = lbl;
  fn((u32)(base+0x970),0x11,0,(u32)((u8*)((u32)base + 0x6CB0) + 0x1000),0x1000,base[4],1); }
void t4(void){ u8 *base = lbl; u32 a = (u32)(base + 0x6CB0);
  fn((u32)(base+0x970),0x11,0,a + 0x1000,0x1000,base[4],1); }
void t5(void){ u8 *base = lbl; u32 a; a = (u32)(base + 0x6CB0); a += 0x1000;
  fn((u32)(base+0x970),0x11,0,a,0x1000,base[4],1); }

# main:auto_fn_80036568_text  compiler=GC/1.3  flags=-O4,p
# candidate 972 B  retail 980 B  delta -2 words
   0:	94 21 ff d0 	stwu    r1,-48(r1)                | 0:	94 21 ff d0 	stwu    r1,-48(r1)
   4:	38 a0 00 00 	li      r5,0                      | 4:	3c 80 00 00 	lis     r4,lbl_802B25B0
   8:	3c 80 00 00 	lis     r4,lbl_802B25B0           | 8:	38 a0 00 00 	li      r5,0
   c:	38 60 00 00 	li      r3,lbl_80385D04           | c:	38 60 00 00 	li      r3,lbl_80385D04
  10:	98 a0 00 00 	stb     r5,lbl_80385D04(0)        | 10:	38 00 00 10 	li      r0,16
  14:	38 00 00 10 	li      r0,16                     | 14:	38 84 00 00 	addi    r4,r4,lbl_802B25B0
  18:	38 84 00 00 	addi    r4,r4,lbl_802B25B0        | 18:	98 a0 00 00 	stb     r5,lbl_80385D04(0)
  1c:	98 a3 00 01 	stb     r5,1(r3)                  | 1c:	98 a3 00 01 	stb     r5,1(r3)
  20:	98 a3 00 02 	stb     r5,2(r3)                  | 20:	98 a3 00 02 	stb     r5,2(r3)
  24:	98 a3 00 03 	stb     r5,3(r3)                  | 24:	98 a3 00 03 	stb     r5,3(r3)
  28:	7c 09 03 a6 	mtctr   r0                        | 28:	7c 09 03 a6 	mtctr   r0
  2c:	80 a4 00 00 	lwz     r5,0(r4)                  | 2c:	80 a4 00 00 	lwz     r5,0(r4)
  30:	28 05 00 00 	cmplwi  r5,0                      | 30:	28 05 00 00 	cmplwi  r5,0
  34:	41 82 02 ec 	beq     320 <fn_80036568+0x320>   | 34:	41 82 02 e8 	beq     31c <fn_80036568+0x31c>
  38:	80 a5 00 00 	lwz     r5,0(r5)                  | 38:	80 a5 00 00 	lwz     r5,0(r5)
  3c:	80 04 00 08 	lwz     r0,8(r4)                  | 3c:	80 04 00 08 	lwz     r0,8(r4)
  40:	7c 05 00 40 	cmplw   r5,r0                     | 40:	7c 05 00 40 	cmplw   r5,r0
  44:	40 82 00 18 	bne     5c <fn_80036568+0x5c>     | 44:	40 82 00 18 	bne     5c <fn_80036568+0x5c>
  48:	80 a4 00 04 	lwz     r5,4(r4)                  | 48:	80 a4 00 04 	lwz     r5,4(r4)
  4c:	80 04 00 0c 	lwz     r0,12(r4)                 | 4c:	80 04 00 0c 	lwz     r0,12(r4)
  50:	80 a5 00 00 	lwz     r5,0(r5)                  | 50:	80 a5 00 00 	lwz     r5,0(r5)
  54:	7c 05 00 40 	cmplw   r5,r0                     | 54:	7c 05 00 40 	cmplw   r5,r0
  58:	41 82 00 54 	beq     ac <fn_80036568+0xac>     | 58:	41 82 00 54 	beq     ac <fn_80036568+0xac>
  5c:	c0 00 00 00 	lfs     f0,lbl_80385AF8(0)        | 5c:	c0 00 00 00 	lfs     f0,lbl_80385AF8(0)
  60:	38 c0 00 00 	li      r6,0                      | 60:	38 c0 00 00 	li      r6,0
  64:	90 c4 00 04 	stw     r6,4(r4)                  | 64:	90 c4 00 04 	stw     r6,4(r4)
  68:	38 00 00 06 	li      r0,6                      | 68:	38 00 00 06 	li      r0,6
  6c:	fc 00 00 50 	fneg    f0,f0                     | 6c:	fc 00 00 50 	fneg    f0,f0
  70:	c0 20 00 00 	lfs     f1,lbl_8038736C(0)        | 70:	c0 20 00 00 	lfs     f1,lbl_8038736C(0)
  74:	90 c4 00 00 	stw     r6,0(r4)                  | 74:	90 c4 00 00 	stw     r6,0(r4)
  78:	ec 01 00 32 	fmuls   f0,f1,f0                  | 78:	ec 01 00 32 	fmuls   f0,f1,f0
  7c:	90 c4 00 0c 	stw     r6,12(r4)                 | 7c:	90 c4 00 0c 	stw     r6,12(r4)
  80:	90 c4 00 08 	stw     r6,8(r4)                  | 80:	90 c4 00 08 	stw     r6,8(r4)
  84:	fc 00 00 1e 	fctiwz  f0,f0                     | 84:	fc 00 00 1e 	fctiwz  f0,f0
  88:	d8 01 00 10 	stfd    f0,16(r1)                 | 88:	d8 01 00 10 	stfd    f0,16(r1)
  8c:	80 a1 00 14 	lwz     r5,20(r1)                 | 8c:	80 a1 00 14 	lwz     r5,20(r1)
  90:	b0 a4 00 12 	sth     r5,18(r4)                 | 90:	b0 a4 00 12 	sth     r5,18(r4)
  94:	b0 c4 00 16 	sth     r6,22(r4)                 | 94:	b0 c4 00 16 	sth     r6,22(r4)
  98:	b0 c4 00 14 	sth     r6,20(r4)                 | 98:	b0 c4 00 14 	sth     r6,20(r4)
  9c:	98 04 00 10 	stb     r0,16(r4)                 | 9c:	98 04 00 10 	stb     r0,16(r4)
  a0:	98 04 00 11 	stb     r0,17(r4)                 | a0:	98 04 00 11 	stb     r0,17(r4)
  a4:	98 c4 00 1c 	stb     r6,28(r4)                 | a4:	98 c4 00 1c 	stb     r6,28(r4)
  a8:	48 00 02 78 	b       320 <fn_80036568+0x320>   | a8:	48 00 02 74 	b       31c <fn_80036568+0x31c>
  ac:	a8 a4 00 12 	lha     r5,18(r4)                 | ac:	a8 a4 00 12 	lha     r5,18(r4)
  b0:	38 05 00 01 	addi    r0,r5,1                   | b0:	38 05 00 01 	addi    r0,r5,1
  b4:	b0 04 00 12 	sth     r0,18(r4)                 | b4:	b0 04 00 12 	sth     r0,18(r4)
  b8:	a8 04 00 12 	lha     r0,18(r4)                 | b8:	a8 04 00 12 	lha     r0,18(r4)
  bc:	2c 00 00 ff 	cmpwi   r0,255                    | bc:	2c 00 00 ff 	cmpwi   r0,255
  c0:	40 81 00 48 	ble     108 <fn_80036568+0x108>   | c0:	40 81 00 48 	ble     108 <fn_80036568+0x108>
  c4:	80 a0 00 00 	lwz     r5,lbl_80385AF4(0)        | c4:	80 a0 00 00 	lwz     r5,lbl_80385AF4(0)
  c8:	3c 00 43 30 	lis     r0,17200                  | c8:	3c 00 43 30 	lis     r0,17200
  cc:	90 01 00 10 	stw     r0,16(r1)                 | cc:	90 01 00 10 	stw     r0,16(r1)
  d0:	6c a0 80 00 	xoris   r0,r5,32768               | d0:	6c a0 80 00 	xoris   r0,r5,32768
  d4:	c8 20 00 00 	lfd     f1,@83(0)                 | d4:	c8 40 00 00 	lfd     f2,lbl_80387378(0)
  d8:	90 01 00 14 	stw     r0,20(r1)                 | d8:	90 01 00 14 	stw     r0,20(r1)
  dc:	c0 40 00 00 	lfs     f2,lbl_80387398(0)        | dc:	c0 60 00 00 	lfs     f3,lbl_80387398(0)
  e0:	c8 01 00 10 	lfd     f0,16(r1)                 | e0:	c8 01 00 10 	lfd     f0,16(r1)
  e4:	c0 60 00 00 	lfs     f3,lbl_8038739C(0)        | e4:	c0 20 00 00 	lfs     f1,lbl_8038739C(0)
  e8:	ec 20 08 28 	fsubs   f1,f0,f1                  | e8:	ec 40 10 28 	fsubs   f2,f0,f2
  ec:	c0 00 00 00 	lfs     f0,lbl_80387380(0)        | ec:	c0 00 00 00 	lfs     f0,lbl_80387380(0)
  f0:	ec 22 00 72 	fmuls   f1,f2,f1                  | f0:	ec 43 00 b2 	fmuls   f2,f3,f2
  f4:	ec 03 00 7a 	fmadds  f0,f3,f1,f0               | f4:	ec 02 00 7a 	fmadds  f0,f2,f1,f0
  f8:	fc 00 00 1e 	fctiwz  f0,f0                     | f8:	fc 00 00 1e 	fctiwz  f0,f0
  fc:	d8 01 00 18 	stfd    f0,24(r1)                 | fc:	d8 01 00 18 	stfd    f0,24(r1)
 100:	80 01 00 1c 	lwz     r0,28(r1)                 | 100:	80 01 00 1c 	lwz     r0,28(r1)
 104:	b0 04 00 12 	sth     r0,18(r4)                 | 104:	b0 04 00 12 	sth     r0,18(r4)
 108:	a9 04 00 18 	lha     r8,24(r4)                 | 108:	a9 04 00 18 	lha     r8,24(r4)
 10c:	3c 00 43 30 	lis     r0,17200                  | 10c:	3c e0 43 30 	lis     r7,17200
 110:	a8 e4 00 14 	lha     r7,20(r4)                 | 110:	a8 04 00 14 	lha     r0,20(r4)
 114:	a8 c4 00 1a 	lha     r6,26(r4)                 | 114:	a8 c4 00 1a 	lha     r6,26(r4)
 118:	a8 a4 00 16 	lha     r5,22(r4)                 | 118:	a8 a4 00 16 	lha     r5,22(r4)
 11c:	7c e8 38 50 	subf    r7,r8,r7                  | 11c:	7c 08 00 50 	subf    r0,r8,r0
 120:	7c e7 07 34 	extsh   r7,r7                     | 120:	7c 00 07 34 	extsh   r0,r0
 124:	90 01 00 18 	stw     r0,24(r1)                 | 124:	90 e1 00 18 	stw     r7,24(r1)
 128:	7c a6 28 50 	subf    r5,r6,r5                  | 128:	7c a6 28 50 	subf    r5,r6,r5
 12c:	c8 20 00 00 	lfd     f1,@83(0)                 | 12c:	c8 80 00 00 	lfd     f4,lbl_80387378(0)
 130:	7c a9 07 34 	extsh   r9,r5                     | 130:	7c a5 07 34 	extsh   r5,r5
 134:	c0 40 00 00 	lfs     f2,lbl_80387370(0)        | 134:	c0 20 00 00 	lfs     f1,lbl_80387370(0)
 138:	7c c7 39 d6 	mullw   r6,r7,r7                  | 138:	7d 00 01 d6 	mullw   r8,r0,r0
 13c:	7c a9 49 d6 	mullw   r5,r9,r9                  | 13c:	7c c5 29 d6 	mullw   r6,r5,r5
 140:	7d 06 2a 14 	add     r8,r6,r5                  | 140:	7d 08 32 14 	add     r8,r8,r6
 144:	6d 05 80 00 	xoris   r5,r8,32768               | 144:	6d 06 80 00 	xoris   r6,r8,32768
 148:	90 a1 00 1c 	stw     r5,28(r1)                 | 148:	90 c1 00 1c 	stw     r6,28(r1)
 14c:	c8 01 00 18 	lfd     f0,24(r1)                 | 14c:	c8 01 00 18 	lfd     f0,24(r1)
 150:	ec 00 08 28 	fsubs   f0,f0,f1                  | 150:	ec 00 20 28 	fsubs   f0,f0,f4
 154:	fc 00 10 40 	fcmpo   cr0,f0,f2                 | 154:	fc 00 08 40 	fcmpo   cr0,f0,f1
 158:	40 81 00 5c 	ble     1b4 <fn_80036568+0x1b4>   | 158:	40 81 00 5c 	ble     1b4 <fn_80036568+0x1b4>
 15c:	90 a1 00 1c 	stw     r5,28(r1)                 | 15c:	90 c1 00 1c 	stw     r6,28(r1)
 160:	c8 60 00 00 	lfd     f3,lbl_803873F0(0)        | 160:	c8 60 00 00 	lfd     f3,lbl_803873F0(0)
 164:	90 01 00 18 	stw     r0,24(r1)                 | 164:	90 e1 00 18 	stw     r7,24(r1)
 168:	c8 40 00 00 	lfd     f2,lbl_803873F8(0)        | 168:	c8 40 00 00 	lfd     f2,lbl_803873F8(0)
 16c:	c8 01 00 18 	lfd     f0,24(r1)                 | 16c:	c8 01 00 18 	lfd     f0,24(r1)
 170:	ec 80 08 28 	fsubs   f4,f0,f1                  | 170:	ec 80 20 28 	fsubs   f4,f0,f4
 174:	fc 20 20 34 	frsqrte f1,f4                     | 174:	fc 20 20 34 	frsqrte f1,f4
 178:	fc 01 00 72 	fmul    f0,f1,f1                  | 178:	fc 01 00 72 	fmul    f0,f1,f1
 17c:	fc 23 00 72 	fmul    f1,f3,f1                  | 17c:	fc 23 00 72 	fmul    f1,f3,f1
 180:	fc 04 10 3c 	fnmsub  f0,f4,f0,f2               | 180:	fc 04 10 3c 	fnmsub  f0,f4,f0,f2
 184:	fc 21 00 32 	fmul    f1,f1,f0                  | 184:	fc 21 00 32 	fmul    f1,f1,f0
 188:	fc 01 00 72 	fmul    f0,f1,f1                  | 188:	fc 01 00 72 	fmul    f0,f1,f1
 18c:	fc 23 00 72 	fmul    f1,f3,f1                  | 18c:	fc 23 00 72 	fmul    f1,f3,f1
 190:	fc 04 10 3c 	fnmsub  f0,f4,f0,f2               | 190:	fc 04 10 3c 	fnmsub  f0,f4,f0,f2
 194:	fc 21 00 32 	fmul    f1,f1,f0                  | 194:	fc 21 00 32 	fmul    f1,f1,f0
 198:	fc 01 00 72 	fmul    f0,f1,f1                  | 198:	fc 01 00 72 	fmul    f0,f1,f1
 19c:	fc 23 00 72 	fmul    f1,f3,f1                  | 19c:	fc 23 00 72 	fmul    f1,f3,f1
 1a0:	fc 04 10 3c 	fnmsub  f0,f4,f0,f2               | 1a0:	fc 04 10 3c 	fnmsub  f0,f4,f0,f2
 1a4:	fc 01 00 32 	fmul    f0,f1,f0                  | 1a4:	fc 01 00 32 	fmul    f0,f1,f0
 1a8:	fc 84 00 32 	fmul    f4,f4,f0                  | 1a8:	fc 84 00 32 	fmul    f4,f4,f0
 1ac:	fc 80 20 18 	frsp    f4,f4                     | 1ac:	fc 80 20 18 	frsp    f4,f4
 1b0:	48 00 00 c4 	b       274 <fn_80036568+0x274>   | 1b0:	48 00 00 c4 	b       274 <fn_80036568+0x274>
 1b4:	90 a1 00 1c 	stw     r5,28(r1)                 | 1b4:	90 c1 00 1c 	stw     r6,28(r1)
 1b8:	90 01 00 18 	stw     r0,24(r1)                 | 1b8:	90 e1 00 18 	stw     r7,24(r1)
 1bc:	c8 01 00 18 	lfd     f0,24(r1)                 | 1bc:	c8 01 00 18 	lfd     f0,24(r1)
 1c0:	ec 00 08 28 	fsubs   f0,f0,f1                  | 1c0:	ec 00 20 28 	fsubs   f0,f0,f4
 1c4:	fc 00 10 40 	fcmpo   cr0,f0,f2                 | 1c4:	fc 00 08 40 	fcmpo   cr0,f0,f1
 1c8:	40 80 00 0c 	bge     1d4 <fn_80036568+0x1d4>   | 1c8:	40 80 00 10 	bge     1d8 <fn_80036568+0x1d8>
 1cc:	c0 80 00 00 	lfs     f4,lbl_80385AA8(0)        | 1cc:	3c c0 00 00 	lis     r6,lbl_80385AA8
 1d0:	48 00 00 a4 	b       274 <fn_80036568+0x274>   | 1d0:	c0 86 00 00 	lfs     f4,lbl_80385AA8(r6)
 1d4:	90 a1 00 1c 	stw     r5,28(r1)                 | 1d4:	48 00 00 a0 	b       274 <fn_80036568+0x274>
 1d8:	90 01 00 18 	stw     r0,24(r1)                 | 1d8:	90 c1 00 1c 	stw     r6,28(r1)
 1dc:	c8 01 00 18 	lfd     f0,24(r1)                 | 1dc:	3c c0 7f 80 	lis     r6,32640
 1e0:	ec 00 08 28 	fsubs   f0,f0,f1                  | 1e0:	90 e1 00 18 	stw     r7,24(r1)
 1e4:	d0 01 00 08 	stfs    f0,8(r1)                  | 1e4:	c8 01 00 18 	lfd     f0,24(r1)
 1e8:	80 a1 00 08 	lwz     r5,8(r1)                  | 1e8:	ec 00 20 28 	fsubs   f0,f0,f4
 1ec:	54 a6 00 50 	rlwinm  r6,r5,0,1,8               | 1ec:	d0 01 00 08 	stfs    f0,8(r1)
 1f0:	3c 06 80 80 	addis   r0,r6,-32640              | 1f0:	81 21 00 08 	lwz     r9,8(r1)
 1f4:	28 00 00 00 	cmplwi  r0,0                      | 1f4:	55 27 00 50 	rlwinm  r7,r9,0,1,8
 1f8:	41 82 00 1c 	beq     214 <fn_80036568+0x214>   | 1f8:	7c 07 30 00 	cmpw    r7,r6
 1fc:	3c 00 7f 80 	lis     r0,32640                  | 1fc:	41 82 00 14 	beq     210 <fn_80036568+0x210>
 200:	7c 06 00 00 	cmpw    r6,r0                     | 200:	40 80 00 40 	bge     240 <fn_80036568+0x240>
 204:	40 80 00 40 	bge     244 <fn_80036568+0x244>   | 204:	2c 07 00 00 	cmpwi   r7,0
 208:	2c 06 00 00 	cmpwi   r6,0                      | 208:	41 82 00 20 	beq     228 <fn_80036568+0x228>
 20c:	41 82 00 20 	beq     22c <fn_80036568+0x22c>   | 20c:	48 00 00 34 	b       240 <fn_80036568+0x240>
 210:	48 00 00 34 	b       244 <fn_80036568+0x244>   | 210:	55 26 02 7f 	clrlwi. r6,r9,9
 214:	54 a0 02 7f 	clrlwi. r0,r5,9                   | 214:	41 82 00 0c 	beq     220 <fn_80036568+0x220>
 218:	41 82 00 0c 	beq     224 <fn_80036568+0x224>   | 218:	38 c0 00 01 	li      r6,1
 21c:	38 00 00 01 	li      r0,1                      | 21c:	48 00 00 28 	b       244 <fn_80036568+0x244>
 220:	48 00 00 28 	b       248 <fn_80036568+0x248>   | 220:	38 c0 00 02 	li      r6,2
 224:	38 00 00 02 	li      r0,2                      | 224:	48 00 00 20 	b       244 <fn_80036568+0x244>
 228:	48 00 00 20 	b       248 <fn_80036568+0x248>   | 228:	55 26 02 7f 	clrlwi. r6,r9,9
 22c:	54 a0 02 7f 	clrlwi. r0,r5,9                   | 22c:	41 82 00 0c 	beq     238 <fn_80036568+0x238>
 230:	41 82 00 0c 	beq     23c <fn_80036568+0x23c>   | 230:	38 c0 00 05 	li      r6,5
 234:	38 00 00 05 	li      r0,5                      | 234:	48 00 00 10 	b       244 <fn_80036568+0x244>
 238:	48 00 00 10 	b       248 <fn_80036568+0x248>   | 238:	38 c0 00 03 	li      r6,3
 23c:	38 00 00 03 	li      r0,3                      | 23c:	48 00 00 08 	b       244 <fn_80036568+0x244>
 240:	48 00 00 08 	b       248 <fn_80036568+0x248>   | 240:	38 c0 00 04 	li      r6,4
 244:	38 00 00 04 	li      r0,4                      | 244:	2c 06 00 01 	cmpwi   r6,1
 248:	2c 00 00 01 	cmpwi   r0,1                      | 248:	40 82 00 10 	bne     258 <fn_80036568+0x258>
 24c:	40 82 00 0c 	bne     258 <fn_80036568+0x258>   | 24c:	3c c0 00 00 	lis     r6,lbl_80385AA8
 250:	c0 80 00 00 	lfs     f4,lbl_80385AA8(0)        | 250:	c0 86 00 00 	lfs     f4,lbl_80385AA8(r6)
 254:	48 00 00 20 	b       274 <fn_80036568+0x274>   | 254:	48 00 00 20 	b       274 <fn_80036568+0x274>
 258:	6d 05 80 00 	xoris   r5,r8,32768               | 258:	6d 07 80 00 	xoris   r7,r8,32768
 25c:	3c 00 43 30 	lis     r0,17200                  | 25c:	3c c0 43 30 	lis     r6,17200
 260:	90 a1 00 1c 	stw     r5,28(r1)                 | 260:	90 e1 00 1c 	stw     r7,28(r1)
 264:	c8 20 00 00 	lfd     f1,@83(0)                 | 264:	c8 20 00 00 	lfd     f1,lbl_80387378(0)
 268:	90 01 00 18 	stw     r0,24(r1)                 | 268:	90 c1 00 18 	stw     r6,24(r1)
 26c:	c8 01 00 18 	lfd     f0,24(r1)                 | 26c:	c8 01 00 18 	lfd     f0,24(r1)
 270:	ec 80 08 28 	fsubs   f4,f0,f1                  | 270:	ec 80 08 28 	fsubs   f4,f0,f1
 274:	c0 60 00 00 	lfs     f3,lbl_80387400(0)        | 274:	c0 60 00 00 	lfs     f3,lbl_80387400(0)
 278:	fc 04 18 40 	fcmpo   cr0,f4,f3                 | 278:	fc 04 18 40 	fcmpo   cr0,f4,f3
 27c:	40 81 00 60 	ble     2dc <fn_80036568+0x2dc>   | 27c:	40 81 00 60 	ble     2dc <fn_80036568+0x2dc>
 280:	3c a0 43 30 	lis     r5,17200                  | 280:	3c c0 43 30 	lis     r6,17200
 284:	6c e6 80 00 	xoris   r6,r7,32768               | 284:	6c 07 80 00 	xoris   r7,r0,32768
 288:	6d 20 80 00 	xoris   r0,r9,32768               | 288:	6c a0 80 00 	xoris   r0,r5,32768
 28c:	90 c1 00 1c 	stw     r6,28(r1)                 | 28c:	90 e1 00 1c 	stw     r7,28(r1)
 290:	c8 40 00 00 	lfd     f2,@83(0)                 | 290:	c8 40 00 00 	lfd     f2,lbl_80387378(0)
 294:	90 a1 00 18 	stw     r5,24(r1)                 | 294:	90 c1 00 18 	stw     r6,24(r1)
 298:	c8 01 00 18 	lfd     f0,24(r1)                 | 298:	c8 01 00 18 	lfd     f0,24(r1)
 29c:	90 01 00 24 	stw     r0,36(r1)                 | 29c:	90 01 00 24 	stw     r0,36(r1)
 2a0:	ec 20 10 28 	fsubs   f1,f0,f2                  | 2a0:	ec 20 10 28 	fsubs   f1,f0,f2
 2a4:	90 a1 00 20 	stw     r5,32(r1)                 | 2a4:	90 c1 00 20 	stw     r6,32(r1)
 2a8:	c8 01 00 20 	lfd     f0,32(r1)                 | 2a8:	c8 01 00 20 	lfd     f0,32(r1)
 2ac:	ec 23 00 72 	fmuls   f1,f3,f1                  | 2ac:	ec 23 00 72 	fmuls   f1,f3,f1
 2b0:	ec 00 10 28 	fsubs   f0,f0,f2                  | 2b0:	ec 00 10 28 	fsubs   f0,f0,f2
 2b4:	ec 21 20 24 	fdivs   f1,f1,f4                  | 2b4:	ec 21 20 24 	fdivs   f1,f1,f4
 2b8:	ec 03 00 32 	fmuls   f0,f3,f0                  | 2b8:	ec 03 00 32 	fmuls   f0,f3,f0
 2bc:	fc 20 08 1e 	fctiwz  f1,f1                     | 2bc:	fc 20 08 1e 	fctiwz  f1,f1
 2c0:	ec 00 20 24 	fdivs   f0,f0,f4                  | 2c0:	ec 00 20 24 	fdivs   f0,f0,f4
 2c4:	d8 21 00 10 	stfd    f1,16(r1)                 | 2c4:	d8 21 00 10 	stfd    f1,16(r1)
 2c8:	80 e1 00 14 	lwz     r7,20(r1)                 | 2c8:	80 01 00 14 	lwz     r0,20(r1)
 2cc:	fc 00 00 1e 	fctiwz  f0,f0                     | 2cc:	fc 00 00 1e 	fctiwz  f0,f0
 2d0:	d8 01 00 28 	stfd    f0,40(r1)                 | 2d0:	d8 01 00 28 	stfd    f0,40(r1)
 2d4:	81 21 00 2c 	lwz     r9,44(r1)                 | 2d4:	80 a1 00 2c 	lwz     r5,44(r1)
 2d8:	48 00 00 0c 	b       2e4 <fn_80036568+0x2e4>   | 2d8:	48 00 00 0c 	b       2e4 <fn_80036568+0x2e4>
 2dc:	38 00 00 01 	li      r0,1                      | 2dc:	38 c0 00 01 	li      r6,1
 2e0:	98 04 00 1c 	stb     r0,28(r4)                 | 2e0:	98 c4 00 1c 	stb     r6,28(r4)
 2e4:	a8 04 00 18 	lha     r0,24(r4)                 | 2e4:	a9 04 00 18 	lha     r8,24(r4)
 2e8:	39 00 00 00 	li      r8,lbl_80385D04           | 2e8:	38 e0 00 00 	li      r7,lbl_80385D04
 2ec:	38 c0 00 01 	li      r6,1                      | 2ec:	38 c0 00 01 	li      r6,1
 2f0:	7c 00 3a 14 	add     r0,r0,r7                  | 2f0:	7c 08 02 14 	add     r0,r8,r0
 2f4:	b0 04 00 18 	sth     r0,24(r4)                 | 2f4:	b0 04 00 18 	sth     r0,24(r4)
 2f8:	a8 04 00 1a 	lha     r0,26(r4)                 | 2f8:	a8 04 00 1a 	lha     r0,26(r4)
 2fc:	7c 00 4a 14 	add     r0,r0,r9                  | 2fc:	7c 00 2a 14 	add     r0,r0,r5
 300:	b0 04 00 1a 	sth     r0,26(r4)                 | 300:	b0 04 00 1a 	sth     r0,26(r4)
 304:	88 e4 00 10 	lbz     r7,16(r4)                 | 304:	89 04 00 10 	lbz     r8,16(r4)
 308:	88 a4 00 11 	lbz     r5,17(r4)                 | 308:	88 04 00 11 	lbz     r0,17(r4)
 30c:	38 84 00 80 	addi    r4,r4,128                 | 30c:	7c a7 40 ae 	lbzx    r5,r7,r8
 310:	7c 08 38 ae 	lbzx    r0,r8,r7                  | 310:	7c c0 00 30 	slw     r0,r6,r0
 314:	7c c5 28 30 	slw     r5,r6,r5                  | 314:	7c a0 03 78 	or      r0,r5,r0
 318:	7c a0 03 78 	or      r0,r5,r0                  | 318:	7c 07 41 ae 	stbx    r0,r7,r8
 31c:	7c 08 39 ae 	stbx    r0,r8,r7                  | 31c:	38 84 00 20 	addi    r4,r4,32
 320:	42 00 fd 0c 	bdnz    2c <fn_80036568+0x2c>     | 320:	42 00 fd 0c 	bdnz    2c <fn_80036568+0x2c>
 324:	38 00 00 02 	li      r0,2                      | 324:	38 00 00 02 	li      r0,2
 328:	7c 09 03 a6 	mtctr   r0                        | 328:	38 c0 00 00 	li      r6,0
 32c:	88 a3 00 00 	lbz     r5,0(r3)                  | 32c:	7c 09 03 a6 	mtctr   r0
 330:	28 05 00 00 	cmplwi  r5,0                      | 330:	88 a3 00 00 	lbz     r5,0(r3)
 334:	41 82 00 40 	beq     374 <fn_80036568+0x374>   | 334:	28 05 00 00 	cmplwi  r5,0
 338:	54 a4 07 fe 	clrlwi  r4,r5,31                  | 338:	41 82 00 40 	beq     378 <fn_80036568+0x378>
 33c:	54 a0 ff fe 	rlwinm  r0,r5,31,31,31            | 33c:	54 a4 07 fe 	clrlwi  r4,r5,31
 340:	7c 04 02 14 	add     r0,r4,r0                  | 340:	54 a0 ff fe 	rlwinm  r0,r5,31,31,31
 344:	54 a4 f7 fe 	rlwinm  r4,r5,30,31,31            | 344:	7c 84 02 14 	add     r4,r4,r0
 348:	54 a5 ef fe 	rlwinm  r5,r5,29,31,31            | 348:	54 87 06 3e 	clrlwi  r7,r4,24
 34c:	54 00 06 3e 	clrlwi  r0,r0,24                  | 34c:	54 a0 f7 fe 	rlwinm  r0,r5,30,31,31
 350:	7c 84 02 14 	add     r4,r4,r0                  | 350:	54 a4 ef fe 	rlwinm  r4,r5,29,31,31
 354:	54 84 06 3e 	clrlwi  r4,r4,24                  | 354:	7c a7 02 14 	add     r5,r7,r0
 358:	38 00 00 01 	li      r0,1                      | 358:	38 00 00 01 	li      r0,1
 35c:	7c 85 22 14 	add     r4,r5,r4                  | 35c:	54 a7 06 3e 	clrlwi  r7,r5,24
 360:	54 84 06 3e 	clrlwi  r4,r4,24                  | 360:	7c 87 22 14 	add     r4,r7,r4
 364:	7c 04 00 10 	subfc   r0,r4,r0                  | 364:	54 87 06 3e 	clrlwi  r7,r4,24
 368:	7c 00 01 10 	subfe   r0,r0,r0                  | 368:	7c 07 00 10 	subfc   r0,r7,r0
 36c:	7c 80 00 38 	and     r0,r4,r0                  | 36c:	7c 00 01 10 	subfe   r0,r0,r0
 370:	98 03 00 00 	stb     r0,0(r3)                  | 370:	7c e0 00 38 	and     r0,r7,r0
 374:	88 a3 00 01 	lbz     r5,1(r3)                  | 374:	98 03 00 00 	stb     r0,0(r3)
 378:	28 05 00 00 	cmplwi  r5,0                      | 378:	8c a3 00 01 	lbzu    r5,1(r3)
 37c:	41 82 00 40 	beq     3bc <fn_80036568+0x3bc>   | 37c:	28 05 00 00 	cmplwi  r5,0
 380:	54 a4 07 fe 	clrlwi  r4,r5,31                  | 380:	41 82 00 40 	beq     3c0 <fn_80036568+0x3c0>
 384:	54 a0 ff fe 	rlwinm  r0,r5,31,31,31            | 384:	54 a4 07 fe 	clrlwi  r4,r5,31
 388:	7c 04 02 14 	add     r0,r4,r0                  | 388:	54 a0 ff fe 	rlwinm  r0,r5,31,31,31
 38c:	54 a4 f7 fe 	rlwinm  r4,r5,30,31,31            | 38c:	7c 84 02 14 	add     r4,r4,r0
 390:	54 a5 ef fe 	rlwinm  r5,r5,29,31,31            | 390:	54 87 06 3e 	clrlwi  r7,r4,24
 394:	54 00 06 3e 	clrlwi  r0,r0,24                  | 394:	54 a0 f7 fe 	rlwinm  r0,r5,30,31,31
 398:	7c 84 02 14 	add     r4,r4,r0                  | 398:	54 a4 ef fe 	rlwinm  r4,r5,29,31,31
 39c:	54 84 06 3e 	clrlwi  r4,r4,24                  | 39c:	7c a7 02 14 	add     r5,r7,r0
 3a0:	38 00 00 01 	li      r0,1                      | 3a0:	38 00 00 01 	li      r0,1
 3a4:	7c 85 22 14 	add     r4,r5,r4                  | 3a4:	54 a7 06 3e 	clrlwi  r7,r5,24
 3a8:	54 84 06 3e 	clrlwi  r4,r4,24                  | 3a8:	7c 87 22 14 	add     r4,r7,r4
 3ac:	7c 04 00 10 	subfc   r0,r4,r0                  | 3ac:	54 87 06 3e 	clrlwi  r7,r4,24
 3b0:	7c 00 01 10 	subfe   r0,r0,r0                  | 3b0:	7c 07 00 10 	subfc   r0,r7,r0
 3b4:	7c 80 00 38 	and     r0,r4,r0                  | 3b4:	7c 00 01 10 	subfe   r0,r0,r0
 3b8:	98 03 00 01 	stb     r0,1(r3)                  | 3b8:	7c e0 00 38 	and     r0,r7,r0
 3bc:	38 63 00 02 	addi    r3,r3,2                   | 3bc:	98 03 00 00 	stb     r0,0(r3)
 3c0:	42 00 ff 6c 	bdnz    32c <fn_80036568+0x32c>   | 3c0:	38 63 00 01 	addi    r3,r3,1
 3c4:	38 21 00 30 	addi    r1,r1,48                  | 3c4:	38 c6 00 01 	addi    r6,r6,1
 3c8:	4e 80 00 20 	blr                               | 3c8:	42 00 ff 68 	bdnz    330 <fn_80036568+0x330>
                                                     | 3cc:	38 21 00 30 	addi    r1,r1,48
                                                     | 3d0:	4e 80 00 20 	blr

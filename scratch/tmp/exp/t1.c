typedef float f32;
extern f32 ga;
extern f32 gb[];
void fn(float, float, float, float);
void t(void) { fn(gb[0], gb[0], gb[0], ga); }

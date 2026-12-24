typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern s32 func_8006ea70(u8);
extern s32 D_8012b4f0[];
extern s32 D_8012b500[];

void func_8006e830(void) {
    s32 pad[2];
    u32 i;

    for (i = 0; i < 4U; i++) {
        s32 v;

        if (((i << 1) & 1U)) {
            D_8012b4f0[i] = 0;
        }
        v = func_8006ea70(i);
        D_8012b500[i] = v;
        D_8012b500[i] = v & ~D_8012b4f0[i];
        D_8012b4f0[i] = v;
    }
}

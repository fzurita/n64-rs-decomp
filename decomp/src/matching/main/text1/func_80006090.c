typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} OSContStatus;

typedef struct {
    u8 data[0x68];
} OSPfs;

extern s32 osContStartQuery(void *);
extern void osContGetQuery(OSContStatus *);
extern s32 func_80028b10(void *, OSPfs *, s32);
extern s32 osPfsRepairId(OSPfs *);
extern s32 osRecvMesg(void *, void *, s32);
extern void *D_801042d0;
extern u8 *D_801042d4;
extern OSContStatus *D_801042d8;
extern s32 (*D_801042e0)(s32);
extern OSPfs D_80104320[];

s32 func_80006090(s32 chan) {
    s32 err;
    s32 res;
retry:
    err = 0;
    if ((*D_801042d4 >> chan) & 1) {
        if ((D_801042d8[chan].type & 5) == 5) {
            switch (func_80028b10(D_801042d0, &D_80104320[chan], chan)) {
                case 1:
                    osContStartQuery(D_801042d0);
                    osRecvMesg(D_801042d0, NULL, 1);
                    osContGetQuery(D_801042d8);
                    if (D_801042d8[chan].errno == 8) {
                        goto no_cont;
                    }
                    err = 1;
                    break;
                case 2:
                    err = 7;
                    break;
                case 4:
                    err = 9;
                    break;
                case 10: {
                    res = 0;
                    if (D_801042e0 != NULL) {
                        res = D_801042e0(8);
                    }
                    switch (res) {
                        case 1:
                            goto retry;
                        case 2:
                            osPfsRepairId(&D_80104320[chan]);
                            goto retry;
                        case 0:
                            return 0;
                    }
                    break;
                }
                case 0:
                    return 0;
                case 11:
                    if (D_801042e0 != NULL) {
                        D_801042e0(13);
                    }
                    return 13;
            }
            {
                res = 0;
                if (D_801042e0 != NULL) {
                    res = D_801042e0(err);
                }
                switch (res) {
                    case 0:
                        return err;
                    case 1:
                    case 2:
                        goto retry;
                }
            }
        } else {
            if (D_801042e0 != NULL) {
                D_801042e0(12);
            }
            return 12;
        }
    } else {
no_cont:
        if (D_801042e0 != NULL) {
            D_801042e0(11);
        }
        return 11;
    }
    return err;
}

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x34];
    u16 refs[12];
    u32 flags;
} Actor;

typedef struct {
    u16 type;
    u16 pad2;
    u16 id;
    u8 pad6[0x34 - 6];
    s32 f34;
    u8 pad38[0x44 - 0x38];
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    u8 pad5C[0x68 - 0x5C];
    s32 f68;
    u8 pad6C[0x80 - 0x6C];
    s32 f80;
} Rec;

extern void ovl0_func_800b7be4(void);
extern u16 *func_8006139c(s32);
extern Actor *func_8003eed8(u8 *);
extern void ovl0_func_800b7bf0(Rec *);
extern s32 func_8005a1b0(Rec *, s32);

extern s32 D_801288b4;

void ovl0_func_8009bb50(Rec **recs, s32 count) {
    u16 *ply_list;
    Rec *rec;
    u8 *p;
    u8 *q;
    s32 flag;
    u16 id;
    Actor *act;
    s32 i;

    ovl0_func_800b7be4();
    ply_list = func_8006139c(0);
    ply_list[0] = 0xFFFF;

    while (count > 0) {
        rec = *recs;
        flag = 0;
        switch (rec->type) {
            case 0x18:
                p = (u8 *)(rec->f58 + (u32)rec);
                flag = rec->f34;
                break;
            case 0x19:
                {
                    Actor *a;
                    flag = rec->f44;
                    p = (u8 *)(rec->f68 + (u32)rec);
                    a = func_8003eed8((u8 *)(rec->f80 + (u32)rec));
                    if (a != NULL) {
                        a->flags |= 4;
                    }
                }
                break;
            case 0x3A:
                ovl0_func_800b7bf0(rec);
                p = NULL;
                break;
            default:
                p = NULL;
                break;
        }
        if (p != NULL) {
            if (func_8005a1b0(rec, D_801288b4) == 1) {
                id = rec->id;
                if (flag != 0) {
                    id |= 0x4000;
                }
                if (*p != 0) {
                    p++;
                    if (*p != 0) {
                        do {
                            q = p;
                            while (*q != 0 && *q != '|') {
                                q++;
                            }
                            if (*q == 0) {
                                q--;
                            } else {
                                *q = 0;
                            }
                            if (p[0] == 'p' && p[1] == 'l' && p[2] == 'y' && p[3] == 0) {
                                for (i = 0; i < 0x3F; i++) {
                                    if (ply_list[i] == 0xFFFF) {
                                        ply_list[i] = id;
                                        i++;
                                        ply_list[i] = 0xFFFF;
                                        break;
                                    }
                                }
                            } else {
                                act = func_8003eed8(p);
                                if (act != NULL) {
                                    for (i = 0; i < 0xB; i++) {
                                        if (act->refs[i] == 0xFFFF) {
                                            act->refs[i] = id;
                                            i++;
                                            act->refs[i] = 0xFFFF;
                                            break;
                                        }
                                    }
                                }
                            }
                            p = q + 1;
                        } while (*p != 0);
                    }
                }
            }
        }
        count--;
        recs++;
    }
}

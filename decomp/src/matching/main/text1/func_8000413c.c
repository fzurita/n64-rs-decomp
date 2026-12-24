typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct DirNode {
    u32 file_off;
    u32 uncomp_size;
    u32 stored_size;
    u8 flags;
    u8 pad_d;
    u16 size;
    u8 name[16];
} DirNode;

typedef struct DriveSlot {
    u8 f0[0x20];
    u8 f20[0x20];
    DirNode *image_buf;
    u32 blob_base;
    s32 node_count;
    u16 read_inhibit;
    u8 active;
    u8 pad4f;
} DriveSlot;

extern void func_80007d2c(u8 *, u8 *);
extern s32 func_8002bca0(u8 *);
extern void func_80007d8c(u8 *, u8 *);
extern u8 *func_8002bcc4(u8 *, s32);
extern void record_name_field_copy(u8 *, u8 *, s32);
extern s32 string_compare_max_len_bound(u8 *, u8 *, s32);

extern DriveSlot D_80102670[4];
extern u8 D_80000470[];

DirNode *func_8000413c(s32 dirIdx, u8 *name) {
    u8 buf[256];
    u8 part[24];
    DirNode *dir;
    s32 rem;
    u8 *cur;
    u8 *slash;

    func_80007d2c(buf, D_80102670[dirIdx].f20);
    if (buf[0] != 0 && buf[func_8002bca0(buf) - 1] != '/') {
        func_80007d8c(buf, D_80000470);
    }
    func_80007d8c(buf, name);
    func_80007d8c(buf, D_80000470);

    dir = D_80102670[dirIdx].image_buf;
    rem = D_80102670[dirIdx].node_count;
    cur = buf;
    slash = func_8002bcc4(cur, '/');
    record_name_field_copy(part, cur, slash - cur);
    part[slash - cur] = 0;
    cur = slash + 1;

    do {
        if (string_compare_max_len_bound(part, dir->name, 16) != 0) {
            if (dir->flags & 0x80) {
                u32 skip = dir->size >> 5;
                dir += skip;
                rem -= skip;
            } else {
                dir++;
                rem--;
            }
        } else {
            if (dir->flags & 0x80) {
                rem = dir->size >> 5;
                slash = func_8002bcc4(cur, '/');
                dir++;
                record_name_field_copy(part, cur, slash - cur);
                part[slash - cur] = 0;
                cur = slash + 1;
                rem--;
            } else {
                return dir;
            }
        }
    } while (rem > 0);
    return NULL;
}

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
    u16 device_type;
    u8 status_byte;
    u8 type_byte;
} PadStatusEntry;

typedef struct {
    u16 hdr_word;
    u8 hdr_byte;
    u8 flag_byte;
    s8 pad_rec_type;
    u8 pad5;
} PadReplyRecord;

extern void osRecvMesg(void *, void *, s32);
extern void osSendMesg(void *, void *, s32);
extern PadReplyRecord D_80101b20[4];
extern u32 drive_mount_base_w;
extern s32 pad_press_record_author_msgq;
extern PadStatusEntry pad_type_entries[4];

s32 func_80003724(void) {
    s32 i;
    if (drive_mount_base_w != 0) {
        osRecvMesg(&pad_press_record_author_msgq, NULL, 1);
        for (i = 0; i < 4; i++) {
            u8 stat_type = pad_type_entries[i].type_byte;
            if (((stat_type != 8) && (stat_type != 4)) && (pad_type_entries[i].device_type & 1)) {
                u8 rec_type = D_80101b20[i].pad_rec_type;
                if ((rec_type != 8) && (rec_type != 4)) {
                    PadReplyRecord *dst_hdr_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                    PadReplyRecord *dst_flag_rec;
                    PadReplyRecord *dst_state_rec;
                    dst_hdr_rec->hdr_word = D_80101b20[i].hdr_word;
                    dst_hdr_rec->hdr_byte = D_80101b20[i].hdr_byte;
                    dst_flag_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                    dst_flag_rec->flag_byte = D_80101b20[i].flag_byte;
                    dst_state_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                    dst_state_rec->pad_rec_type = 1;
                    continue;
                }
            }
            {
                PadReplyRecord *dst_clear_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                dst_clear_rec->pad_rec_type = 0;
            }
        }
        osSendMesg(&pad_press_record_author_msgq, NULL, 0);
    }
    return 1;
}

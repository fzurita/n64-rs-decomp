#include "musyx_types.h"

typedef struct VOICE_RT_RS {
    u32 len;
    u32 src;
    u32 dst;
} VOICE_RT_RS;

extern u32 ctrl_blk_free_tail_pp;
extern u32 ctrl_blk_free_head_pp;
extern u32 voice_rt_walk_ptr_w;
extern u32 audio_sample_cache_block_ptr;
extern u32 voice_rt_tbl_pp;
extern u16 voice_rec_count_h;
extern u32 func_80095030(u32, u32);
extern STREAM_BLK_N64 *hwAllocStreamBlock(u32);

void func_8007f380(STREAM_SPLIT_OUT *out, u32 req_start, u32 req_len, u32 seg_tag) {
    u32 ptrs[2];
    u32 lens[2];
    u32 starts[2];
    u16 cnt;
    STREAM_BLK_N64 *blk;
    STREAM_BLK_N64 *prev_blk;
    u32 req_end;
    u32 min_start;
    u32 page_off;

    cnt = 0;
    req_end = req_start + req_len;
    min_start = req_start - 0x600;
    blk = (STREAM_BLK_N64 *)ctrl_blk_free_tail_pp;
    while (blk != 0) {
        prev_blk = F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h);
        if (blk->tag == seg_tag && blk->start < req_end && blk->start > min_start) {
            if (blk->len != 0x600 && blk->start + blk->len < req_start + req_len) {
                u32 add_len = req_start + req_len;
                if (add_len >= blk->start + 0x600) {
                    add_len = 0x600 - blk->len;
                } else {
                    add_len = ((add_len - (blk->start + blk->len)) + 0xFF) & ~0xFF;
                }
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = func_80095030(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start + blk->len;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].len = add_len;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h++].dst = (u32)blk->buf + blk->len;
                blk->len += add_len;
            }
            if ((void *)blk != (void *)ctrl_blk_free_tail_pp) {
                if (F5_PTR(struct STREAM_BLK_N64, blk->next_u.next_h) != 0) {
                    F5_PTR(struct STREAM_BLK_N64, blk->next_u.next_h)->prev_u.prev_h = blk->prev_u.prev_h;
                }
                if (F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h) != 0) {
                    F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h)->next_u.next_h = (F5Ptr32)blk->next_u.next_h;
                } else {
                    ctrl_blk_free_head_pp = blk->next_u.next_h;
                }
                {
                    STREAM_BLK_N64 *tail = (STREAM_BLK_N64 *)ctrl_blk_free_tail_pp;
                    ctrl_blk_free_tail_pp = (u32)blk;
                    *(F5Ptr32 *)&tail->next_u.next_h = (F5Ptr32)(u32)blk;
                    blk->prev_u.prev_h = (u32)tail;
                    blk->next_u.next_h = (F5Ptr32)0;
                }
            }
            if (req_start < blk->start) {
                u32 got;
                ptrs[cnt] = (u32)blk->buf;
                starts[cnt] = blk->start;
                got = req_len - (blk->start - req_start);
                req_len -= got;
                lens[cnt] = got;
                cnt++;
            } else if (req_start + req_len <= blk->start + blk->len) {
                ptrs[cnt] = (u32)blk->buf + (req_start - blk->start);
                starts[cnt] = req_start;
                lens[cnt] = req_len;
                cnt++;
                req_len = 0;
                break;
            } else {
                ptrs[cnt] = (u32)blk->buf + (req_start - blk->start);
                starts[cnt] = req_start;
                lens[cnt] = (blk->start + blk->len) - req_start;
                req_len -= lens[cnt];
                req_start = blk->start + blk->len;
                cnt++;
            }
        }
        blk = prev_blk;
    }
    if (req_len != 0) {
        page_off = (req_start - seg_tag) % 0x600;
        do {
            blk = hwAllocStreamBlock(seg_tag);
            blk->tag = seg_tag;
            blk->start = req_start - page_off;
            if (req_len + page_off >= 0x601) {
                blk->len = 0x600;
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = func_80095030(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].len = 0x600;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h++].dst = (u32)blk->buf;
                ptrs[cnt] = (u32)blk->buf + page_off;
                starts[cnt] = blk->start + page_off;
                lens[cnt] = 0x600 - page_off;
                cnt++;
                {
                    u32 d = page_off - 0x600;
                    req_len = req_len - (0x600 - page_off);
                    req_start -= d;
                }
            } else {
                blk->len = (req_len + page_off + 0xFF) & ~0xFF;
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = func_80095030(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].len = blk->len;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h++].dst = (u32)blk->buf;
                ptrs[cnt] = (u32)blk->buf + page_off;
                starts[cnt] = blk->start + page_off;
                lens[cnt] = req_len;
                cnt++;
                req_len = 0;
            }
            page_off = 0;
        } while (req_len != 0);
    }
    if (cnt == 1) {
        out->ptrs[0] = ptrs[0];
        out->lens[0] = lens[0];
        out->lens[1] = 0;
    } else {
        if (starts[0] < starts[1]) {
            out->ptrs[0] = ptrs[0];
            out->ptrs[1] = ptrs[1];
            out->lens[0] = lens[0];
            out->lens[1] = lens[1];
        } else {
            out->ptrs[0] = ptrs[1];
            out->ptrs[1] = ptrs[0];
            out->lens[0] = lens[1];
            out->lens[1] = lens[0];
        }
    }
}

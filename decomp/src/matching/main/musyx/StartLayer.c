#include "musyx_types.h"
#include "bfn_constants.h"

extern SYNTH_VOICE synthVoice[32];
extern void *dataGetLayer(u16 cid, u16 *n);
extern u8 inpGetMidiPortState(u8 midi, u8 midiSet);
extern u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet);
extern u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning,
                    u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid, u8 vGroup);
extern u32 vidMakeNew(SYNTH_VOICE *svoice);

static __inline__ u32 _check_port_n64(u8 key, u8 midi, u8 midiSet);
static __inline__ u32 _check_port_n64(u8 key, u8 midi, u8 midiSet) {
    u32 vid;
    if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
        if ((vid = do_voice_portamento(key & 0x7f, midi, midiSet)) != INVALID_HANDLE_U32) {
            return vid;
        }
    }
    return INVALID_HANDLE_U32;
}

u32 StartLayer(u32 id_prio_max, u16 layerID, u8 key, u8 vol, u8 panning,
               u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup) {
    u16 n;
    u32 vid;
    u32 new_id;
    u32 tmp_vid;
    u32 id;
    LAYER *l;
    LAYER *l0;
    s32 p;
    s32 k;
    u8 v;
    s32 pr;
    s32 i;

    vid = INVALID_HANDLE_U32;
    if ((l0 = (LAYER *)dataGetLayer(id_prio_max >> 16, &n)) == NULL) {
        goto end;
    }

    for (i = 0; i < n; ++i) {
        l = &l0[i];
        if (l->id == INVALID_IDX_U16 || l->keyLow > (key & 0x7f) || l->keyHigh < (key & 0x7f)) {
            continue;
        }

        k = (key & 0x7f) + l->transpose;
        k = k > 127 ? 127 : k < 0 ? 0 : k;

        if ((tmp_vid = _check_port_n64(k, midi, midiSet)) != INVALID_HANDLE_U32) {
            return tmp_vid;
        }

        if ((l->panning & 0x80) == 0) {
            p = l->panning - 0x40;
            p += panning;
            p = p < 0 ? 0 : (p > 0x7f ? 0x7f : p);
        } else {
            p = 0x80;
        }

        v = (vol * l->volume) / 0x7f;
        pr = ((id_prio_max >> 8) & 0xFF);
        pr += l->prioOffset;
        pr = pr > 0xFF ? 0xFF : pr < 0 ? 0 : pr;
        {
            u32 da = (u32)vol ^ (u32)l;
            u32 db = da ^ (u32)i;
            da ^= db;
        }
        {
            u32 mac_id_pm = (id_prio_max & 0xFF) | ((u32)pr << 8) | ((u32)l->id << 16);
            if ((l->id & 0xC000) == 0) {
                if (vid == INVALID_HANDLE_U32) {
                    id = macStart(mac_id_pm, layerID, k | (key & 0x80), v, p,
                                  midi, midiSet, step, trackid, 0, vGroup);
                    if (id != INVALID_HANDLE_U32) {
                        vid = vidMakeNew(&synthVoice[id & 0xff]);
                    }
                } else if ((new_id = macStart(mac_id_pm, layerID, k | (key & 0x80), v, p,
                                              midi, midiSet, step, trackid, 0, vGroup)) != INVALID_HANDLE_U32) {
                    synthVoice[id & 0xff].child = new_id;
                    synthVoice[new_id & 0xff].parent = id;
                    id = new_id;
                }
            }
        }
    }

end:
    return vid;
}

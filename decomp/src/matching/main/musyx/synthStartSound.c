#include "musyx_types.h"
#include "bfn_constants.h"

extern u8 inpGetMidiPortState(u8 midi, u8 midiSet);
extern u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet);
extern void *dataGetKeymap(u16 cid);
extern u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning,
                    u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid, u8 vGroup);
extern u32 StartLayer(u32 id_prio_max, u16 layerID, u8 key, u8 vol, u8 panning,
                      u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup);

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

u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                    u16 step, u16 trackid, u8 vGroup, s16 prioOffset) {
    u16 id = id_prio_max >> 16;
    s32 pr;
    u32 tmp_vid;
    KEYMAP *km;
    s32 k;
    s32 p;
    u8 o;
    pr = ((id_prio_max >> 8) & 0xFF) + prioOffset;
    pr = pr < 0 ? 0 : pr > 0xFF ? 0xFF : pr;
    id_prio_max = (id_prio_max & 0xFFFF00FF) | ((u32)pr << 8);
    switch (id & 0xC000) {
    case SND_ID_MACRO:
        if ((tmp_vid = _check_port_n64(key, midi, midiSet)) != INVALID_HANDLE_U32) {
            return tmp_vid;
        }
        return macStart(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                        step, trackid, 1, vGroup);
    case SND_ID_KEYMAP:
        if ((km = (KEYMAP *)dataGetKeymap(id)) != NULL) {
            o = key & 0x7f;
            if (km[o].id != INVALID_IDX_U16) {
                if ((km[o].panning & 0x80) == 0) {
                    p = km[key].panning - 0x40;
                    p += panning;
                    if (p < 0) {
                        panning = 0;
                    } else if (p > 0x7f) {
                        panning = 0x7f;
                    } else {
                        panning = p;
                    }
                } else {
                    panning = 0x80;
                }
                k = (key & 0x7f) + km[o].transpose;
                k = k > 127 ? 127 : k < 0 ? 0 : k;
                pr = pr + km[o].prioOffset;
                pr = pr > 0xFF ? 0xFF : pr < 0 ? 0 : pr;
                id_prio_max &= 0xFF;
                id_prio_max |= ((u32)pr << 8);
                id_prio_max |= ((u32)km[o].id << 16);
                if ((km[o].id & 0xC000) == 0) {
                    if ((tmp_vid = _check_port_n64(k, midi, midiSet)) != INVALID_HANDLE_U32) {
                        return tmp_vid;
                    }
                    return macStart(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                    step, trackid, 1, vGroup);
                } else {
                    return StartLayer(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                      step, trackid, vGroup);
                }
            }
        }
        return INVALID_HANDLE_U32;
    case SND_ID_LAYER:
        return StartLayer(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                          step, trackid, vGroup);
    }
    return INVALID_HANDLE_U32;
}

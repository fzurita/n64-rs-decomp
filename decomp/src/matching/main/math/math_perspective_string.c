/* Merged Pure-C TU: main/math/math_perspective_string (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 strlen(const u8 *);
extern s32 get_string_length(u8 *);
extern __inline__ s32 cmp_max(u8 *a, u8 *b, s32 n);
s32 string_compare_strlen_bound(const u8 *str1, const u8 *str2);
u8 *name_table_entry_walk(u8 *arg_passthru_1, u8 *arg_walk_2);
u8 *dir_name_entry_walk(u8 *dstNamePtr, u8 *srcNamePtr);
u8 *append_string_to_end_of_dst(u8 *dstStrPtr, u8 *srcStrPtr, s32 copyLimitWord);

static __inline__ u8 to_lower(u8 c) { if (c >= 65 && c <= 90) c += 32; return c; }

static __inline__ s32 my_strnicmp(const u8 *s1, const u8 *s2, s32 n) {
    while (n > 0) {
        if (*s1 == 0 && *s2 == 0) return 0;
        if (to_lower(*s1) > to_lower(*s2)) return 1;
        if (to_lower(*s1) < to_lower(*s2)) return -1;
        s1++; s2++; n--;
    }
    return 0;
}

s32 string_compare_icase_strlen_bound(const u8 *a, const u8 *b) { s32 l0=strlen(a), l1=strlen(b); if (l1<l0) l1=l0; return my_strnicmp(a,b,l1); }

u8 *name_table_entry_walk(u8 *arg0, u8 *arg1) {
    u8 *var_a1;
    u8 *var_v1;
    u8 temp_v0;

    var_a1 = arg1;
    var_v1 = arg0;
    do {
        temp_v0 = *var_a1;
        var_a1 += 1;
        *var_v1 = temp_v0;
        var_v1 += 1;
    } while (temp_v0);
    return arg0;
}

u8 *record_name_field_copy(u8 *dst, const u8 *src, s32 n) {
    u8 *p = dst;
    for (; n > 0; n--) {
        *p++ = (*src != 0) ? *src++ : 0;
    }
    return dst;
}

u8 *dir_name_entry_walk(u8 *arg0, u8 *arg1) {
    u8 *var_a1;
    u8 *var_v1;
    u8 temp_v0;

    var_a1 = arg1;
    var_v1 = arg0;
    if (*arg0 != 0) {
        do {
            var_v1 += 1;
        } while (*var_v1 != 0);
    }
    do {
        temp_v0 = *var_a1;
        var_a1 += 1;
        *var_v1 = temp_v0;
        var_v1 += 1;
    } while (temp_v0);
    return arg0;
}

u8 *append_string_to_end_of_dst(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *dst = arg0;
    while (*dst != 0) {
        dst++;
    }
    do {
        *dst++ = *arg1;
    } while (arg2 > 0 && *arg1++ != 0);
    return arg0;
}

static __inline__ s32 my_strncmp(const u8 *s1, const u8 *s2, s32 n) {
    while (n > 0) {
        if (*s1 == 0 && *s2 == 0) {
            return 0;
        }
        if (*s1 > *s2) {
            return 1;
        }
        if (*s1 < *s2) {
            return -1;
        }
        s1++;
        s2++;
        n--;
    }
    return 0;
}

s32 string_compare_strlen_bound(const u8 *arg0, const u8 *arg1) {
    s32 len0 = strlen(arg0);
    s32 len1 = strlen(arg1);
    if (len1 < len0) {
        len1 = len0;
    }
    return my_strncmp(arg0, arg1, len1);
}

s32 string_compare_max_len_bound(u8 *a, u8 *b, s32 n) {
    while (n > 0) {
        if (*a == 0 && *b == 0) {
            return 0;
        }
        if (*a > *b) {
            return 1;
        }
        if (*a < *b) {
            return -1;
        }
        a++;
        b++;
        n--;
    }
    return 0;
}

static __inline__ u8 to_lower_u7(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        c += 0x20;
    }
    return c;
}

s32 string_compare_icase_max_len_bound(const u8 *s1, const u8 *s2, s32 n) {
    while (n > 0) {
        if (*s1 == 0 && *s2 == 0) {
            return 0;
        }
        if (to_lower_u7(*s1) > to_lower(*s2)) {
            return 1;
        }
        if (to_lower_u7(*s1) < to_lower_u7(*s2)) {
            return -1;
        }
        s1++;
        s2++;
        n--;
    }
    return 0;
}

u8 char_to_lower(u8 arg0) {
    if (arg0 >= 'A' && arg0 <= 'Z') {
        arg0 += 0x20;
    }
    return arg0;
}

void mem_fill_byte_fast(s8 *arg0, s8 arg1, u32 arg2)
{
  s8 *var_v0;
  u32 var_v1;
  int tmp0;
  tmp0 = arg2 != 0;
  var_v1 = 0;
  if (tmp0)
  {
    var_v0 = arg0;
    do
    {
      var_v0 = arg0 + var_v1;
      *var_v0 = arg1;
      var_v1 += 1;
    }
    while (var_v1 < arg2);
  }
}

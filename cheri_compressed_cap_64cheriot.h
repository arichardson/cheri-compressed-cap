/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Alex Richardson
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
// This file defines the CHERIoT compressed capability format.
#define CC_IS_CHERIOT

#define CC_FORMAT_LOWER 64cheriot
#define CC_FORMAT_UPPER 64CHERIOT
#define CC64CHERIOT_CAP_SIZE 8
#define CC64CHERIOT_CAP_BITS 64
#define CC64CHERIOT_ADDR_WIDTH 32
#define CC64CHERIOT_LEN_WIDTH 33
#define CC64CHERIOT_MANTISSA_WIDTH 9
#define CC64CHERIOT_MAX_EXPONENT 24
#define CC64CHERIOT_CURSOR_MASK 0xFFFFFFFF

#define CC64CHERIOT_MAX_ADDRESS_PLUS_ONE ((cc64cheriot_length_t)1u << CC64CHERIOT_ADDR_WIDTH)
#define CC64CHERIOT_NULL_TOP 0
#define CC64CHERIOT_NULL_LENGTH 0
#define CC64CHERIOT_MAX_LENGTH CC64CHERIOT_MAX_ADDRESS_PLUS_ONE
#define CC64CHERIOT_MAX_TOP CC64CHERIOT_MAX_ADDRESS_PLUS_ONE
#define CC64CHERIOT_MAX_ADDR UINT32_MAX
/* Special otypes are allocated upwards from 0 */
#define CC64CHERIOT_SPECIAL_OTYPE_VAL(val) (val##u)
#define CC64CHERIOT_SPECIAL_OTYPE_VAL_SIGNED(val) (val##u)
// CHERIoT always supports a single global/local bit.
#define CC64CHERIOT_MANDATORY_LEVEL_BITS 1
#define CC64CHERIOT_MAX_LEVEL_BITS CC64CHERIOT_MANDATORY_LEVEL_BITS

#include "cheri_compressed_cap_macros.h"

/* ignore ISO C restricts enumerator values to range of 'int' */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
enum {
    _CC_FIELD(RESERVED, 63, 63),
    _CC_FIELD(CPERMS, 62, 57),
    _CC_FIELD(OTYPE, 56, 54), // 3-bit compressed otype
    _CC_FIELD(EBT, 53, 32),

    _CC_FIELD(EXPONENT, 53, 50),
    _CC_FIELD(EXP_NONZERO_TOP, 49, 41),
    _CC_FIELD(EXP_NONZERO_BOTTOM, 40, 32),
    // Aliased to EXP_NONZERO_* since CHERIoT always uses an explicit exponent (IE = true).
    _CC_FIELD(EXP_ZERO_TOP, 49, 41),
    _CC_FIELD(EXP_ZERO_BOTTOM, 40, 32),

    // The FIELD_INTERNAL_EXPONENT_SIZE name is currently required by various static assertions.
    // CHERIoT stores the 4-bit exponent in its own field rather than split across B and T.
    _CC_N(FIELD_INTERNAL_EXPONENT_SIZE) = _CC_N(FIELD_EXPONENT_SIZE),
    _CC_N(FIELD_EXPONENT_HIGH_PART_SIZE) = 0,
    _CC_N(FIELD_EXPONENT_LOW_PART_SIZE) = 0,
};
#pragma GCC diagnostic pop

// Architectural otype width is 4 bits (3-bit compressed cotype expands using the executable format bit).
#define CC64CHERIOT_OTYPE_BITS 4

// Architectural permissions as returned by CGetPerm (matching CHERIoT Sail getCapPerms).
#define CC64CHERIOT_PERM_GLOBAL (1 << 0)
#define CC64CHERIOT_PERM_LOAD_GLOBAL (1 << 1)
#define CC64CHERIOT_PERM_STORE (1 << 2)
#define CC64CHERIOT_PERM_LOAD_MUTABLE (1 << 3)
#define CC64CHERIOT_PERM_STORE_LOCAL (1 << 4)
#define CC64CHERIOT_PERM_LOAD (1 << 5)
#define CC64CHERIOT_PERM_LOAD_STORE_CAP (1 << 6)
#define CC64CHERIOT_PERM_ACCESS_SYS_REGS (1 << 7)
#define CC64CHERIOT_PERM_EXECUTE (1 << 8)
#define CC64CHERIOT_PERM_UNSEAL (1 << 9)
#define CC64CHERIOT_PERM_SEAL (1 << 10)
#define CC64CHERIOT_PERM_USER0 (1 << 11)

#define CC64CHERIOT_PERMS_ALL (0x7ff)
#define CC64CHERIOT_UPERMS_ALL (0x1)
#define CC64CHERIOT_UPERMS_SHFT (11)
#define CC64CHERIOT_PERM_SW_ALL (CC64CHERIOT_UPERMS_ALL << CC64CHERIOT_UPERMS_SHFT)
#define CC64CHERIOT_PERMS_MASK (CC64CHERIOT_PERMS_ALL | CC64CHERIOT_PERM_SW_ALL)
// CHERIoT has three disjoint root caps; RESET_PESBT uses root_cap_mem (global=1, mem-rw-cap with SL, LM, LG).
#define CC64CHERIOT_ENCODED_INFINITE_PERMS(lvbits) _CC_ENCODE_FIELD(0x3fu, CPERMS)

enum _CC_N(OTypes) {
    CC64CHERIOT_MAX_REPRESENTABLE_OTYPE = ((1u << CC64CHERIOT_OTYPE_BITS) - 1u),
    _CC_SPECIAL_OTYPE(OTYPE_UNSEALED, 0),
    _CC_SPECIAL_OTYPE(OTYPE_SENTRY, 1),
    _CC_SPECIAL_OTYPE(OTYPE_SENTRY_ID, 2),
    _CC_SPECIAL_OTYPE(OTYPE_SENTRY_IE, 3),
    _CC_SPECIAL_OTYPE(OTYPE_SENTRY_BID, 4),
    _CC_SPECIAL_OTYPE(OTYPE_SENTRY_BIE, 5),
    _CC_N(MIN_RESERVED_OTYPE) = _CC_N(OTYPE_UNSEALED),
    _CC_N(MAX_RESERVED_OTYPE) = 7u,
};

#define CC64CHERIOT_LS_SPECIAL_OTYPES(ITEM, ...)                                                                       \
    ITEM(OTYPE_UNSEALED, __VA_ARGS__)                                                                                  \
    ITEM(OTYPE_SENTRY, __VA_ARGS__)                                                                                    \
    ITEM(OTYPE_SENTRY_ID, __VA_ARGS__)                                                                                 \
    ITEM(OTYPE_SENTRY_IE, __VA_ARGS__)                                                                                 \
    ITEM(OTYPE_SENTRY_BID, __VA_ARGS__)                                                                                \
    ITEM(OTYPE_SENTRY_BIE, __VA_ARGS__)

// CHERIoT always has an explicit 4-bit exponent (0..14, with 0xf encoding E = 24).
#define CC64CHERIOT_ENCODE_IE(IE) (UINT32_C(0))
#define CC64CHERIOT_EXTRACT_IE(pesbt) (1)
#define CC64CHERIOT_ENCODE_EXPONENT(E) _CC_ENCODE_FIELD((E) == CC64CHERIOT_MAX_EXPONENT ? 0xfu : (E), EXPONENT)
#define CC64CHERIOT_EXTRACT_EXPONENT(pesbt)                                                                            \
    (_CC_EXTRACT_FIELD(pesbt, EXPONENT) == 0xfu ? CC64CHERIOT_MAX_EXPONENT : _CC_EXTRACT_FIELD(pesbt, EXPONENT))
#define CC64CHERIOT_RESERVED_BITS CC64CHERIOT_FIELD_RESERVED_SIZE
#define CC64CHERIOT_HAS_BASE_TOP_SPECIAL_CASES 0
#define CC64CHERIOT_USES_V9_CORRECTION_FACTORS 0
#define CC64CHERIOT_USES_LEN_MSB 0
#define CC64CHERIOT_HAS_EXECUTION_MODE 0
#define CC64CHERIOT_HAS_SINGLE_ROOT_CAP 0
#define CC64CHERIOT_HAS_CUSTOM_OTYPE 1
#define _CC_CUSTOM_COMPUTE_EBT

#include "cheri_compressed_cap_common.h"

static inline _cc_addr_t _cc_N(get_reserved)(const _cc_cap_t* cap) {
    return cap->cr_pesbt & _CC_N(FIELD_RESERVED_MASK64);
}

static inline bool _cc_N(is_exe_format)(_cc_addr_t pesbt) {
    return (_CC_EXTRACT_FIELD(pesbt, CPERMS) & 0x18u) == 0x08u;
}

static inline uint32_t _cc_N(get_otype)(const _cc_cap_t* cap) {
    uint32_t cotype = (uint32_t)_CC_EXTRACT_FIELD(cap->cr_pesbt, OTYPE);
    if (cotype == 0) {
        return 0;
    }
    return (_cc_N(is_exe_format)(cap->cr_pesbt) ? 0u : 8u) | cotype;
}

static inline void _cc_N(update_otype)(_cc_cap_t* cap, _cc_addr_t value) {
    _cc_api_requirement(value <= CC64CHERIOT_MAX_REPRESENTABLE_OTYPE, "invalid otype");
    cap->cr_pesbt = _CC_DEPOSIT_FIELD(cap->cr_pesbt, value & 0x7u, OTYPE);
}

static inline _cc_addr_t _cc_N(get_all_permissions)(const _cc_cap_t* cap) {
    uint32_t cperms = (uint32_t)_CC_EXTRACT_FIELD(cap->cr_pesbt, CPERMS);
    _cc_addr_t perms = (cperms & 0x20u) ? CC64CHERIOT_PERM_GLOBAL : 0;
    uint32_t fmt = cperms & 0x1fu;
    if ((fmt & 0x18u) == 0x18u) {
        // mem-rw-cap: 0b11 @ [SL, LM, LG]
        perms |= CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP | CC64CHERIOT_PERM_STORE;
        if (fmt & 0x4u)
            perms |= CC64CHERIOT_PERM_STORE_LOCAL;
        if (fmt & 0x2u)
            perms |= CC64CHERIOT_PERM_LOAD_MUTABLE;
        if (fmt & 0x1u)
            perms |= CC64CHERIOT_PERM_LOAD_GLOBAL;
    } else if ((fmt & 0x1cu) == 0x14u) {
        // mem-ro-cap: 0b101 @ [LM, LG]
        perms |= CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP;
        if (fmt & 0x2u)
            perms |= CC64CHERIOT_PERM_LOAD_MUTABLE;
        if (fmt & 0x1u)
            perms |= CC64CHERIOT_PERM_LOAD_GLOBAL;
    } else if (fmt == 0x10u) {
        // mem-wo-cap: 0b10000
        perms |= CC64CHERIOT_PERM_STORE | CC64CHERIOT_PERM_LOAD_STORE_CAP;
    } else if ((fmt & 0x1cu) == 0x10u) {
        // mem-data: 0b100 @ [LD, SD]
        if (fmt & 0x2u)
            perms |= CC64CHERIOT_PERM_LOAD;
        if (fmt & 0x1u)
            perms |= CC64CHERIOT_PERM_STORE;
    } else if ((fmt & 0x18u) == 0x08u) {
        // Executable format: 0b01 @ [SR, LM, LG]
        perms |= CC64CHERIOT_PERM_EXECUTE | CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP;
        if (fmt & 0x4u)
            perms |= CC64CHERIOT_PERM_ACCESS_SYS_REGS;
        if (fmt & 0x2u)
            perms |= CC64CHERIOT_PERM_LOAD_MUTABLE;
        if (fmt & 0x1u)
            perms |= CC64CHERIOT_PERM_LOAD_GLOBAL;
    } else {
        // Sealing format: 0b00 @ [U0, SE, US]
        if (fmt & 0x4u)
            perms |= CC64CHERIOT_PERM_USER0;
        if (fmt & 0x2u)
            perms |= CC64CHERIOT_PERM_SEAL;
        if (fmt & 0x1u)
            perms |= CC64CHERIOT_PERM_UNSEAL;
    }
    return perms;
}

static inline bool _cc_N(set_permissions)(_cc_cap_t* cap, _cc_addr_t permissions) {
    _cc_api_requirement((permissions & CC64CHERIOT_PERMS_MASK) == permissions, "invalid permissions");
    uint32_t cperms = (permissions & CC64CHERIOT_PERM_GLOBAL) ? 0x20u : 0u;
    if ((permissions & CC64CHERIOT_PERM_EXECUTE) && (permissions & CC64CHERIOT_PERM_LOAD) &&
        (permissions & CC64CHERIOT_PERM_LOAD_STORE_CAP)) {
        // Executable format: 0b01 @ [SR, LM, LG]
        cperms |= 0x08u;
        if (permissions & CC64CHERIOT_PERM_ACCESS_SYS_REGS)
            cperms |= 0x4u;
        if (permissions & CC64CHERIOT_PERM_LOAD_MUTABLE)
            cperms |= 0x2u;
        if (permissions & CC64CHERIOT_PERM_LOAD_GLOBAL)
            cperms |= 0x1u;
    } else if ((permissions & CC64CHERIOT_PERM_LOAD) && (permissions & CC64CHERIOT_PERM_LOAD_STORE_CAP) &&
               (permissions & CC64CHERIOT_PERM_STORE)) {
        // mem-rw-cap: 0b11 @ [SL, LM, LG]
        cperms |= 0x18u;
        if (permissions & CC64CHERIOT_PERM_STORE_LOCAL)
            cperms |= 0x4u;
        if (permissions & CC64CHERIOT_PERM_LOAD_MUTABLE)
            cperms |= 0x2u;
        if (permissions & CC64CHERIOT_PERM_LOAD_GLOBAL)
            cperms |= 0x1u;
    } else if ((permissions & CC64CHERIOT_PERM_LOAD) && (permissions & CC64CHERIOT_PERM_LOAD_STORE_CAP)) {
        // mem-ro-cap: 0b101 @ [LM, LG]
        cperms |= 0x14u;
        if (permissions & CC64CHERIOT_PERM_LOAD_MUTABLE)
            cperms |= 0x2u;
        if (permissions & CC64CHERIOT_PERM_LOAD_GLOBAL)
            cperms |= 0x1u;
    } else if ((permissions & CC64CHERIOT_PERM_STORE) && (permissions & CC64CHERIOT_PERM_LOAD_STORE_CAP)) {
        // mem-wo-cap: 0b10000
        cperms |= 0x10u;
    } else if ((permissions & CC64CHERIOT_PERM_LOAD) || (permissions & CC64CHERIOT_PERM_STORE)) {
        // mem-data: 0b100 @ [LD, SD]
        cperms |= 0x10u;
        if (permissions & CC64CHERIOT_PERM_LOAD)
            cperms |= 0x2u;
        if (permissions & CC64CHERIOT_PERM_STORE)
            cperms |= 0x1u;
    } else {
        // Sealing format: 0b00 @ [U0, SE, US]
        if (permissions & CC64CHERIOT_PERM_USER0)
            cperms |= 0x4u;
        if (permissions & CC64CHERIOT_PERM_SEAL)
            cperms |= 0x2u;
        if (permissions & CC64CHERIOT_PERM_UNSEAL)
            cperms |= 0x1u;
    }
    cap->cr_pesbt = _CC_DEPOSIT_FIELD(cap->cr_pesbt, cperms, CPERMS);
    return _cc_N(get_all_permissions)(cap) == permissions;
}

static inline bool _cc_N(has_valid_permissions_encoding)(const _cc_cap_t* cap) {
    (void)cap;
    return true;
}

static inline _cc_addr_t _cc_N(legalize_permissions)(const _cc_cap_t* cap, _cc_addr_t permissions) {
    _cc_cap_t tmp = *cap;
    _cc_N(set_permissions)(&tmp, permissions & CC64CHERIOT_PERMS_MASK);
    return _cc_N(get_all_permissions)(&tmp);
}

static inline _cc_cap_t _cc_N(make_root_cap_mem)(_cc_addr_t base, _cc_addr_t cursor, _cc_length_t top) {
    return _cc_N(make_max_perms_cap)(base, cursor, top);
}

static inline _cc_cap_t _cc_N(make_root_cap_exe)(_cc_addr_t base, _cc_addr_t cursor, _cc_length_t top) {
    _cc_cap_t cap = _cc_N(make_max_perms_cap)(base, cursor, top);
    _cc_maybe_unused bool ok = _cc_N(set_permissions)(
        &cap, CC64CHERIOT_PERM_GLOBAL | CC64CHERIOT_PERM_EXECUTE | CC64CHERIOT_PERM_ACCESS_SYS_REGS |
                  CC64CHERIOT_PERM_LOAD_STORE_CAP | CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_MUTABLE |
                  CC64CHERIOT_PERM_LOAD_GLOBAL);
    _cc_debug_assert(ok && "failed to set exe root permissions");
    return cap;
}

static inline _cc_cap_t _cc_N(make_root_cap_seal)(_cc_addr_t base, _cc_addr_t cursor, _cc_length_t top) {
    _cc_cap_t cap = _cc_N(make_max_perms_cap)(base, cursor, top);
    _cc_maybe_unused bool ok = _cc_N(set_permissions)(&cap, CC64CHERIOT_PERM_GLOBAL | CC64CHERIOT_PERM_USER0 |
                                                                CC64CHERIOT_PERM_SEAL | CC64CHERIOT_PERM_UNSEAL);
    _cc_debug_assert(ok && "failed to set seal root permissions");
    return cap;
}

static inline uint32_t _cc_N(compute_ebt)(_cc_addr_t req_base, _cc_length_t req_top, _cc_addr_t* alignment_mask,
                                          bool* exact) {
    _cc_debug_assert(req_base <= req_top && "Cannot invert base and top");
    _cc_length_t req_length65 = req_top - req_base;
    uint32_t e_sat;
    if (req_length65 > _CC_MAX_ADDR) {
        e_sat = _CC_MAX_EXPONENT;
    } else {
        uint32_t len_hi = (uint32_t)req_length65 >> _CC_MANTISSA_WIDTH;
        uint32_t e = len_hi == 0 ? 0 : (_cc_N(idx_MSNZ)(len_hi) + 1);
        e_sat = e > 14 ? _CC_MAX_EXPONENT : e;
    }
    const unsigned bt_width = _CC_MANTISSA_WIDTH + 1;
    _cc_addr_t B = (_cc_addr_t)_cc_N(truncate64)(req_base >> e_sat, bt_width);
    _cc_addr_t T = (_cc_addr_t)_cc_N(truncate64)((_cc_addr_t)(req_top >> e_sat), bt_width);
    _cc_length_t maskLo = (((_cc_length_t)1u) << e_sat) - 1;
    bool lostSignificantTop = (req_top & maskLo) != 0;
    if (lostSignificantTop) {
        T = (_cc_addr_t)_cc_N(truncate64)(T + 1, bt_width);
    }
    if (_cc_N(truncate64)(T - B, bt_width) > _CC_BITMASK64(_CC_MANTISSA_WIDTH)) {
        e_sat = e_sat < 14 ? e_sat + 1 : _CC_MAX_EXPONENT;
        B = (_cc_addr_t)_cc_N(truncate64)(req_base >> e_sat, bt_width);
        T = (_cc_addr_t)_cc_N(truncate64)((_cc_addr_t)(req_top >> e_sat), bt_width);
        maskLo = (((_cc_length_t)1u) << e_sat) - 1;
        lostSignificantTop = (req_top & maskLo) != 0;
        if (lostSignificantTop) {
            T = (_cc_addr_t)_cc_N(truncate64)(T + 1, bt_width);
        }
    }
    bool lostSignificantBase = (req_base & maskLo) != 0;
    *exact = !lostSignificantBase && !lostSignificantTop;
    if (alignment_mask) {
        *alignment_mask = (_cc_addr_t)(UINT32_MAX << e_sat);
    }
    return _CC_N(ENCODE_EXPONENT)(e_sat) | _CC_ENCODE_FIELD(T, EXP_NONZERO_TOP) |
           _CC_ENCODE_FIELD(B, EXP_NONZERO_BOTTOM);
}

// Sanity-check NULL and root_cap_mem encodings match CHERIoT Sail.
_CC_STATIC_ASSERT_SAME(CC64CHERIOT_MEM_XOR_MASK, UINT32_C(0));
_CC_STATIC_ASSERT_SAME(CC64CHERIOT_NULL_PESBT, UINT32_C(0));
_CC_STATIC_ASSERT_SAME(CC64CHERIOT_RESET_PESBT, UINT32_C(0x7e3e0000));

#undef _CC_CUSTOM_COMPUTE_EBT
#undef CC_IS_CHERIOT
#undef CC_FORMAT_LOWER
#undef CC_FORMAT_UPPER

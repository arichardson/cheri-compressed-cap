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

#include "contrib/sail.h"

#define SAIL_COMPRESSION_GENERATED_C_FILE "contrib/sail_compression_64cheriot.c"
#define SAIL_WRAPPER_CC_FORMAT_LOWER 64cheriot
#define SAIL_WRAPPER_CC_FORMAT_UPPER 64CHERIOT
#define SAIL_INFINITE_CAP zroot_cap_mem

#include "sail_wrapper_common.c"

static inline void set_top_base_from_sail(const struct zCapability* sail, _cc_cap_t* c) {
    struct ztuple_z8z5bv32zCz0z5bv33z9 base_top = sailgen_getCapBoundsBits(*sail);
    c->cr_base = (uint32_t)base_top.ztup0;
    c->_cr_top = base_top.ztup1;
    c->cr_bounds_valid = true;
}

static _cc_addr_t _compress_sailcap_raw(struct zCapability sailcap) {
    return (uint32_t)(sailgen_capToBits(sailcap) >> 32);
}

static struct zCapability cap_t_to_sail_cap(const _cc_cap_t* c) {
    sail_cap_bits bits;
    pesbt_and_addr_to_sail_cap_bits(&bits, c->cr_pesbt, c->_cr_cursor);
    return sailgen_capBitsToCapability(c->cr_tag, bits);
}

static _cc_cap_t sail_cap_to_cap_t(const struct zCapability* sail) {
    _cc_cap_t c;
    memset(&c, 0, sizeof(c));
    c._cr_cursor = (uint32_t)sail->zaddress;
    set_top_base_from_sail(sail, &c);
    c.cr_tag = sail->ztag;
    c.cr_exp = (uint8_t)sail->zE;
    c.cr_pesbt = _compress_sailcap_raw(*sail);
    return c;
}

static struct zCapability _sail_decode(_cc_addr_t pesbt, _cc_addr_t cursor, bool tag) {
    sail_cap_bits sail_all_bits;
    pesbt_and_addr_to_sail_cap_bits(&sail_all_bits, pesbt, cursor);
    return sailgen_capBitsToCapability(tag, sail_all_bits);
}

/* Exported API */
_cc_bounds_bits _cc_sail(extract_bounds_bits)(_cc_addr_t pesbt) {
    _cc_bounds_bits result;
    struct zCapability sail_result = _sail_decode(pesbt, 0, false);
    result.E = (uint8_t)sail_result.zE;
    result.B = (uint16_t)sail_result.zB;
    result.T = (uint16_t)sail_result.zT;
    result.IE = true;
    return result;
}

_cc_addr_t _cc_sail(representable_mask)(_cc_addr_t len) { return sailgen_getRepresentableAlignmentMask(len); }
_cc_addr_t _cc_sail(representable_length)(_cc_addr_t len) { return sailgen_getRepresentableLength(len); }

bool _cc_sail(precise_is_representable)(const _cc_cap_t* cap, _cc_addr_t new_addr) {
    return sailgen_setCapAddr(cap_t_to_sail_cap(cap), new_addr).ztup0;
}

bool _cc_sail(fast_is_representable)(const _cc_cap_t* cap, _cc_addr_t new_addr) {
    return _cc_sail(precise_is_representable)(cap, new_addr);
}

_cc_cap_t _cc_sail(decode_mem)(_cc_addr_t pesbt, _cc_addr_t cursor, bool tag) {
    struct zCapability sail_result = _sail_decode(pesbt, cursor, tag);
    return sail_cap_to_cap_t(&sail_result);
}

_cc_addr_t _cc_sail(compress_mem)(const _cc_cap_t* csp) { return _compress_sailcap_raw(cap_t_to_sail_cap(csp)); }

// No difference between in-register and in-memory format.
_cc_cap_t _cc_sail(decode_raw)(_cc_addr_t pesbt, _cc_addr_t cursor, bool tag) {
    return _cc_sail(decode_mem)(pesbt, cursor, tag);
}

_cc_addr_t _cc_sail(compress_raw)(const _cc_cap_t* csp) { return _cc_sail(compress_mem)(csp); }

// Extra CHERIoT helpers for tests.
_cc_addr_t sail_get_perms_64cheriot(const _cc_cap_t* cap) {
    return (_cc_addr_t)sailgen_getCapPerms(cap_t_to_sail_cap(cap));
}

_cc_cap_t sail_set_perms_64cheriot(const _cc_cap_t* cap, _cc_addr_t perms) {
    struct zCapability updated = sailgen_setCapPerms(cap_t_to_sail_cap(cap), perms);
    return sail_cap_to_cap_t(&updated);
}

_cc_cap_t sail_root_cap_exe_64cheriot(void) { return sail_cap_to_cap_t(&zroot_cap_exe); }
_cc_cap_t sail_root_cap_seal_64cheriot(void) { return sail_cap_to_cap_t(&zroot_cap_seal); }

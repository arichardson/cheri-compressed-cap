#include "simple_test_common.cpp"

extern "C" {
cc64cheriot_addr_t sail_get_perms_64cheriot(const cc64cheriot_cap_t* cap);
cc64cheriot_cap_t sail_set_perms_64cheriot(const cc64cheriot_cap_t* cap, cc64cheriot_addr_t perms);
cc64cheriot_cap_t sail_root_cap_exe_64cheriot(void);
cc64cheriot_cap_t sail_root_cap_seal_64cheriot(void);
}

TEST_CASE("CHERIoT root capabilities match Sail", "[cheriot][sail]") {
    const cc64cheriot_cap_t mem = cc64cheriot_make_root_cap_mem(0, 0, CC64CHERIOT_MAX_TOP);
    const cc64cheriot_cap_t sail_mem = TestAPI64cheriot::sail_reset_capability();
    CHECK(mem == sail_mem);
    CHECK(mem.cr_pesbt == UINT32_C(0x7e3e0000));
    CHECK(sail_get_perms_64cheriot(&mem) == mem.all_permissions());

    const cc64cheriot_cap_t exe = cc64cheriot_make_root_cap_exe(0, 0, CC64CHERIOT_MAX_TOP);
    const cc64cheriot_cap_t sail_exe = sail_root_cap_exe_64cheriot();
    CHECK(exe == sail_exe);
    CHECK(exe.has_permissions(CC64CHERIOT_PERM_EXECUTE | CC64CHERIOT_PERM_ACCESS_SYS_REGS | CC64CHERIOT_PERM_LOAD |
                              CC64CHERIOT_PERM_LOAD_STORE_CAP | CC64CHERIOT_PERM_LOAD_MUTABLE |
                              CC64CHERIOT_PERM_LOAD_GLOBAL | CC64CHERIOT_PERM_GLOBAL));
    CHECK(!exe.has_permissions(CC64CHERIOT_PERM_STORE));
    CHECK(sail_get_perms_64cheriot(&exe) == exe.all_permissions());

    const cc64cheriot_cap_t seal = cc64cheriot_make_root_cap_seal(0, 0, CC64CHERIOT_MAX_TOP);
    const cc64cheriot_cap_t sail_seal = sail_root_cap_seal_64cheriot();
    CHECK(seal == sail_seal);
    CHECK(seal.has_permissions(CC64CHERIOT_PERM_GLOBAL | CC64CHERIOT_PERM_USER0 | CC64CHERIOT_PERM_SEAL |
                               CC64CHERIOT_PERM_UNSEAL));
    CHECK(!seal.has_permissions(CC64CHERIOT_PERM_LOAD));
    CHECK(sail_get_perms_64cheriot(&seal) == seal.all_permissions());
}

TEST_CASE("CHERIoT all cperms encodings match Sail", "[cheriot][perms][sail]") {
    for (uint32_t cperms = 0; cperms < 64; cperms++) {
        uint32_t pesbt = _CC_ENCODE_FIELD(cperms, CPERMS) | CC64CHERIOT_RESET_EBT;
        cc64cheriot_cap_t cap = TestAPI64cheriot::decompress_raw(pesbt, 0, false);
        cc64cheriot_cap_t sail_cap = TestAPI64cheriot::sail_decode_raw(pesbt, 0, false);
        CAPTURE(cperms);
        CHECK(cap == sail_cap);
        CHECK(cap.all_permissions() == sail_get_perms_64cheriot(&cap));

        // Round-trip the decoded architectural permissions through set_permissions.
        cc64cheriot_cap_t roundtrip = cc64cheriot_make_root_cap_mem(0, 0, CC64CHERIOT_MAX_TOP);
        CHECK(cc64cheriot_set_permissions(&roundtrip, cap.all_permissions()));
        CHECK(roundtrip.all_permissions() == cap.all_permissions());
        cc64cheriot_cap_t sail_roundtrip = sail_set_perms_64cheriot(&sail_cap, sail_get_perms_64cheriot(&sail_cap));
        CHECK(sail_get_perms_64cheriot(&sail_roundtrip) == roundtrip.all_permissions());
    }
}

TEST_CASE("CHERIoT permission transitions match Sail", "[cheriot][perms][sail]") {
    const cc64cheriot_addr_t cases[] = {
        0,
        CC64CHERIOT_PERM_GLOBAL,
        CC64CHERIOT_PERM_LOAD,
        CC64CHERIOT_PERM_STORE,
        CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_STORE,
        CC64CHERIOT_PERM_STORE | CC64CHERIOT_PERM_LOAD_STORE_CAP,
        CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP,
        CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP | CC64CHERIOT_PERM_LOAD_MUTABLE |
            CC64CHERIOT_PERM_LOAD_GLOBAL,
        CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP | CC64CHERIOT_PERM_STORE | CC64CHERIOT_PERM_STORE_LOCAL,
        CC64CHERIOT_PERM_EXECUTE | CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP,
        CC64CHERIOT_PERM_EXECUTE | CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP |
            CC64CHERIOT_PERM_ACCESS_SYS_REGS,
        CC64CHERIOT_PERM_USER0 | CC64CHERIOT_PERM_SEAL | CC64CHERIOT_PERM_UNSEAL,
        // Unrepresentable combinations (e.g. X+W or R+S) drop to an encodable subset matching Sail.
        CC64CHERIOT_PERM_EXECUTE | CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_LOAD_STORE_CAP | CC64CHERIOT_PERM_STORE,
        CC64CHERIOT_PERM_LOAD | CC64CHERIOT_PERM_SEAL,
        CC64CHERIOT_PERM_LOAD_STORE_CAP,
    };
    const cc64cheriot_cap_t base = cc64cheriot_make_root_cap_mem(0, 0, CC64CHERIOT_MAX_TOP);
    for (cc64cheriot_addr_t req : cases) {
        CAPTURE(req);
        cc64cheriot_cap_t cap = base;
        bool exact = cc64cheriot_set_permissions(&cap, req);
        cc64cheriot_cap_t sail_cap = sail_set_perms_64cheriot(&base, req);
        CHECK(cap == sail_cap);
        CHECK(exact == (cap.all_permissions() == req));
        CHECK(cap.all_permissions() == sail_get_perms_64cheriot(&sail_cap));
    }
}

TEST_CASE("CHERIoT executable vs non-executable otype decoding", "[cheriot][otype]") {
    const cc64cheriot_cap_t exe_root = cc64cheriot_make_root_cap_exe(0, 0, CC64CHERIOT_MAX_TOP);
    const cc64cheriot_cap_t mem_root = cc64cheriot_make_root_cap_mem(0, 0, CC64CHERIOT_MAX_TOP);
    const cc64cheriot_cap_t seal_root = cc64cheriot_make_root_cap_seal(0, 0, CC64CHERIOT_MAX_TOP);

    for (uint32_t cotype = 0; cotype < 8; cotype++) {
        CAPTURE(cotype);
        cc64cheriot_cap_t exe = exe_root;
        cc64cheriot_update_otype(&exe, cotype);
        CHECK(exe.type() == cotype);
        CHECK(exe.is_sealed() == (cotype != 0));

        cc64cheriot_cap_t mem = mem_root;
        cc64cheriot_update_otype(&mem, cotype);
        CHECK(mem.type() == (cotype == 0 ? 0u : cotype + 8u));
        CHECK(mem.is_sealed() == (cotype != 0));

        cc64cheriot_cap_t seal = seal_root;
        cc64cheriot_update_otype(&seal, cotype);
        CHECK(seal.type() == (cotype == 0 ? 0u : cotype + 8u));
        CHECK(seal.is_sealed() == (cotype != 0));
    }

    CHECK(CC64CHERIOT_OTYPE_SENTRY == 1u);
    CHECK(CC64CHERIOT_OTYPE_SENTRY_ID == 2u);
    CHECK(CC64CHERIOT_OTYPE_SENTRY_IE == 3u);
    CHECK(CC64CHERIOT_OTYPE_SENTRY_BID == 4u);
    CHECK(CC64CHERIOT_OTYPE_SENTRY_BIE == 5u);
}

TEST_CASE("CHERIoT band-gap exponent alignment and representable length match Sail", "[cheriot][bounds][sail]") {
    const uint32_t lengths[] = {
        0,        1,        0x1ff,     0x200,     0x201,     0x3ff,      0x400,
        0x401,    0x1fff,   0x2000,    0x3fffff,  0x400000,  0x7fffff,   0x800000,
        0x800001, 0xffffff, 0x1000000, 0x1000001, 0x8000000, 0xfffffffe, 0xffffffff,
    };
    for (uint32_t len : lengths) {
        CAPTURE(len);
        CHECK(TestAPI64cheriot::representable_mask(len) == TestAPI64cheriot::sail_representable_mask(len));
        CHECK(TestAPI64cheriot::representable_length(len) == TestAPI64cheriot::sail_representable_length(len));
    }

    // Check band-gap transition directly with setbounds: 0x7fc000 uses E=14, 0x7fc001 jumps to E=24.
    cc64cheriot_cap_t c_below = cc64cheriot_make_root_cap_mem(0, 0, CC64CHERIOT_MAX_TOP);
    cc64cheriot_cap_t sail_below = c_below;
    CHECK(TestAPI64cheriot::setbounds(&c_below, 0x7fc000) == TestAPI64cheriot::sail_setbounds(&sail_below, 0x7fc000));
    CHECK(c_below == sail_below);
    CHECK(c_below.cr_exp == 14);

    cc64cheriot_cap_t c_gap = cc64cheriot_make_root_cap_mem(0, 0, CC64CHERIOT_MAX_TOP);
    cc64cheriot_cap_t sail_gap = c_gap;
    CHECK(TestAPI64cheriot::setbounds(&c_gap, 0x7fc001) == TestAPI64cheriot::sail_setbounds(&sail_gap, 0x7fc001));
    CHECK(c_gap == sail_gap);
    CHECK(c_gap.cr_exp == 24);
}

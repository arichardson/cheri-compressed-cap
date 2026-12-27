#include "sail.h"
#include "sail_config.h"
#include "rts.h"
#include "elf.h"
#ifdef __cplusplus
extern "C" {
#endif
void (*sail_rts_set_coverage_file)(const char *) = NULL;
#include "sail_compression_64cheriot.h"

static bool EQUAL(zwrite_kind)(enum zwrite_kind op1, enum zwrite_kind op2) {
  return op1 == op2;
}

static enum zwrite_kind UNDEFINED(zwrite_kind)(unit u) { return zWrite_plain; }

static bool EQUAL(ztrans_kind)(enum ztrans_kind op1, enum ztrans_kind op2) {
  return op1 == op2;
}

static enum ztrans_kind UNDEFINED(ztrans_kind)(unit u) { return zTransaction_start; }

static bool EQUAL(zread_kind)(enum zread_kind op1, enum zread_kind op2) {
  return op1 == op2;
}

static enum zread_kind UNDEFINED(zread_kind)(unit u) { return zRead_plain; }

static void CREATE(zexception)(struct zexception *op) {
  op->kind = Kind_z__dummy_exnz3;
}

static void RECREATE(zexception)(struct zexception *op) {

}

static void KILL(zexception)(struct zexception *op) {

}

static void COPY(zexception)(struct zexception *rop, struct zexception op) {
  ;
  rop->kind = op.kind;
  switch (op.kind) {
  case Kind_z__dummy_exnz3: {
    rop->variants.z__dummy_exnz3 = op.variants.z__dummy_exnz3;
    break;
  }
  }
}

static bool EQUAL(zexception)(struct zexception op1, struct zexception op2) {
  if (op1.kind != op2.kind) {
    return false;
  }
  switch (op1.kind) {
  case Kind_z__dummy_exnz3: {
    return EQUAL(unit)(op1.variants.z__dummy_exnz3, op2.variants.z__dummy_exnz3);
    break;
  }
  }
  return false;
}

static void sailgen___dummy_exnz3(struct zexception *rop, unit op) {

  rop->kind = Kind_z__dummy_exnz3;
  rop->variants.z__dummy_exnz3 = op;
}

static bool EQUAL(zcache_op_kind)(enum zcache_op_kind op1, enum zcache_op_kind op2) {
  return op1 == op2;
}

static enum zcache_op_kind UNDEFINED(zcache_op_kind)(unit u) { return zCache_op_D_IVAC; }

static bool EQUAL(za64_barrier_type)(enum za64_barrier_type op1, enum za64_barrier_type op2) {
  return op1 == op2;
}

static enum za64_barrier_type UNDEFINED(za64_barrier_type)(unit u) { return zA64_barrier_all; }

static bool EQUAL(za64_barrier_domain)(enum za64_barrier_domain op1, enum za64_barrier_domain op2) {
  return op1 == op2;
}

static enum za64_barrier_domain UNDEFINED(za64_barrier_domain)(unit u) { return zA64_FullShare; }

static void COPY(zEncCapability)(struct zEncCapability *rop, const struct zEncCapability op) {
  rop->zB = op.zB;
  rop->zT = op.zT;
  rop->zaddress = op.zaddress;
  rop->zcE = op.zcE;
  rop->zcotype = op.zcotype;
  rop->zcperms = op.zcperms;
  rop->zreserved = op.zreserved;
}

static bool EQUAL(zEncCapability)(struct zEncCapability op1, struct zEncCapability op2) {
  return EQUAL(fbits)(op1.zB, op2.zB) && EQUAL(fbits)(op1.zT, op2.zT) && EQUAL(fbits)(op1.zaddress, op2.zaddress) && EQUAL(fbits)(op1.zcE, op2.zcE) && EQUAL(fbits)(op1.zcotype, op2.zcotype) && EQUAL(fbits)(op1.zcperms, op2.zcperms) && EQUAL(fbits)(op1.zreserved, op2.zreserved);
}

static bool EQUAL(zClearRegSet)(enum zClearRegSet op1, enum zClearRegSet op2) {
  return op1 == op2;
}

static enum zClearRegSet UNDEFINED(zClearRegSet)(unit u) { return zGPRegs; }

static void COPY(zCapability)(struct zCapability *rop, const struct zCapability op) {
  rop->zB = op.zB;
  rop->zE = op.zE;
  rop->zT = op.zT;
  rop->zaccess_system_regs = op.zaccess_system_regs;
  rop->zaddress = op.zaddress;
  rop->zglobal = op.zglobal;
  rop->zotype = op.zotype;
  rop->zperm_user0 = op.zperm_user0;
  rop->zpermit_execute = op.zpermit_execute;
  rop->zpermit_load = op.zpermit_load;
  rop->zpermit_load_global = op.zpermit_load_global;
  rop->zpermit_load_mutable = op.zpermit_load_mutable;
  rop->zpermit_load_store_cap = op.zpermit_load_store_cap;
  rop->zpermit_seal = op.zpermit_seal;
  rop->zpermit_store = op.zpermit_store;
  rop->zpermit_store_local_cap = op.zpermit_store_local_cap;
  rop->zpermit_unseal = op.zpermit_unseal;
  rop->zreserved = op.zreserved;
  rop->ztag = op.ztag;
}

static bool EQUAL(zCapability)(struct zCapability op1, struct zCapability op2) {
  return EQUAL(fbits)(op1.zB, op2.zB) && EQUAL(fbits)(op1.zE, op2.zE) && EQUAL(fbits)(op1.zT, op2.zT) && EQUAL(bool)(op1.zaccess_system_regs, op2.zaccess_system_regs) && EQUAL(fbits)(op1.zaddress, op2.zaddress) && EQUAL(bool)(op1.zglobal, op2.zglobal) && EQUAL(fbits)(op1.zotype, op2.zotype) && EQUAL(bool)(op1.zperm_user0, op2.zperm_user0) && EQUAL(bool)(op1.zpermit_execute, op2.zpermit_execute) && EQUAL(bool)(op1.zpermit_load, op2.zpermit_load) && EQUAL(bool)(op1.zpermit_load_global, op2.zpermit_load_global) && EQUAL(bool)(op1.zpermit_load_mutable, op2.zpermit_load_mutable) && EQUAL(bool)(op1.zpermit_load_store_cap, op2.zpermit_load_store_cap) && EQUAL(bool)(op1.zpermit_seal, op2.zpermit_seal) && EQUAL(bool)(op1.zpermit_store, op2.zpermit_store) && EQUAL(bool)(op1.zpermit_store_local_cap, op2.zpermit_store_local_cap) && EQUAL(bool)(op1.zpermit_unseal, op2.zpermit_unseal) && EQUAL(fbits)(op1.zreserved, op2.zreserved) && EQUAL(bool)(op1.ztag, op2.ztag);
}

static bool EQUAL(zCapEx)(enum zCapEx op1, enum zCapEx op2) {
  return op1 == op2;
}

static enum zCapEx UNDEFINED(zCapEx)(unit u) { return zCapEx_None; }

static bool EQUAL(zCPtrCmpOp)(enum zCPtrCmpOp op1, enum zCPtrCmpOp op2) {
  return op1 == op2;
}

static enum zCPtrCmpOp UNDEFINED(zCPtrCmpOp)(unit u) { return zCEQ; }

static bool EQUAL(zAccess_variety)(enum zAccess_variety op1, enum zAccess_variety op2) {
  return op1 == op2;
}

static enum zAccess_variety UNDEFINED(zAccess_variety)(unit u) { return zAV_plain; }

static bool EQUAL(zAccess_strength)(enum zAccess_strength op1, enum zAccess_strength op2) {
  return op1 == op2;
}

static enum zAccess_strength UNDEFINED(zAccess_strength)(unit u) { return zAS_normal; }

static void COPY(ztuple_z8z5bv32zCz0z5bv33z9)(struct ztuple_z8z5bv32zCz0z5bv33z9 *rop, const struct ztuple_z8z5bv32zCz0z5bv33z9 op) {
  rop->ztup0 = op.ztup0;
  rop->ztup1 = op.ztup1;
}

static bool EQUAL(ztuple_z8z5bv32zCz0z5bv33z9)(struct ztuple_z8z5bv32zCz0z5bv33z9 op1, struct ztuple_z8z5bv32zCz0z5bv33z9 op2) {
  return EQUAL(fbits)(op1.ztup0, op2.ztup0) && EQUAL(fbits)(op1.ztup1, op2.ztup1);
}

static void COPY(ztuple_z8z5i64zCz0z5i64z9)(struct ztuple_z8z5i64zCz0z5i64z9 *rop, const struct ztuple_z8z5i64zCz0z5i64z9 op) {
  rop->ztup0 = op.ztup0;
  rop->ztup1 = op.ztup1;
}

static bool EQUAL(ztuple_z8z5i64zCz0z5i64z9)(struct ztuple_z8z5i64zCz0z5i64z9 op1, struct ztuple_z8z5i64zCz0z5i64z9 op2) {
  return EQUAL(mach_int)(op1.ztup0, op2.ztup0) && EQUAL(mach_int)(op1.ztup1, op2.ztup1);
}

static void COPY(ztuple_z8z5boolzCz0z5structz0zzCapabilityz9)(struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 *rop, const struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 op) {
  rop->ztup0 = op.ztup0;
  rop->ztup1 = op.ztup1;
}

static bool EQUAL(ztuple_z8z5boolzCz0z5structz0zzCapabilityz9)(struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 op1, struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 op2) {
  return EQUAL(bool)(op1.ztup0, op2.ztup0) && EQUAL(zCapability)(op1.ztup1, op2.ztup1);
}

struct zexception *current_exception = NULL;

bool have_exception = false;

sail_string *throw_location = NULL;

bool z__monomorphizze_reads;


bool z__monomorphizze_writes;


int64_t zotype_unsealed;


int64_t zotype_sentry;


int64_t zotype_sentry_id;


int64_t zotype_sentry_ie;


int64_t zotype_sentry_bid;


int64_t zotype_sentry_bie;


uint64_t zPCC_IDX;


uint64_t zDDC_IDX;


uint64_t zCGP_IDX;


int64_t zcap_sizze;


int64_t zlog2_cap_sizze;


int64_t zcap_otype_width;


int64_t zcap_mantissa_width;


int64_t zcap_E_width;


int64_t zcap_addr_width;


int64_t zcap_len_width;


int64_t zlog2_revocation_granule_sizze;


int64_t zcap_max_addr;


int64_t zcap_max_otype;


int64_t zcap_perms_width;


int64_t zcap_max_E;


uint64_t zcap_max_E_bits;


uint64_t zcap_reset_T;


struct zCapability znull_cap;


struct zCapability zmax_bounds_cap;


struct zCapability zroot_cap_exe;


struct zCapability zroot_cap_mem;


struct zCapability zroot_cap_seal;


uint64_t znull_cap_bits;


// register zTestCap
struct zCapability zTestCap;

// register zTestAddr
uint64_t zTestAddr;

static const size_t SAIL_TEST_COUNT = 0;
static unit (*const SAIL_TESTS[1])(unit) = {
  NULL
};
static const char* const SAIL_TEST_NAMES[1] = {
  NULL
};

bool sailgen_neq_int(sail_int zx, sail_int zy)
{
  bool z8zE0;
  bool z2zE276;
  z2zE276 = eq_int(zx, zy);
  z8zE0 = not(z2zE276);
end_function_171: ;
  return z8zE0;
end_block_exception_172: ;

  return false;
}

lbits zghz30;

void startup_sailgen_sail_ones(void)
{    CREATE(lbits)(&zghz30);
}

void sailgen_sail_ones(lbits *z8zE1, sail_int zn)
{
  RECREATE(lbits)(&zghz30);
  zeros(&zghz30, zn);
  not_bits((*(&z8zE1)), zghz30);
end_function_169: ;
  goto end_function_179;
end_block_exception_170: ;
  goto end_function_179;
end_function_179: ;
}



void finish_sailgen_sail_ones(void)
{    KILL(lbits)(&zghz30);
}

bool sailgen_not(bool zb)
{
  bool z8zE2;
  z8zE2 = not(zb);
end_function_167: ;
  return z8zE2;
end_block_exception_168: ;

  return false;
}

void sailgen_zzero_extend(lbits *z8zE3, sail_int zm, lbits zv)
{
  zero_extend((*(&z8zE3)), zv, zm);
end_function_165: ;
  goto end_function_178;
end_block_exception_166: ;
  goto end_function_178;
end_function_178: ;
}

void sailgen_zzeros_implicit(lbits *z8zE4, sail_int zn)
{
  zeros((*(&z8zE4)), zn);
end_function_163: ;
  goto end_function_177;
end_block_exception_164: ;
  goto end_function_177;
end_function_177: ;
}

void sailgen_ones(lbits *z8zE5, sail_int zn)
{
  sailgen_sail_ones((*(&z8zE5)), zn);
end_function_161: ;
  goto end_function_176;
end_block_exception_162: ;
  goto end_function_176;
end_function_176: ;
}

uint64_t sailgen_bool_to_bit(bool zx)
{
  uint64_t z8zE6;
  if (zx) {  z8zE6 = UINT64_C(0b1);  } else {  z8zE6 = UINT64_C(0b0);  }
end_function_159: ;
  return z8zE6;
end_block_exception_160: ;

  return UINT64_C(0);
}

bool sailgen_bit_to_bool(uint64_t zb)
{
  bool z8zE7;
  bool z3zE138;
  {
    uint64_t zp0z3;
    zp0z3 = zb;
    bool z3zE140;
    z3zE140 = (zp0z3 == UINT64_C(0b1));
    if (!(z3zE140)) {  goto case_156;  }
    z3zE138 = true;
    goto finish_match_154;
  }
case_156: ;
  {
    z3zE138 = false;
    goto finish_match_154;
  }
case_155: ;
finish_match_154: ;
  z8zE7 = z3zE138;
end_function_157: ;
  return z8zE7;
end_block_exception_158: ;

  return false;
}

sail_int zghz31;

void startup_sailgen_to_bits(void)
{    CREATE(sail_int)(&zghz31);
}

void sailgen_to_bits(lbits *z8zE8, sail_int zl, sail_int zn)
{
  {
    RECREATE(sail_int)(&zghz31);
    CONVERT_OF(sail_int, mach_int)(&zghz31, INT64_C(0));
    get_slice_int((*(&z8zE8)), zl, zn, zghz31);
  }
end_function_152: ;
  goto end_function_175;
end_block_exception_153: ;
  goto end_function_175;
end_function_175: ;
}



void finish_sailgen_to_bits(void)
{    KILL(sail_int)(&zghz31);
}

sail_int zghz32;
sail_int zghz33;

void startup_sailgen_z8operatorz0zI_uz9(void)
{
  CREATE(sail_int)(&zghz32);
  CREATE(sail_int)(&zghz33);
}

bool sailgen_z8operatorz0zI_uz9(lbits zx, lbits zy)
{
  bool z8zE9;
  RECREATE(sail_int)(&zghz32);
  sail_unsigned(&zghz32, zx);
  RECREATE(sail_int)(&zghz33);
  sail_unsigned(&zghz33, zy);
  z8zE9 = lt(zghz32, zghz33);
end_function_150: ;
  return z8zE9;
end_block_exception_151: ;

  return false;
}



void finish_sailgen_z8operatorz0zI_uz9(void)
{
  KILL(sail_int)(&zghz33);
  KILL(sail_int)(&zghz32);
}

void create_letbind_0(void) {

  bool z3zE0;
  z3zE0 = false;
  z__monomorphizze_reads = z3zE0;
let_end_10: ;
}
void kill_letbind_0(void) {
}

void create_letbind_1(void) {

  bool z3zE1;
  z3zE1 = false;
  z__monomorphizze_writes = z3zE1;
let_end_11: ;
}
void kill_letbind_1(void) {
}

sail_int zghz34;
sail_int zghz35;

void startup_sailgen_MAX(void)
{
  CREATE(sail_int)(&zghz34);
  CREATE(sail_int)(&zghz35);
}

void sailgen_MAX(sail_int *z8zE10, sail_int zn)
{
  RECREATE(sail_int)(&zghz34);
  pow2(&zghz34, zn);
  {
    RECREATE(sail_int)(&zghz35);
    CONVERT_OF(sail_int, mach_int)(&zghz35, INT64_C(1));
    sub_int((*(&z8zE10)), zghz34, zghz35);
  }
end_function_148: ;
  goto end_function_174;
end_block_exception_149: ;
  goto end_function_174;
end_function_174: ;
}



void finish_sailgen_MAX(void)
{
  KILL(sail_int)(&zghz35);
  KILL(sail_int)(&zghz34);
}

void create_letbind_2(void) {

  int64_t z3zE2;
  z3zE2 = INT64_C(0);
  zotype_unsealed = z3zE2;
let_end_13: ;
}
void kill_letbind_2(void) {
}

void create_letbind_3(void) {

  int64_t z3zE3;
  z3zE3 = INT64_C(1);
  zotype_sentry = z3zE3;
let_end_14: ;
}
void kill_letbind_3(void) {
}

void create_letbind_4(void) {

  int64_t z3zE4;
  z3zE4 = INT64_C(2);
  zotype_sentry_id = z3zE4;
let_end_15: ;
}
void kill_letbind_4(void) {
}

void create_letbind_5(void) {

  int64_t z3zE5;
  z3zE5 = INT64_C(3);
  zotype_sentry_ie = z3zE5;
let_end_16: ;
}
void kill_letbind_5(void) {
}

void create_letbind_6(void) {

  int64_t z3zE6;
  z3zE6 = INT64_C(4);
  zotype_sentry_bid = z3zE6;
let_end_17: ;
}
void kill_letbind_6(void) {
}

void create_letbind_7(void) {

  int64_t z3zE7;
  z3zE7 = INT64_C(5);
  zotype_sentry_bie = z3zE7;
let_end_18: ;
}
void kill_letbind_7(void) {
}

void create_letbind_8(void) {

  uint64_t z3zE8;
  z3zE8 = UINT64_C(0b100000);
  zPCC_IDX = z3zE8;
let_end_19: ;
}
void kill_letbind_8(void) {
}

void create_letbind_9(void) {

  uint64_t z3zE9;
  z3zE9 = UINT64_C(0b100001);
  zDDC_IDX = z3zE9;
let_end_20: ;
}
void kill_letbind_9(void) {
}

void create_letbind_10(void) {

  uint64_t z3zE10;
  z3zE10 = UINT64_C(0b00011);
  zCGP_IDX = z3zE10;
let_end_21: ;
}
void kill_letbind_10(void) {
}

void create_letbind_11(void) {

  int64_t z3zE11;
  z3zE11 = INT64_C(8);
  zcap_sizze = z3zE11;
let_end_22: ;
}
void kill_letbind_11(void) {
}

void create_letbind_12(void) {

  int64_t z3zE12;
  z3zE12 = INT64_C(3);
  zlog2_cap_sizze = z3zE12;
let_end_23: ;
}
void kill_letbind_12(void) {
}

void create_letbind_13(void) {

  int64_t z3zE13;
  z3zE13 = INT64_C(4);
  zcap_otype_width = z3zE13;
let_end_24: ;
}
void kill_letbind_13(void) {
}

void create_letbind_14(void) {

  int64_t z3zE14;
  z3zE14 = INT64_C(9);
  zcap_mantissa_width = z3zE14;
let_end_25: ;
}
void kill_letbind_14(void) {
}

void create_letbind_15(void) {

  int64_t z3zE15;
  z3zE15 = INT64_C(5);
  zcap_E_width = z3zE15;
let_end_26: ;
}
void kill_letbind_15(void) {
}

void create_letbind_16(void) {

  int64_t z3zE16;
  z3zE16 = INT64_C(32);
  zcap_addr_width = z3zE16;
let_end_27: ;
}
void kill_letbind_16(void) {
}

void create_letbind_17(void) {

  int64_t z3zE17;
  z3zE17 = INT64_C(33);
  zcap_len_width = z3zE17;
let_end_28: ;
}
void kill_letbind_17(void) {
}

void create_letbind_18(void) {

  int64_t z3zE18;
  z3zE18 = INT64_C(3);
  zlog2_revocation_granule_sizze = z3zE18;
let_end_29: ;
}
void kill_letbind_18(void) {
}

struct zEncCapability zghz36;
struct zEncCapability zghz37;

void startup_sailgen_capBitsToEncCapability(void)
{


}

struct zEncCapability sailgen_capBitsToEncCapability(uint64_t zc)
{
  struct zEncCapability zghz36;
  uint64_t z2zE265;
  z2zE265 = (safe_rshift(UINT64_MAX, 64 - 1) & (zc >> INT64_C(63)));
  uint64_t z2zE266;
  z2zE266 = (safe_rshift(UINT64_MAX, 64 - 6) & (zc >> INT64_C(57)));
  uint64_t z2zE267;
  z2zE267 = (safe_rshift(UINT64_MAX, 64 - 3) & (zc >> INT64_C(54)));
  uint64_t z2zE268;
  z2zE268 = (safe_rshift(UINT64_MAX, 64 - 4) & (zc >> INT64_C(50)));
  uint64_t z2zE269;
  z2zE269 = (safe_rshift(UINT64_MAX, 64 - 9) & (zc >> INT64_C(41)));
  uint64_t z2zE270;
  z2zE270 = (safe_rshift(UINT64_MAX, 64 - 9) & (zc >> INT64_C(32)));
  uint64_t z2zE271;
  z2zE271 = (safe_rshift(UINT64_MAX, 64 - 32) & (zc >> INT64_C(0)));
  struct zEncCapability zghz37;
  zghz37.zB = z2zE270;
  zghz37.zT = z2zE269;
  zghz37.zaddress = z2zE271;
  zghz37.zcE = z2zE268;
  zghz37.zcotype = z2zE267;
  zghz37.zcperms = z2zE266;
  zghz37.zreserved = z2zE265;
  zghz36 = zghz37;
end_function_146: ;
  return zghz36;
end_block_exception_147: ;
  struct zEncCapability z8zE36 = { .zB = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaddress = UINT64_C(0xdeadc0de), .zcE = UINT64_C(0xdeadc0de), .zcotype = UINT64_C(0xdeadc0de), .zcperms = UINT64_C(0xdeadc0de), .zreserved = UINT64_C(0) };
  return z8zE36;
}



void finish_sailgen_capBitsToEncCapability(void)
{
}

uint64_t sailgen_encCapToBits(struct zEncCapability zcap)
{
  uint64_t z8zE12;
  uint64_t z2zE263;
  z2zE263 = zcap.zreserved;
  uint64_t z2zE264;
  {
    uint64_t z2zE261;
    z2zE261 = zcap.zcperms;
    uint64_t z2zE262;
    {
      uint64_t z2zE259;
      z2zE259 = zcap.zcotype;
      uint64_t z2zE260;
      {
        uint64_t z2zE257;
        z2zE257 = zcap.zcE;
        uint64_t z2zE258;
        {
          uint64_t z2zE255;
          z2zE255 = zcap.zT;
          uint64_t z2zE256;
          {
            uint64_t z2zE253;
            z2zE253 = zcap.zB;
            uint64_t z2zE254;
            z2zE254 = zcap.zaddress;
            z2zE256 = (z2zE253 << 32) | z2zE254;
          }
          z2zE258 = (z2zE255 << 41) | z2zE256;
        }
        z2zE260 = (z2zE257 << 50) | z2zE258;
      }
      z2zE262 = (z2zE259 << 54) | z2zE260;
    }
    z2zE264 = (z2zE261 << 57) | z2zE262;
  }
  z8zE12 = (z2zE263 << 63) | z2zE264;
end_function_144: ;
  return z8zE12;
end_block_exception_145: ;

  return UINT64_C(0xdeadc0de);
}

void create_letbind_19(void) {

  int64_t z3zE19;
  {
    sail_int z3zE143;
    CREATE(sail_int)(&z3zE143);
    CONVERT_OF(sail_int, mach_int)(&z3zE143, zcap_addr_width);
    sail_int z3zE144;
    CREATE(sail_int)(&z3zE144);
    sailgen_MAX(&z3zE144, z3zE143);
    z3zE19 = CONVERT_OF(mach_int, sail_int)(z3zE144);
    KILL(sail_int)(&z3zE144);
    KILL(sail_int)(&z3zE143);
  }
  zcap_max_addr = z3zE19;
let_end_32: ;
}
void kill_letbind_19(void) {
}

void create_letbind_20(void) {

  int64_t z3zE20;
  {
    sail_int z3zE145;
    CREATE(sail_int)(&z3zE145);
    CONVERT_OF(sail_int, mach_int)(&z3zE145, zcap_otype_width);
    sail_int z3zE146;
    CREATE(sail_int)(&z3zE146);
    sailgen_MAX(&z3zE146, z3zE145);
    z3zE20 = CONVERT_OF(mach_int, sail_int)(z3zE146);
    KILL(sail_int)(&z3zE146);
    KILL(sail_int)(&z3zE145);
  }
  zcap_max_otype = z3zE20;
let_end_33: ;
}
void kill_letbind_20(void) {
}

void create_letbind_21(void) {

  int64_t z3zE21;
  z3zE21 = INT64_C(12);
  zcap_perms_width = z3zE21;
let_end_34: ;
}
void kill_letbind_21(void) {
}

void create_letbind_22(void) {

  int64_t z3zE22;
  z3zE22 = INT64_C(24);
  zcap_max_E = z3zE22;
let_end_35: ;
}
void kill_letbind_22(void) {
}

void create_letbind_23(void) {

  uint64_t z3zE23;
  {
    sail_int z3zE147;
    CREATE(sail_int)(&z3zE147);
    CONVERT_OF(sail_int, mach_int)(&z3zE147, zcap_E_width);
    sail_int z3zE148;
    CREATE(sail_int)(&z3zE148);
    CONVERT_OF(sail_int, mach_int)(&z3zE148, INT64_C(24));
    lbits z3zE149;
    CREATE(lbits)(&z3zE149);
    sailgen_to_bits(&z3zE149, z3zE147, z3zE148);
    z3zE23 = CONVERT_OF(fbits, lbits)(z3zE149, true);
    KILL(lbits)(&z3zE149);
    KILL(sail_int)(&z3zE148);
    KILL(sail_int)(&z3zE147);
  }
  zcap_max_E_bits = z3zE23;
let_end_36: ;
}
void kill_letbind_23(void) {
}

void create_letbind_24(void) {

  uint64_t z3zE24;
  uint64_t z2zE1;
  {
    int64_t z2zE0;
    z2zE0 = (zcap_mantissa_width - INT64_C(1));
    {
      sail_int z3zE150;
      CREATE(sail_int)(&z3zE150);
      CONVERT_OF(sail_int, mach_int)(&z3zE150, z2zE0);
      lbits z3zE151;
      CREATE(lbits)(&z3zE151);
      sailgen_zzeros_implicit(&z3zE151, z3zE150);
      z2zE1 = CONVERT_OF(fbits, lbits)(z3zE151, true);
      KILL(lbits)(&z3zE151);
      KILL(sail_int)(&z3zE150);
    }
  }
  z3zE24 = (UINT64_C(0b1) << 8) | z2zE1;
  zcap_reset_T = z3zE24;
let_end_37: ;
}
void kill_letbind_24(void) {
}

struct zCapability zghz38;
struct zCapability zghz39;

void startup_sailgen_undefined_Capability(void)
{


}

struct zCapability sailgen_undefined_Capability(unit z3zE135)
{
  struct zCapability zghz38;
  struct zCapability zghz39;
  zghz39.zB = UINT64_C(0b000000000);
  zghz39.zE = UINT64_C(0b00000);
  zghz39.zT = UINT64_C(0b000000000);
  zghz39.zaccess_system_regs = false;
  zghz39.zaddress = UINT64_C(0x00000000);
  zghz39.zglobal = false;
  zghz39.zotype = UINT64_C(0x0);
  zghz39.zperm_user0 = false;
  zghz39.zpermit_execute = false;
  zghz39.zpermit_load = false;
  zghz39.zpermit_load_global = false;
  zghz39.zpermit_load_mutable = false;
  zghz39.zpermit_load_store_cap = false;
  zghz39.zpermit_seal = false;
  zghz39.zpermit_store = false;
  zghz39.zpermit_store_local_cap = false;
  zghz39.zpermit_unseal = false;
  zghz39.zreserved = UINT64_C(0b0);
  zghz39.ztag = false;
  zghz38 = zghz39;
end_function_142: ;
  return zghz38;
end_block_exception_143: ;
  struct zCapability z8zE37 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  return z8zE37;
}



void finish_sailgen_undefined_Capability(void)
{
}

void create_letbind_25(void) {

  struct zCapability z3zE26;
  uint64_t z2zE2;
  {
    sail_int z3zE152;
    CREATE(sail_int)(&z3zE152);
    CONVERT_OF(sail_int, mach_int)(&z3zE152, zcap_otype_width);
    sail_int z3zE153;
    CREATE(sail_int)(&z3zE153);
    CONVERT_OF(sail_int, mach_int)(&z3zE153, zotype_unsealed);
    lbits z3zE154;
    CREATE(lbits)(&z3zE154);
    sailgen_to_bits(&z3zE154, z3zE152, z3zE153);
    z2zE2 = CONVERT_OF(fbits, lbits)(z3zE154, true);
    KILL(lbits)(&z3zE154);
    KILL(sail_int)(&z3zE153);
    KILL(sail_int)(&z3zE152);
  }
  struct zCapability z3zE25;
  z3zE25.zB = UINT64_C(0b000000000);
  z3zE25.zE = UINT64_C(0b00000);
  z3zE25.zT = UINT64_C(0b000000000);
  z3zE25.zaccess_system_regs = false;
  z3zE25.zaddress = UINT64_C(0x00000000);
  z3zE25.zglobal = false;
  z3zE25.zotype = z2zE2;
  z3zE25.zperm_user0 = false;
  z3zE25.zpermit_execute = false;
  z3zE25.zpermit_load = false;
  z3zE25.zpermit_load_global = false;
  z3zE25.zpermit_load_mutable = false;
  z3zE25.zpermit_load_store_cap = false;
  z3zE25.zpermit_seal = false;
  z3zE25.zpermit_store = false;
  z3zE25.zpermit_store_local_cap = false;
  z3zE25.zpermit_unseal = false;
  z3zE25.zreserved = UINT64_C(0b0);
  z3zE25.ztag = false;
  z3zE26 = z3zE25;
  znull_cap = z3zE26;
let_end_39: ;
}
void kill_letbind_25(void) {
}

void create_letbind_26(void) {

  struct zCapability z3zE28;
  struct zCapability z3zE27;
  z3zE27 = znull_cap;
  z3zE27.zE = zcap_max_E_bits;
  z3zE27.zT = zcap_reset_T;
  z3zE27.zglobal = true;
  z3zE27.ztag = true;
  z3zE28 = z3zE27;
  zmax_bounds_cap = z3zE28;
let_end_40: ;
}
void kill_letbind_26(void) {
}

void create_letbind_27(void) {

  struct zCapability z3zE30;
  struct zCapability z3zE29;
  z3zE29 = zmax_bounds_cap;
  z3zE29.zaccess_system_regs = true;
  z3zE29.zpermit_execute = true;
  z3zE29.zpermit_load = true;
  z3zE29.zpermit_load_global = true;
  z3zE29.zpermit_load_mutable = true;
  z3zE29.zpermit_load_store_cap = true;
  z3zE30 = z3zE29;
  zroot_cap_exe = z3zE30;
let_end_41: ;
}
void kill_letbind_27(void) {
}

void create_letbind_28(void) {

  struct zCapability z3zE32;
  struct zCapability z3zE31;
  z3zE31 = zmax_bounds_cap;
  z3zE31.zpermit_load = true;
  z3zE31.zpermit_load_global = true;
  z3zE31.zpermit_load_mutable = true;
  z3zE31.zpermit_load_store_cap = true;
  z3zE31.zpermit_store = true;
  z3zE31.zpermit_store_local_cap = true;
  z3zE32 = z3zE31;
  zroot_cap_mem = z3zE32;
let_end_42: ;
}
void kill_letbind_28(void) {
}

void create_letbind_29(void) {

  struct zCapability z3zE34;
  struct zCapability z3zE33;
  z3zE33 = zmax_bounds_cap;
  z3zE33.zperm_user0 = true;
  z3zE33.zpermit_seal = true;
  z3zE33.zpermit_unseal = true;
  z3zE34 = z3zE33;
  zroot_cap_seal = z3zE34;
let_end_43: ;
}
void kill_letbind_29(void) {
}

struct zCapability zghz310;
struct zCapability zghz311;
struct zCapability zghz312;
sail_int zghz313;
lbits zghz314;
lbits zghz315;

void startup_sailgen_encCapabilityToCapability(void)
{



  CREATE(sail_int)(&zghz313);
  CREATE(lbits)(&zghz314);
  CREATE(lbits)(&zghz315);
}

struct zCapability sailgen_encCapabilityToCapability(bool zt, struct zEncCapability zc)
{
  struct zCapability zghz310;
  bool zperm_user0;
  zperm_user0 = false;
  bool zpermit_seal;
  zpermit_seal = false;
  bool zpermit_unseal;
  zpermit_unseal = false;
  bool zpermit_execute;
  zpermit_execute = false;
  bool zaccess_system_regs;
  zaccess_system_regs = false;
  bool zpermit_load_store_cap;
  zpermit_load_store_cap = false;
  bool zpermit_load;
  zpermit_load = false;
  bool zpermit_store_local_cap;
  zpermit_store_local_cap = false;
  bool zpermit_load_mutable;
  zpermit_load_mutable = false;
  bool zpermit_store;
  zpermit_store = false;
  bool zpermit_load_global;
  zpermit_load_global = false;
  bool zglobal;
  {
    uint64_t z2zE252;
    {
      uint64_t z2zE251;
      z2zE251 = zc.zcperms;
      z2zE252 = (UINT64_C(1) & (z2zE251 >> INT64_C(5)));
    }
    zglobal = sailgen_bit_to_bool(z2zE252);
  }
  bool zisExe;
  zisExe = false;
  uint64_t z2zE238;
  {
    uint64_t z2zE237;
    z2zE237 = zc.zcperms;
    z2zE238 = (safe_rshift(UINT64_MAX, 64 - 5) & (z2zE237 >> INT64_C(0)));
  }
  unit z3zE107;
  {
    uint64_t zp0z3;
    zp0z3 = (safe_rshift(UINT64_MAX, 64 - 2) & (z2zE238 >> INT64_C(3)));
    uint64_t zSL;
    zSL = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(2)));
    uint64_t zLM;
    zLM = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(1)));
    uint64_t zLG;
    zLG = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(0)));
    bool z3zE131;
    z3zE131 = (zp0z3 == UINT64_C(0b11));
    if (!(z3zE131)) {  goto case_137;  }
    zpermit_load = true;
    unit z3zE130;
    z3zE130 = UNIT;
    zpermit_load_store_cap = true;
    unit z3zE129;
    z3zE129 = UNIT;
    zpermit_store = true;
    unit z3zE128;
    z3zE128 = UNIT;
    zpermit_store_local_cap = sailgen_bit_to_bool(zSL);
    unit z3zE127;
    z3zE127 = UNIT;
    zpermit_load_mutable = sailgen_bit_to_bool(zLM);
    unit z3zE126;
    z3zE126 = UNIT;
    zpermit_load_global = sailgen_bit_to_bool(zLG);
    z3zE107 = UNIT;
    goto finish_match_131;
  }
case_137: ;
  {
    uint64_t zuz30;
    zuz30 = (safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(2)));
    uint64_t zuz31;
    zuz31 = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 2) & (z2zE238 >> INT64_C(0))) >> INT64_C(1)));
    uint64_t zuz32;
    zuz32 = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 2) & (z2zE238 >> INT64_C(0))) >> INT64_C(0)));
    bool z3zE125;
    z3zE125 = (zuz30 == UINT64_C(0b101));
    if (!(z3zE125)) {  goto case_136;  }
    zpermit_load = true;
    unit z3zE124;
    z3zE124 = UNIT;
    zpermit_load_store_cap = true;
    unit z3zE123;
    z3zE123 = UNIT;
    zpermit_load_mutable = sailgen_bit_to_bool(zuz31);
    unit z3zE122;
    z3zE122 = UNIT;
    zpermit_load_global = sailgen_bit_to_bool(zuz32);
    z3zE107 = UNIT;
    goto finish_match_131;
  }
case_136: ;
  {
    uint64_t zuz33;
    zuz33 = z2zE238;
    bool z3zE121;
    z3zE121 = (zuz33 == UINT64_C(0b10000));
    if (!(z3zE121)) {  goto case_135;  }
    zpermit_store = true;
    unit z3zE120;
    z3zE120 = UNIT;
    zpermit_load_store_cap = true;
    z3zE107 = UNIT;
    goto finish_match_131;
  }
case_135: ;
  {
    uint64_t zuz34;
    zuz34 = (safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(2)));
    uint64_t zLD;
    zLD = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 2) & (z2zE238 >> INT64_C(0))) >> INT64_C(1)));
    uint64_t zSD;
    zSD = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 2) & (z2zE238 >> INT64_C(0))) >> INT64_C(0)));
    bool z3zE119;
    z3zE119 = (zuz34 == UINT64_C(0b100));
    if (!(z3zE119)) {  goto case_134;  }
    zpermit_load = sailgen_bit_to_bool(zLD);
    unit z3zE118;
    z3zE118 = UNIT;
    zpermit_store = sailgen_bit_to_bool(zSD);
    z3zE107 = UNIT;
    goto finish_match_131;
  }
case_134: ;
  {
    uint64_t zuz35;
    zuz35 = (safe_rshift(UINT64_MAX, 64 - 2) & (z2zE238 >> INT64_C(3)));
    uint64_t zSR;
    zSR = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(2)));
    uint64_t zuz36;
    zuz36 = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(1)));
    uint64_t zuz37;
    zuz37 = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(0)));
    bool z3zE117;
    z3zE117 = (zuz35 == UINT64_C(0b01));
    if (!(z3zE117)) {  goto case_133;  }
    zisExe = true;
    unit z3zE116;
    z3zE116 = UNIT;
    zpermit_execute = true;
    unit z3zE115;
    z3zE115 = UNIT;
    zpermit_load = true;
    unit z3zE114;
    z3zE114 = UNIT;
    zpermit_load_store_cap = true;
    unit z3zE113;
    z3zE113 = UNIT;
    zaccess_system_regs = sailgen_bit_to_bool(zSR);
    unit z3zE112;
    z3zE112 = UNIT;
    zpermit_load_mutable = sailgen_bit_to_bool(zuz36);
    unit z3zE111;
    z3zE111 = UNIT;
    zpermit_load_global = sailgen_bit_to_bool(zuz37);
    z3zE107 = UNIT;
    goto finish_match_131;
  }
case_133: ;
  {
    uint64_t zU0;
    zU0 = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(2)));
    uint64_t zSE;
    zSE = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(1)));
    uint64_t zUS;
    zUS = (safe_rshift(UINT64_MAX, 64 - 1) & ((safe_rshift(UINT64_MAX, 64 - 3) & (z2zE238 >> INT64_C(0))) >> INT64_C(0)));
    zperm_user0 = sailgen_bit_to_bool(zU0);
    unit z3zE109;
    z3zE109 = UNIT;
    zpermit_seal = sailgen_bit_to_bool(zSE);
    unit z3zE108;
    z3zE108 = UNIT;
    zpermit_unseal = sailgen_bit_to_bool(zUS);
    z3zE107 = UNIT;
    goto finish_match_131;
  }
case_132: ;
finish_match_131: ;
  unit z3zE132;
  z3zE132 = z3zE107;
  uint64_t zotype;
  {
    uint64_t z2zE249;
    {
      bool z2zE248;
      {
        bool z3zE133;
        if (zisExe) {  z3zE133 = true;  } else {
          uint64_t z2zE247;
          z2zE247 = zc.zcotype;
          z3zE133 = (z2zE247 == UINT64_C(0b000));
        }
        z2zE248 = z3zE133;
      }
      if (z2zE248) {  z2zE249 = UINT64_C(0b0);  } else {  z2zE249 = UINT64_C(0b1);  }
    }
    uint64_t z2zE250;
    z2zE250 = zc.zcotype;
    zotype = (z2zE249 << 3) | z2zE250;
  }
  uint64_t zE;
  {
    bool z2zE245;
    {
      uint64_t z2zE244;
      z2zE244 = zc.zcE;
      z2zE245 = (z2zE244 == UINT64_C(0xF));
    }
    if (z2zE245) {  zE = zcap_max_E_bits;  } else {
      uint64_t z2zE246;
      z2zE246 = zc.zcE;
      {
        RECREATE(sail_int)(&zghz313);
        CONVERT_OF(sail_int, mach_int)(&zghz313, INT64_C(5));
        RECREATE(lbits)(&zghz314);
        CONVERT_OF(lbits, fbits)(&zghz314, z2zE246, UINT64_C(4) , true);
        RECREATE(lbits)(&zghz315);
        sailgen_zzero_extend(&zghz315, zghz313, zghz314);
        zE = CONVERT_OF(fbits, lbits)(zghz315, true);
      }
    }
  }
  struct zCapability zghz311;
  {
    uint64_t z2zE239;
    z2zE239 = zc.zreserved;
    uint64_t z2zE240;
    z2zE240 = zc.zB;
    uint64_t z2zE241;
    z2zE241 = zc.zT;
    uint64_t z2zE242;
    z2zE242 = zc.zaddress;
    struct zCapability zghz312;
    zghz312.zB = z2zE240;
    zghz312.zE = zE;
    zghz312.zT = z2zE241;
    zghz312.zaccess_system_regs = zaccess_system_regs;
    zghz312.zaddress = z2zE242;
    zghz312.zglobal = zglobal;
    zghz312.zotype = zotype;
    zghz312.zperm_user0 = zperm_user0;
    zghz312.zpermit_execute = zpermit_execute;
    zghz312.zpermit_load = zpermit_load;
    zghz312.zpermit_load_global = zpermit_load_global;
    zghz312.zpermit_load_mutable = zpermit_load_mutable;
    zghz312.zpermit_load_store_cap = zpermit_load_store_cap;
    zghz312.zpermit_seal = zpermit_seal;
    zghz312.zpermit_store = zpermit_store;
    zghz312.zpermit_store_local_cap = zpermit_store_local_cap;
    zghz312.zpermit_unseal = zpermit_unseal;
    zghz312.zreserved = z2zE239;
    zghz312.ztag = zt;
    zghz311 = zghz312;
  }
  zghz310 = zghz311;
  goto cleanup_139;
  /* unreachable after return */
  goto end_cleanup_140;
cleanup_139: ;
  goto end_function_138;
end_cleanup_140: ;
end_function_138: ;
  return zghz310;
end_block_exception_141: ;
  struct zCapability z8zE38 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  return z8zE38;
}



void finish_sailgen_encCapabilityToCapability(void)
{
  KILL(lbits)(&zghz315);
  KILL(lbits)(&zghz314);
  KILL(sail_int)(&zghz313);
}

struct zCapability zghz316;
struct zEncCapability zghz317;

void startup_sailgen_capBitsToCapability(void)
{


}

struct zCapability sailgen_capBitsToCapability(bool zt, uint64_t zc)
{
  struct zCapability zghz316;
  struct zEncCapability zghz317;
  zghz317 = sailgen_capBitsToEncCapability(zc);
  zghz316 = sailgen_encCapabilityToCapability(zt, zghz317);
end_function_129: ;
  return zghz316;
end_block_exception_130: ;
  struct zCapability z8zE39 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  return z8zE39;
}



void finish_sailgen_capBitsToCapability(void)
{
}

struct zEncCapability zghz318;
struct zEncCapability zghz319;
struct zEncCapability zghz320;
lbits zghz321;
sail_int zghz322;
lbits zghz323;
lbits zghz324;
sail_int zghz325;
lbits zghz326;
lbits zghz327;
sail_int zghz328;
lbits zghz329;
lbits zghz330;
sail_int zghz331;
sail_int zghz332;
lbits zghz333;
lbits zghz334;
lbits zghz335;
sail_int zghz336;
lbits zghz337;
lbits zghz338;
sail_int zghz339;
lbits zghz340;
lbits zghz341;
sail_int zghz342;
sail_int zghz343;
lbits zghz344;
lbits zghz345;
lbits zghz346;
sail_int zghz347;
sail_int zghz348;
lbits zghz349;
lbits zghz350;
lbits zghz351;
sail_int zghz352;
lbits zghz353;
lbits zghz354;
sail_int zghz355;
lbits zghz356;
lbits zghz357;
sail_int zghz358;
sail_int zghz359;
lbits zghz360;
lbits zghz361;
lbits zghz362;
sail_int zghz363;
lbits zghz364;
lbits zghz365;
sail_int zghz366;
lbits zghz367;
lbits zghz368;
sail_int zghz369;
lbits zghz370;
lbits zghz371;
sail_int zghz372;
sail_int zghz373;
lbits zghz374;
lbits zghz375;
lbits zghz376;
sail_int zghz377;
lbits zghz378;
lbits zghz379;
sail_int zghz380;
lbits zghz381;
lbits zghz382;
sail_int zghz383;
lbits zghz384;
lbits zghz385;
sail_int zghz386;
sail_int zghz387;
lbits zghz388;
lbits zghz389;
lbits zghz390;
sail_int zghz391;
lbits zghz392;

void startup_sailgen_capToEncCap(void)
{



  CREATE(lbits)(&zghz321);
  CREATE(sail_int)(&zghz322);
  CREATE(lbits)(&zghz323);
  CREATE(lbits)(&zghz324);
  CREATE(sail_int)(&zghz325);
  CREATE(lbits)(&zghz326);
  CREATE(lbits)(&zghz327);
  CREATE(sail_int)(&zghz328);
  CREATE(lbits)(&zghz329);
  CREATE(lbits)(&zghz330);
  CREATE(sail_int)(&zghz331);
  CREATE(sail_int)(&zghz332);
  CREATE(lbits)(&zghz333);
  CREATE(lbits)(&zghz334);
  CREATE(lbits)(&zghz335);
  CREATE(sail_int)(&zghz336);
  CREATE(lbits)(&zghz337);
  CREATE(lbits)(&zghz338);
  CREATE(sail_int)(&zghz339);
  CREATE(lbits)(&zghz340);
  CREATE(lbits)(&zghz341);
  CREATE(sail_int)(&zghz342);
  CREATE(sail_int)(&zghz343);
  CREATE(lbits)(&zghz344);
  CREATE(lbits)(&zghz345);
  CREATE(lbits)(&zghz346);
  CREATE(sail_int)(&zghz347);
  CREATE(sail_int)(&zghz348);
  CREATE(lbits)(&zghz349);
  CREATE(lbits)(&zghz350);
  CREATE(lbits)(&zghz351);
  CREATE(sail_int)(&zghz352);
  CREATE(lbits)(&zghz353);
  CREATE(lbits)(&zghz354);
  CREATE(sail_int)(&zghz355);
  CREATE(lbits)(&zghz356);
  CREATE(lbits)(&zghz357);
  CREATE(sail_int)(&zghz358);
  CREATE(sail_int)(&zghz359);
  CREATE(lbits)(&zghz360);
  CREATE(lbits)(&zghz361);
  CREATE(lbits)(&zghz362);
  CREATE(sail_int)(&zghz363);
  CREATE(lbits)(&zghz364);
  CREATE(lbits)(&zghz365);
  CREATE(sail_int)(&zghz366);
  CREATE(lbits)(&zghz367);
  CREATE(lbits)(&zghz368);
  CREATE(sail_int)(&zghz369);
  CREATE(lbits)(&zghz370);
  CREATE(lbits)(&zghz371);
  CREATE(sail_int)(&zghz372);
  CREATE(sail_int)(&zghz373);
  CREATE(lbits)(&zghz374);
  CREATE(lbits)(&zghz375);
  CREATE(lbits)(&zghz376);
  CREATE(sail_int)(&zghz377);
  CREATE(lbits)(&zghz378);
  CREATE(lbits)(&zghz379);
  CREATE(sail_int)(&zghz380);
  CREATE(lbits)(&zghz381);
  CREATE(lbits)(&zghz382);
  CREATE(sail_int)(&zghz383);
  CREATE(lbits)(&zghz384);
  CREATE(lbits)(&zghz385);
  CREATE(sail_int)(&zghz386);
  CREATE(sail_int)(&zghz387);
  CREATE(lbits)(&zghz388);
  CREATE(lbits)(&zghz389);
  CREATE(lbits)(&zghz390);
  CREATE(sail_int)(&zghz391);
  CREATE(lbits)(&zghz392);
}

struct zEncCapability sailgen_capToEncCap(struct zCapability zcap)
{
  struct zEncCapability zghz318;
  uint64_t zcperms;
  zcperms = UINT64_C(0b000000);
  uint64_t z2zE186;
  {
    bool z2zE185;
    z2zE185 = zcap.zglobal;
    z2zE186 = sailgen_bool_to_bit(z2zE185);
  }
  {
    RECREATE(lbits)(&zghz390);
    CONVERT_OF(lbits, fbits)(&zghz390, zcperms, UINT64_C(6) , true);
    RECREATE(sail_int)(&zghz391);
    CONVERT_OF(sail_int, mach_int)(&zghz391, INT64_C(5));
    RECREATE(lbits)(&zghz392);
    update_lbits(&zghz392, zghz390, zghz391, z2zE186);
    zcperms = CONVERT_OF(fbits, lbits)(zghz392, true);
  }
  unit z3zE105;
  z3zE105 = UNIT;
  bool z2zE189;
  {
    bool z2zE188;
    z2zE188 = zcap.zpermit_execute;
    bool z3zE85;
    if (z2zE188) {
      bool z2zE187;
      z2zE187 = zcap.zpermit_load;
      bool z3zE84;
      if (z2zE187) {  z3zE84 = zcap.zpermit_load_store_cap;  } else {  z3zE84 = false;  }
      z3zE85 = z3zE84;
    } else {  z3zE85 = false;  }
    z2zE189 = z3zE85;
  }
  unit z3zE86;
  if (z2zE189) {
    {
      RECREATE(lbits)(&zghz385);
      CONVERT_OF(lbits, fbits)(&zghz385, zcperms, UINT64_C(6) , true);
      RECREATE(sail_int)(&zghz386);
      CONVERT_OF(sail_int, mach_int)(&zghz386, INT64_C(4));
      RECREATE(sail_int)(&zghz387);
      CONVERT_OF(sail_int, mach_int)(&zghz387, INT64_C(3));
      RECREATE(lbits)(&zghz388);
      CONVERT_OF(lbits, fbits)(&zghz388, UINT64_C(0b01), UINT64_C(2) , true);
      RECREATE(lbits)(&zghz389);
      vector_update_subrange_lbits(&zghz389, zghz385, zghz386, zghz387, zghz388);
      zcperms = CONVERT_OF(fbits, lbits)(zghz389, true);
    }
    unit z3zE104;
    z3zE104 = UNIT;
    uint64_t z2zE191;
    {
      bool z2zE190;
      z2zE190 = zcap.zaccess_system_regs;
      z2zE191 = sailgen_bool_to_bit(z2zE190);
    }
    {
      RECREATE(lbits)(&zghz382);
      CONVERT_OF(lbits, fbits)(&zghz382, zcperms, UINT64_C(6) , true);
      RECREATE(sail_int)(&zghz383);
      CONVERT_OF(sail_int, mach_int)(&zghz383, INT64_C(2));
      RECREATE(lbits)(&zghz384);
      update_lbits(&zghz384, zghz382, zghz383, z2zE191);
      zcperms = CONVERT_OF(fbits, lbits)(zghz384, true);
    }
    unit z3zE103;
    z3zE103 = UNIT;
    uint64_t z2zE193;
    {
      bool z2zE192;
      z2zE192 = zcap.zpermit_load_mutable;
      z2zE193 = sailgen_bool_to_bit(z2zE192);
    }
    {
      RECREATE(lbits)(&zghz379);
      CONVERT_OF(lbits, fbits)(&zghz379, zcperms, UINT64_C(6) , true);
      RECREATE(sail_int)(&zghz380);
      CONVERT_OF(sail_int, mach_int)(&zghz380, INT64_C(1));
      RECREATE(lbits)(&zghz381);
      update_lbits(&zghz381, zghz379, zghz380, z2zE193);
      zcperms = CONVERT_OF(fbits, lbits)(zghz381, true);
    }
    unit z3zE102;
    z3zE102 = UNIT;
    uint64_t z2zE195;
    {
      bool z2zE194;
      z2zE194 = zcap.zpermit_load_global;
      z2zE195 = sailgen_bool_to_bit(z2zE194);
    }
    {
      RECREATE(lbits)(&zghz376);
      CONVERT_OF(lbits, fbits)(&zghz376, zcperms, UINT64_C(6) , true);
      RECREATE(sail_int)(&zghz377);
      CONVERT_OF(sail_int, mach_int)(&zghz377, INT64_C(0));
      RECREATE(lbits)(&zghz378);
      update_lbits(&zghz378, zghz376, zghz377, z2zE195);
      zcperms = CONVERT_OF(fbits, lbits)(zghz378, true);
    }
    z3zE86 = UNIT;
  } else {
    bool z2zE198;
    {
      bool z2zE197;
      z2zE197 = zcap.zpermit_load;
      bool z3zE88;
      if (z2zE197) {
        bool z2zE196;
        z2zE196 = zcap.zpermit_load_store_cap;
        bool z3zE87;
        if (z2zE196) {  z3zE87 = zcap.zpermit_store;  } else {  z3zE87 = false;  }
        z3zE88 = z3zE87;
      } else {  z3zE88 = false;  }
      z2zE198 = z3zE88;
    }
    if (z2zE198) {
      {
        RECREATE(lbits)(&zghz371);
        CONVERT_OF(lbits, fbits)(&zghz371, zcperms, UINT64_C(6) , true);
        RECREATE(sail_int)(&zghz372);
        CONVERT_OF(sail_int, mach_int)(&zghz372, INT64_C(4));
        RECREATE(sail_int)(&zghz373);
        CONVERT_OF(sail_int, mach_int)(&zghz373, INT64_C(3));
        RECREATE(lbits)(&zghz374);
        CONVERT_OF(lbits, fbits)(&zghz374, UINT64_C(0b11), UINT64_C(2) , true);
        RECREATE(lbits)(&zghz375);
        vector_update_subrange_lbits(&zghz375, zghz371, zghz372, zghz373, zghz374);
        zcperms = CONVERT_OF(fbits, lbits)(zghz375, true);
      }
      unit z3zE101;
      z3zE101 = UNIT;
      uint64_t z2zE200;
      {
        bool z2zE199;
        z2zE199 = zcap.zpermit_store_local_cap;
        z2zE200 = sailgen_bool_to_bit(z2zE199);
      }
      {
        RECREATE(lbits)(&zghz368);
        CONVERT_OF(lbits, fbits)(&zghz368, zcperms, UINT64_C(6) , true);
        RECREATE(sail_int)(&zghz369);
        CONVERT_OF(sail_int, mach_int)(&zghz369, INT64_C(2));
        RECREATE(lbits)(&zghz370);
        update_lbits(&zghz370, zghz368, zghz369, z2zE200);
        zcperms = CONVERT_OF(fbits, lbits)(zghz370, true);
      }
      unit z3zE100;
      z3zE100 = UNIT;
      uint64_t z2zE202;
      {
        bool z2zE201;
        z2zE201 = zcap.zpermit_load_mutable;
        z2zE202 = sailgen_bool_to_bit(z2zE201);
      }
      {
        RECREATE(lbits)(&zghz365);
        CONVERT_OF(lbits, fbits)(&zghz365, zcperms, UINT64_C(6) , true);
        RECREATE(sail_int)(&zghz366);
        CONVERT_OF(sail_int, mach_int)(&zghz366, INT64_C(1));
        RECREATE(lbits)(&zghz367);
        update_lbits(&zghz367, zghz365, zghz366, z2zE202);
        zcperms = CONVERT_OF(fbits, lbits)(zghz367, true);
      }
      unit z3zE99;
      z3zE99 = UNIT;
      uint64_t z2zE204;
      {
        bool z2zE203;
        z2zE203 = zcap.zpermit_load_global;
        z2zE204 = sailgen_bool_to_bit(z2zE203);
      }
      {
        RECREATE(lbits)(&zghz362);
        CONVERT_OF(lbits, fbits)(&zghz362, zcperms, UINT64_C(6) , true);
        RECREATE(sail_int)(&zghz363);
        CONVERT_OF(sail_int, mach_int)(&zghz363, INT64_C(0));
        RECREATE(lbits)(&zghz364);
        update_lbits(&zghz364, zghz362, zghz363, z2zE204);
        zcperms = CONVERT_OF(fbits, lbits)(zghz364, true);
      }
      z3zE86 = UNIT;
    } else {
      bool z2zE206;
      {
        bool z2zE205;
        z2zE205 = zcap.zpermit_load;
        bool z3zE89;
        if (z2zE205) {  z3zE89 = zcap.zpermit_load_store_cap;  } else {  z3zE89 = false;  }
        z2zE206 = z3zE89;
      }
      if (z2zE206) {
        {
          RECREATE(lbits)(&zghz357);
          CONVERT_OF(lbits, fbits)(&zghz357, zcperms, UINT64_C(6) , true);
          RECREATE(sail_int)(&zghz358);
          CONVERT_OF(sail_int, mach_int)(&zghz358, INT64_C(4));
          RECREATE(sail_int)(&zghz359);
          CONVERT_OF(sail_int, mach_int)(&zghz359, INT64_C(2));
          RECREATE(lbits)(&zghz360);
          CONVERT_OF(lbits, fbits)(&zghz360, UINT64_C(0b101), UINT64_C(3) , true);
          RECREATE(lbits)(&zghz361);
          vector_update_subrange_lbits(&zghz361, zghz357, zghz358, zghz359, zghz360);
          zcperms = CONVERT_OF(fbits, lbits)(zghz361, true);
        }
        unit z3zE98;
        z3zE98 = UNIT;
        uint64_t z2zE208;
        {
          bool z2zE207;
          z2zE207 = zcap.zpermit_load_mutable;
          z2zE208 = sailgen_bool_to_bit(z2zE207);
        }
        {
          RECREATE(lbits)(&zghz354);
          CONVERT_OF(lbits, fbits)(&zghz354, zcperms, UINT64_C(6) , true);
          RECREATE(sail_int)(&zghz355);
          CONVERT_OF(sail_int, mach_int)(&zghz355, INT64_C(1));
          RECREATE(lbits)(&zghz356);
          update_lbits(&zghz356, zghz354, zghz355, z2zE208);
          zcperms = CONVERT_OF(fbits, lbits)(zghz356, true);
        }
        unit z3zE97;
        z3zE97 = UNIT;
        uint64_t z2zE210;
        {
          bool z2zE209;
          z2zE209 = zcap.zpermit_load_global;
          z2zE210 = sailgen_bool_to_bit(z2zE209);
        }
        {
          RECREATE(lbits)(&zghz351);
          CONVERT_OF(lbits, fbits)(&zghz351, zcperms, UINT64_C(6) , true);
          RECREATE(sail_int)(&zghz352);
          CONVERT_OF(sail_int, mach_int)(&zghz352, INT64_C(0));
          RECREATE(lbits)(&zghz353);
          update_lbits(&zghz353, zghz351, zghz352, z2zE210);
          zcperms = CONVERT_OF(fbits, lbits)(zghz353, true);
        }
        z3zE86 = UNIT;
      } else {
        bool z2zE212;
        {
          bool z2zE211;
          z2zE211 = zcap.zpermit_store;
          bool z3zE90;
          if (z2zE211) {  z3zE90 = zcap.zpermit_load_store_cap;  } else {  z3zE90 = false;  }
          z2zE212 = z3zE90;
        }
        if (z2zE212) {
          {
            RECREATE(lbits)(&zghz346);
            CONVERT_OF(lbits, fbits)(&zghz346, zcperms, UINT64_C(6) , true);
            RECREATE(sail_int)(&zghz347);
            CONVERT_OF(sail_int, mach_int)(&zghz347, INT64_C(4));
            RECREATE(sail_int)(&zghz348);
            CONVERT_OF(sail_int, mach_int)(&zghz348, INT64_C(0));
            RECREATE(lbits)(&zghz349);
            CONVERT_OF(lbits, fbits)(&zghz349, UINT64_C(0b10000), UINT64_C(5) , true);
            RECREATE(lbits)(&zghz350);
            vector_update_subrange_lbits(&zghz350, zghz346, zghz347, zghz348, zghz349);
            zcperms = CONVERT_OF(fbits, lbits)(zghz350, true);
          }
          z3zE86 = UNIT;
        } else {
          bool z2zE214;
          {
            bool z2zE213;
            z2zE213 = zcap.zpermit_load;
            bool z3zE91;
            if (z2zE213) {  z3zE91 = true;  } else {  z3zE91 = zcap.zpermit_store;  }
            z2zE214 = z3zE91;
          }
          if (z2zE214) {
            {
              RECREATE(lbits)(&zghz341);
              CONVERT_OF(lbits, fbits)(&zghz341, zcperms, UINT64_C(6) , true);
              RECREATE(sail_int)(&zghz342);
              CONVERT_OF(sail_int, mach_int)(&zghz342, INT64_C(4));
              RECREATE(sail_int)(&zghz343);
              CONVERT_OF(sail_int, mach_int)(&zghz343, INT64_C(2));
              RECREATE(lbits)(&zghz344);
              CONVERT_OF(lbits, fbits)(&zghz344, UINT64_C(0b100), UINT64_C(3) , true);
              RECREATE(lbits)(&zghz345);
              vector_update_subrange_lbits(&zghz345, zghz341, zghz342, zghz343, zghz344);
              zcperms = CONVERT_OF(fbits, lbits)(zghz345, true);
            }
            unit z3zE96;
            z3zE96 = UNIT;
            uint64_t z2zE216;
            {
              bool z2zE215;
              z2zE215 = zcap.zpermit_load;
              z2zE216 = sailgen_bool_to_bit(z2zE215);
            }
            {
              RECREATE(lbits)(&zghz338);
              CONVERT_OF(lbits, fbits)(&zghz338, zcperms, UINT64_C(6) , true);
              RECREATE(sail_int)(&zghz339);
              CONVERT_OF(sail_int, mach_int)(&zghz339, INT64_C(1));
              RECREATE(lbits)(&zghz340);
              update_lbits(&zghz340, zghz338, zghz339, z2zE216);
              zcperms = CONVERT_OF(fbits, lbits)(zghz340, true);
            }
            unit z3zE95;
            z3zE95 = UNIT;
            uint64_t z2zE218;
            {
              bool z2zE217;
              z2zE217 = zcap.zpermit_store;
              z2zE218 = sailgen_bool_to_bit(z2zE217);
            }
            {
              RECREATE(lbits)(&zghz335);
              CONVERT_OF(lbits, fbits)(&zghz335, zcperms, UINT64_C(6) , true);
              RECREATE(sail_int)(&zghz336);
              CONVERT_OF(sail_int, mach_int)(&zghz336, INT64_C(0));
              RECREATE(lbits)(&zghz337);
              update_lbits(&zghz337, zghz335, zghz336, z2zE218);
              zcperms = CONVERT_OF(fbits, lbits)(zghz337, true);
            }
            z3zE86 = UNIT;
          } else {
            {
              RECREATE(lbits)(&zghz330);
              CONVERT_OF(lbits, fbits)(&zghz330, zcperms, UINT64_C(6) , true);
              RECREATE(sail_int)(&zghz331);
              CONVERT_OF(sail_int, mach_int)(&zghz331, INT64_C(4));
              RECREATE(sail_int)(&zghz332);
              CONVERT_OF(sail_int, mach_int)(&zghz332, INT64_C(3));
              RECREATE(lbits)(&zghz333);
              CONVERT_OF(lbits, fbits)(&zghz333, UINT64_C(0b00), UINT64_C(2) , true);
              RECREATE(lbits)(&zghz334);
              vector_update_subrange_lbits(&zghz334, zghz330, zghz331, zghz332, zghz333);
              zcperms = CONVERT_OF(fbits, lbits)(zghz334, true);
            }
            unit z3zE94;
            z3zE94 = UNIT;
            uint64_t z2zE220;
            {
              bool z2zE219;
              z2zE219 = zcap.zperm_user0;
              z2zE220 = sailgen_bool_to_bit(z2zE219);
            }
            {
              RECREATE(lbits)(&zghz327);
              CONVERT_OF(lbits, fbits)(&zghz327, zcperms, UINT64_C(6) , true);
              RECREATE(sail_int)(&zghz328);
              CONVERT_OF(sail_int, mach_int)(&zghz328, INT64_C(2));
              RECREATE(lbits)(&zghz329);
              update_lbits(&zghz329, zghz327, zghz328, z2zE220);
              zcperms = CONVERT_OF(fbits, lbits)(zghz329, true);
            }
            unit z3zE93;
            z3zE93 = UNIT;
            uint64_t z2zE222;
            {
              bool z2zE221;
              z2zE221 = zcap.zpermit_seal;
              z2zE222 = sailgen_bool_to_bit(z2zE221);
            }
            {
              RECREATE(lbits)(&zghz324);
              CONVERT_OF(lbits, fbits)(&zghz324, zcperms, UINT64_C(6) , true);
              RECREATE(sail_int)(&zghz325);
              CONVERT_OF(sail_int, mach_int)(&zghz325, INT64_C(1));
              RECREATE(lbits)(&zghz326);
              update_lbits(&zghz326, zghz324, zghz325, z2zE222);
              zcperms = CONVERT_OF(fbits, lbits)(zghz326, true);
            }
            unit z3zE92;
            z3zE92 = UNIT;
            uint64_t z2zE224;
            {
              bool z2zE223;
              z2zE223 = zcap.zpermit_unseal;
              z2zE224 = sailgen_bool_to_bit(z2zE223);
            }
            {
              RECREATE(lbits)(&zghz321);
              CONVERT_OF(lbits, fbits)(&zghz321, zcperms, UINT64_C(6) , true);
              RECREATE(sail_int)(&zghz322);
              CONVERT_OF(sail_int, mach_int)(&zghz322, INT64_C(0));
              RECREATE(lbits)(&zghz323);
              update_lbits(&zghz323, zghz321, zghz322, z2zE224);
              zcperms = CONVERT_OF(fbits, lbits)(zghz323, true);
            }
            z3zE86 = UNIT;
          }
        }
      }
    }
  }
  struct zEncCapability zghz319;
  {
    uint64_t z2zE225;
    z2zE225 = zcap.zreserved;
    uint64_t z2zE227;
    {
      uint64_t z2zE226;
      z2zE226 = zcap.zotype;
      z2zE227 = (safe_rshift(UINT64_MAX, 64 - 3) & (z2zE226 >> INT64_C(0)));
    }
    uint64_t z2zE231;
    {
      bool z2zE229;
      {
        uint64_t z2zE228;
        z2zE228 = zcap.zE;
        z2zE229 = (z2zE228 == zcap_max_E_bits);
      }
      if (z2zE229) {  z2zE231 = UINT64_C(0xF);  } else {
        uint64_t z2zE230;
        z2zE230 = zcap.zE;
        z2zE231 = (safe_rshift(UINT64_MAX, 64 - 4) & (z2zE230 >> INT64_C(0)));
      }
    }
    uint64_t z2zE232;
    z2zE232 = zcap.zT;
    uint64_t z2zE233;
    z2zE233 = zcap.zB;
    uint64_t z2zE234;
    z2zE234 = zcap.zaddress;
    struct zEncCapability zghz320;
    zghz320.zB = z2zE233;
    zghz320.zT = z2zE232;
    zghz320.zaddress = z2zE234;
    zghz320.zcE = z2zE231;
    zghz320.zcotype = z2zE227;
    zghz320.zcperms = zcperms;
    zghz320.zreserved = z2zE225;
    zghz319 = zghz320;
  }
  zghz318 = zghz319;
  goto cleanup_126;
  /* unreachable after return */
  goto end_cleanup_127;
cleanup_126: ;
  goto end_function_125;
end_cleanup_127: ;
end_function_125: ;
  return zghz318;
end_block_exception_128: ;
  struct zEncCapability z8zE40 = { .zB = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaddress = UINT64_C(0xdeadc0de), .zcE = UINT64_C(0xdeadc0de), .zcotype = UINT64_C(0xdeadc0de), .zcperms = UINT64_C(0xdeadc0de), .zreserved = UINT64_C(0) };
  return z8zE40;
}



void finish_sailgen_capToEncCap(void)
{
  KILL(lbits)(&zghz392);
  KILL(sail_int)(&zghz391);
  KILL(lbits)(&zghz390);
  KILL(lbits)(&zghz389);
  KILL(lbits)(&zghz388);
  KILL(sail_int)(&zghz387);
  KILL(sail_int)(&zghz386);
  KILL(lbits)(&zghz385);
  KILL(lbits)(&zghz384);
  KILL(sail_int)(&zghz383);
  KILL(lbits)(&zghz382);
  KILL(lbits)(&zghz381);
  KILL(sail_int)(&zghz380);
  KILL(lbits)(&zghz379);
  KILL(lbits)(&zghz378);
  KILL(sail_int)(&zghz377);
  KILL(lbits)(&zghz376);
  KILL(lbits)(&zghz375);
  KILL(lbits)(&zghz374);
  KILL(sail_int)(&zghz373);
  KILL(sail_int)(&zghz372);
  KILL(lbits)(&zghz371);
  KILL(lbits)(&zghz370);
  KILL(sail_int)(&zghz369);
  KILL(lbits)(&zghz368);
  KILL(lbits)(&zghz367);
  KILL(sail_int)(&zghz366);
  KILL(lbits)(&zghz365);
  KILL(lbits)(&zghz364);
  KILL(sail_int)(&zghz363);
  KILL(lbits)(&zghz362);
  KILL(lbits)(&zghz361);
  KILL(lbits)(&zghz360);
  KILL(sail_int)(&zghz359);
  KILL(sail_int)(&zghz358);
  KILL(lbits)(&zghz357);
  KILL(lbits)(&zghz356);
  KILL(sail_int)(&zghz355);
  KILL(lbits)(&zghz354);
  KILL(lbits)(&zghz353);
  KILL(sail_int)(&zghz352);
  KILL(lbits)(&zghz351);
  KILL(lbits)(&zghz350);
  KILL(lbits)(&zghz349);
  KILL(sail_int)(&zghz348);
  KILL(sail_int)(&zghz347);
  KILL(lbits)(&zghz346);
  KILL(lbits)(&zghz345);
  KILL(lbits)(&zghz344);
  KILL(sail_int)(&zghz343);
  KILL(sail_int)(&zghz342);
  KILL(lbits)(&zghz341);
  KILL(lbits)(&zghz340);
  KILL(sail_int)(&zghz339);
  KILL(lbits)(&zghz338);
  KILL(lbits)(&zghz337);
  KILL(sail_int)(&zghz336);
  KILL(lbits)(&zghz335);
  KILL(lbits)(&zghz334);
  KILL(lbits)(&zghz333);
  KILL(sail_int)(&zghz332);
  KILL(sail_int)(&zghz331);
  KILL(lbits)(&zghz330);
  KILL(lbits)(&zghz329);
  KILL(sail_int)(&zghz328);
  KILL(lbits)(&zghz327);
  KILL(lbits)(&zghz326);
  KILL(sail_int)(&zghz325);
  KILL(lbits)(&zghz324);
  KILL(lbits)(&zghz323);
  KILL(sail_int)(&zghz322);
  KILL(lbits)(&zghz321);
}

struct zEncCapability zghz393;

void startup_sailgen_capToBits(void)
{
}

uint64_t sailgen_capToBits(struct zCapability zcap)
{
  uint64_t z8zE17;
  struct zEncCapability zghz393;
  zghz393 = sailgen_capToEncCap(zcap);
  z8zE17 = sailgen_encCapToBits(zghz393);
end_function_123: ;
  return z8zE17;
end_block_exception_124: ;

  return UINT64_C(0xdeadc0de);
}



void finish_sailgen_capToBits(void)
{
}

void create_letbind_30(void) {

  uint64_t z3zE35;
  z3zE35 = sailgen_capToBits(znull_cap);
  znull_cap_bits = z3zE35;
let_end_48: ;
}
void kill_letbind_30(void) {
}

lbits zghz394;
sail_int zghz395;
lbits zghz396;
lbits zghz397;
lbits zghz398;
sail_int zghz399;
lbits zghz3100;
lbits zghz3101;
sail_int zghz3102;
lbits zghz3103;
lbits zghz3104;
sail_int zghz3105;
lbits zghz3106;
lbits zghz3107;
lbits zghz3108;
sail_int zghz3109;
lbits zghz3110;
lbits zghz3111;
sail_int zghz3112;
lbits zghz3113;
lbits zghz3114;
sail_int zghz3115;
lbits zghz3116;
lbits zghz3117;
lbits zghz3118;
lbits zghz3119;
lbits zghz3120;
lbits zghz3121;
sail_int zghz3122;
lbits zghz3123;
lbits zghz3124;
sail_int zghz3125;
lbits zghz3126;
lbits zghz3127;
sail_int zghz3128;

void startup_sailgen_getCapBoundsBits(void)
{
  CREATE(lbits)(&zghz394);
  CREATE(sail_int)(&zghz395);
  CREATE(lbits)(&zghz396);
  CREATE(lbits)(&zghz397);
  CREATE(lbits)(&zghz398);
  CREATE(sail_int)(&zghz399);
  CREATE(lbits)(&zghz3100);
  CREATE(lbits)(&zghz3101);
  CREATE(sail_int)(&zghz3102);
  CREATE(lbits)(&zghz3103);
  CREATE(lbits)(&zghz3104);
  CREATE(sail_int)(&zghz3105);
  CREATE(lbits)(&zghz3106);
  CREATE(lbits)(&zghz3107);
  CREATE(lbits)(&zghz3108);
  CREATE(sail_int)(&zghz3109);
  CREATE(lbits)(&zghz3110);
  CREATE(lbits)(&zghz3111);
  CREATE(sail_int)(&zghz3112);
  CREATE(lbits)(&zghz3113);
  CREATE(lbits)(&zghz3114);
  CREATE(sail_int)(&zghz3115);
  CREATE(lbits)(&zghz3116);
  CREATE(lbits)(&zghz3117);
  CREATE(lbits)(&zghz3118);
  CREATE(lbits)(&zghz3119);
  CREATE(lbits)(&zghz3120);
  CREATE(lbits)(&zghz3121);
  CREATE(sail_int)(&zghz3122);
  CREATE(lbits)(&zghz3123);
  CREATE(lbits)(&zghz3124);
  CREATE(sail_int)(&zghz3125);
  CREATE(lbits)(&zghz3126);
  CREATE(lbits)(&zghz3127);
  CREATE(sail_int)(&zghz3128);
}

struct ztuple_z8z5bv32zCz0z5bv33z9 sailgen_getCapBoundsBits(struct zCapability zc)
{
  struct ztuple_z8z5bv32zCz0z5bv33z9 z8zE18;
  int64_t zE;
  {
    uint64_t z2zE183;
    z2zE183 = zc.zE;
    {
      RECREATE(lbits)(&zghz3127);
      CONVERT_OF(lbits, fbits)(&zghz3127, z2zE183, UINT64_C(5) , true);
      RECREATE(sail_int)(&zghz3128);
      sail_unsigned(&zghz3128, zghz3127);
      zE = CONVERT_OF(mach_int, sail_int)(zghz3128);
    }
  }
  uint64_t za;
  za = zc.zaddress;
  uint64_t za_mid;
  {
    uint64_t z2zE182;
    {
      RECREATE(lbits)(&zghz3124);
      CONVERT_OF(lbits, fbits)(&zghz3124, za, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3125);
      CONVERT_OF(sail_int, mach_int)(&zghz3125, zE);
      RECREATE(lbits)(&zghz3126);
      shiftr(&zghz3126, zghz3124, zghz3125);
      z2zE182 = CONVERT_OF(fbits, lbits)(zghz3126, true);
    }
    {
      RECREATE(lbits)(&zghz3121);
      CONVERT_OF(lbits, fbits)(&zghz3121, z2zE182, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3122);
      CONVERT_OF(sail_int, mach_int)(&zghz3122, zcap_mantissa_width);
      RECREATE(lbits)(&zghz3123);
      sail_truncate(&zghz3123, zghz3121, zghz3122);
      za_mid = CONVERT_OF(fbits, lbits)(zghz3123, true);
    }
  }
  int64_t za_hi;
  {
    bool z2zE181;
    {
      uint64_t z2zE180;
      z2zE180 = zc.zB;
      {
        RECREATE(lbits)(&zghz3119);
        CONVERT_OF(lbits, fbits)(&zghz3119, za_mid, UINT64_C(9) , true);
        RECREATE(lbits)(&zghz3120);
        CONVERT_OF(lbits, fbits)(&zghz3120, z2zE180, UINT64_C(9) , true);
        z2zE181 = sailgen_z8operatorz0zI_uz9(zghz3119, zghz3120);
      }
    }
    if (z2zE181) {  za_hi = INT64_C(1);  } else {  za_hi = INT64_C(0);  }
  }
  int64_t zt_hi;
  {
    bool z2zE179;
    {
      uint64_t z2zE177;
      z2zE177 = zc.zT;
      uint64_t z2zE178;
      z2zE178 = zc.zB;
      {
        RECREATE(lbits)(&zghz3117);
        CONVERT_OF(lbits, fbits)(&zghz3117, z2zE177, UINT64_C(9) , true);
        RECREATE(lbits)(&zghz3118);
        CONVERT_OF(lbits, fbits)(&zghz3118, z2zE178, UINT64_C(9) , true);
        z2zE179 = sailgen_z8operatorz0zI_uz9(zghz3117, zghz3118);
      }
    }
    if (z2zE179) {  zt_hi = INT64_C(1);  } else {  zt_hi = INT64_C(0);  }
  }
  int64_t zc_b;
  zc_b = (INT64_C(0) - za_hi);
  int64_t zc_t;
  zc_t = (zt_hi - za_hi);
  uint64_t za_top;
  {
    int64_t z2zE176;
    z2zE176 = (zE + zcap_mantissa_width);
    {
      RECREATE(lbits)(&zghz3114);
      CONVERT_OF(lbits, fbits)(&zghz3114, za, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3115);
      CONVERT_OF(sail_int, mach_int)(&zghz3115, z2zE176);
      RECREATE(lbits)(&zghz3116);
      shiftr(&zghz3116, zghz3114, zghz3115);
      za_top = CONVERT_OF(fbits, lbits)(zghz3116, true);
    }
  }
  uint64_t zbase;
  {
    RECREATE(lbits)(&zghz3104);
    {
      uint64_t z2zE173;
      {
        RECREATE(lbits)(&zghz3111);
        CONVERT_OF(lbits, fbits)(&zghz3111, za_top, UINT64_C(32) , true);
        RECREATE(sail_int)(&zghz3112);
        CONVERT_OF(sail_int, mach_int)(&zghz3112, zc_b);
        RECREATE(lbits)(&zghz3113);
        add_bits_int(&zghz3113, zghz3111, zghz3112);
        z2zE173 = CONVERT_OF(fbits, lbits)(zghz3113, true);
      }
      sbits z2zE174;
      {
        uint64_t z2zE171;
        z2zE171 = zc.zB;
        sbits z2zE172;
        {
          RECREATE(sail_int)(&zghz3109);
          CONVERT_OF(sail_int, mach_int)(&zghz3109, zE);
          RECREATE(lbits)(&zghz3110);
          sailgen_zzeros_implicit(&zghz3110, zghz3109);
          z2zE172 = CONVERT_OF(sbits, lbits)(zghz3110, true);
        }
        z2zE174 = append_fs(z2zE171, 9, z2zE172);
      }
      {
        RECREATE(lbits)(&zghz3107);
        CONVERT_OF(lbits, fbits)(&zghz3107, z2zE173, UINT64_C(32) , true);
        RECREATE(lbits)(&zghz3108);
        CONVERT_OF(lbits, sbits)(&zghz3108, z2zE174, true);
        append(&zghz3104, zghz3107, zghz3108);
      }
    }
    {
      RECREATE(sail_int)(&zghz3105);
      CONVERT_OF(sail_int, mach_int)(&zghz3105, zcap_addr_width);
      RECREATE(lbits)(&zghz3106);
      sail_truncate(&zghz3106, zghz3104, zghz3105);
      zbase = CONVERT_OF(fbits, lbits)(zghz3106, true);
    }
  }
  uint64_t ztop;
  {
    RECREATE(lbits)(&zghz394);
    {
      uint64_t z2zE168;
      {
        RECREATE(lbits)(&zghz3101);
        CONVERT_OF(lbits, fbits)(&zghz3101, za_top, UINT64_C(32) , true);
        RECREATE(sail_int)(&zghz3102);
        CONVERT_OF(sail_int, mach_int)(&zghz3102, zc_t);
        RECREATE(lbits)(&zghz3103);
        add_bits_int(&zghz3103, zghz3101, zghz3102);
        z2zE168 = CONVERT_OF(fbits, lbits)(zghz3103, true);
      }
      sbits z2zE169;
      {
        uint64_t z2zE166;
        z2zE166 = zc.zT;
        sbits z2zE167;
        {
          RECREATE(sail_int)(&zghz399);
          CONVERT_OF(sail_int, mach_int)(&zghz399, zE);
          RECREATE(lbits)(&zghz3100);
          sailgen_zzeros_implicit(&zghz3100, zghz399);
          z2zE167 = CONVERT_OF(sbits, lbits)(zghz3100, true);
        }
        z2zE169 = append_fs(z2zE166, 9, z2zE167);
      }
      {
        RECREATE(lbits)(&zghz397);
        CONVERT_OF(lbits, fbits)(&zghz397, z2zE168, UINT64_C(32) , true);
        RECREATE(lbits)(&zghz398);
        CONVERT_OF(lbits, sbits)(&zghz398, z2zE169, true);
        append(&zghz394, zghz397, zghz398);
      }
    }
    {
      RECREATE(sail_int)(&zghz395);
      CONVERT_OF(sail_int, mach_int)(&zghz395, zcap_len_width);
      RECREATE(lbits)(&zghz396);
      sail_truncate(&zghz396, zghz394, zghz395);
      ztop = CONVERT_OF(fbits, lbits)(zghz396, true);
    }
  }
  struct ztuple_z8z5bv32zCz0z5bv33z9 z3zE83;
  z3zE83.ztup0 = zbase;
  z3zE83.ztup1 = ztop;
  z8zE18 = z3zE83;
end_function_121: ;
  return z8zE18;
end_block_exception_122: ;
  struct ztuple_z8z5bv32zCz0z5bv33z9 z8zE41 = { .ztup0 = UINT64_C(0xdeadc0de), .ztup1 = UINT64_C(0xdeadc0de) };
  return z8zE41;
}



void finish_sailgen_getCapBoundsBits(void)
{
  KILL(sail_int)(&zghz3128);
  KILL(lbits)(&zghz3127);
  KILL(lbits)(&zghz3126);
  KILL(sail_int)(&zghz3125);
  KILL(lbits)(&zghz3124);
  KILL(lbits)(&zghz3123);
  KILL(sail_int)(&zghz3122);
  KILL(lbits)(&zghz3121);
  KILL(lbits)(&zghz3120);
  KILL(lbits)(&zghz3119);
  KILL(lbits)(&zghz3118);
  KILL(lbits)(&zghz3117);
  KILL(lbits)(&zghz3116);
  KILL(sail_int)(&zghz3115);
  KILL(lbits)(&zghz3114);
  KILL(lbits)(&zghz3113);
  KILL(sail_int)(&zghz3112);
  KILL(lbits)(&zghz3111);
  KILL(lbits)(&zghz3110);
  KILL(sail_int)(&zghz3109);
  KILL(lbits)(&zghz3108);
  KILL(lbits)(&zghz3107);
  KILL(lbits)(&zghz3106);
  KILL(sail_int)(&zghz3105);
  KILL(lbits)(&zghz3104);
  KILL(lbits)(&zghz3103);
  KILL(sail_int)(&zghz3102);
  KILL(lbits)(&zghz3101);
  KILL(lbits)(&zghz3100);
  KILL(sail_int)(&zghz399);
  KILL(lbits)(&zghz398);
  KILL(lbits)(&zghz397);
  KILL(lbits)(&zghz396);
  KILL(sail_int)(&zghz395);
  KILL(lbits)(&zghz394);
}

lbits zghz3129;
sail_int zghz3130;
lbits zghz3131;
sail_int zghz3132;

void startup_sailgen_getCapBounds(void)
{
  CREATE(lbits)(&zghz3129);
  CREATE(sail_int)(&zghz3130);
  CREATE(lbits)(&zghz3131);
  CREATE(sail_int)(&zghz3132);
}

struct ztuple_z8z5i64zCz0z5i64z9 sailgen_getCapBounds(struct zCapability zcap)
{
  struct ztuple_z8z5i64zCz0z5i64z9 z8zE19;
  struct ztuple_z8z5bv32zCz0z5bv33z9 z2zE163;
  z2zE163 = sailgen_getCapBoundsBits(zcap);
  struct ztuple_z8z5i64zCz0z5i64z9 z3zE80;
  {
    uint64_t zbase;
    zbase = z2zE163.ztup0;
    uint64_t ztop;
    ztop = z2zE163.ztup1;
    int64_t z2zE164;
    {
      RECREATE(lbits)(&zghz3131);
      CONVERT_OF(lbits, fbits)(&zghz3131, zbase, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3132);
      sail_unsigned(&zghz3132, zghz3131);
      z2zE164 = CONVERT_OF(mach_int, sail_int)(zghz3132);
    }
    int64_t z2zE165;
    {
      RECREATE(lbits)(&zghz3129);
      CONVERT_OF(lbits, fbits)(&zghz3129, ztop, UINT64_C(33) , true);
      RECREATE(sail_int)(&zghz3130);
      sail_unsigned(&zghz3130, zghz3129);
      z2zE165 = CONVERT_OF(mach_int, sail_int)(zghz3130);
    }
    struct ztuple_z8z5i64zCz0z5i64z9 z3zE81;
    z3zE81.ztup0 = z2zE164;
    z3zE81.ztup1 = z2zE165;
    z3zE80 = z3zE81;
    goto finish_match_117;
  }
case_118: ;
  sail_match_failure("getCapBounds");
finish_match_117: ;
  z8zE19 = z3zE80;
end_function_119: ;
  return z8zE19;
end_block_exception_120: ;
  struct ztuple_z8z5i64zCz0z5i64z9 z8zE42 = { .ztup0 = INT64_C(0xdeadc0de), .ztup1 = INT64_C(0xdeadc0de) };
  return z8zE42;
}



void finish_sailgen_getCapBounds(void)
{
  KILL(sail_int)(&zghz3132);
  KILL(lbits)(&zghz3131);
  KILL(sail_int)(&zghz3130);
  KILL(lbits)(&zghz3129);
}

struct zCapability zghz3133;
sail_int zghz3134;
sail_int zghz3135;
lbits zghz3136;
sail_int zghz3137;
struct zCapability zghz3138;
lbits zghz3139;
sail_int zghz3140;
lbits zghz3141;
lbits zghz3142;
sail_int zghz3143;
lbits zghz3144;
sail_int zghz3145;
sail_int zghz3146;
lbits zghz3147;
lbits zghz3148;
sail_int zghz3149;
lbits zghz3150;
sail_int zghz3151;
sail_int zghz3152;
lbits zghz3153;
sail_int zghz3154;
sail_int zghz3155;
lbits zghz3156;
lbits zghz3157;
sail_int zghz3158;
lbits zghz3159;
lbits zghz3160;
sail_int zghz3161;
lbits zghz3162;
lbits zghz3163;
sail_int zghz3164;
lbits zghz3165;
lbits zghz3166;
sail_int zghz3167;
lbits zghz3168;
lbits zghz3169;
sail_int zghz3170;
lbits zghz3171;
sail_int zghz3172;
sail_int zghz3173;
sail_int zghz3174;
sail_int zghz3175;
sail_int zghz3176;
sail_int zghz3177;
lbits zghz3178;
lbits zghz3179;
lbits zghz3180;
sail_int zghz3181;
lbits zghz3182;
sail_int zghz3183;
sail_int zghz3184;
lbits zghz3185;
sail_int zghz3186;
sail_int zghz3187;
lbits zghz3188;
lbits zghz3189;
sail_int zghz3190;
lbits zghz3191;
lbits zghz3192;
sail_int zghz3193;
lbits zghz3194;
lbits zghz3195;
sail_int zghz3196;
lbits zghz3197;
lbits zghz3198;
sail_int zghz3199;
lbits zghz3200;
lbits zghz3201;
sail_int zghz3202;
lbits zghz3203;
sail_int zghz3204;
sail_int zghz3205;
sail_int zghz3206;
lbits zghz3207;
sail_int zghz3208;
lbits zghz3209;
sail_int zghz3210;
lbits zghz3211;

void startup_sailgen_setCapBounds(void)
{

  CREATE(sail_int)(&zghz3134);
  CREATE(sail_int)(&zghz3135);
  CREATE(lbits)(&zghz3136);
  CREATE(sail_int)(&zghz3137);

  CREATE(lbits)(&zghz3139);
  CREATE(sail_int)(&zghz3140);
  CREATE(lbits)(&zghz3141);
  CREATE(lbits)(&zghz3142);
  CREATE(sail_int)(&zghz3143);
  CREATE(lbits)(&zghz3144);
  CREATE(sail_int)(&zghz3145);
  CREATE(sail_int)(&zghz3146);
  CREATE(lbits)(&zghz3147);
  CREATE(lbits)(&zghz3148);
  CREATE(sail_int)(&zghz3149);
  CREATE(lbits)(&zghz3150);
  CREATE(sail_int)(&zghz3151);
  CREATE(sail_int)(&zghz3152);
  CREATE(lbits)(&zghz3153);
  CREATE(sail_int)(&zghz3154);
  CREATE(sail_int)(&zghz3155);
  CREATE(lbits)(&zghz3156);
  CREATE(lbits)(&zghz3157);
  CREATE(sail_int)(&zghz3158);
  CREATE(lbits)(&zghz3159);
  CREATE(lbits)(&zghz3160);
  CREATE(sail_int)(&zghz3161);
  CREATE(lbits)(&zghz3162);
  CREATE(lbits)(&zghz3163);
  CREATE(sail_int)(&zghz3164);
  CREATE(lbits)(&zghz3165);
  CREATE(lbits)(&zghz3166);
  CREATE(sail_int)(&zghz3167);
  CREATE(lbits)(&zghz3168);
  CREATE(lbits)(&zghz3169);
  CREATE(sail_int)(&zghz3170);
  CREATE(lbits)(&zghz3171);
  CREATE(sail_int)(&zghz3172);
  CREATE(sail_int)(&zghz3173);
  CREATE(sail_int)(&zghz3174);
  CREATE(sail_int)(&zghz3175);
  CREATE(sail_int)(&zghz3176);
  CREATE(sail_int)(&zghz3177);
  CREATE(lbits)(&zghz3178);
  CREATE(lbits)(&zghz3179);
  CREATE(lbits)(&zghz3180);
  CREATE(sail_int)(&zghz3181);
  CREATE(lbits)(&zghz3182);
  CREATE(sail_int)(&zghz3183);
  CREATE(sail_int)(&zghz3184);
  CREATE(lbits)(&zghz3185);
  CREATE(sail_int)(&zghz3186);
  CREATE(sail_int)(&zghz3187);
  CREATE(lbits)(&zghz3188);
  CREATE(lbits)(&zghz3189);
  CREATE(sail_int)(&zghz3190);
  CREATE(lbits)(&zghz3191);
  CREATE(lbits)(&zghz3192);
  CREATE(sail_int)(&zghz3193);
  CREATE(lbits)(&zghz3194);
  CREATE(lbits)(&zghz3195);
  CREATE(sail_int)(&zghz3196);
  CREATE(lbits)(&zghz3197);
  CREATE(lbits)(&zghz3198);
  CREATE(sail_int)(&zghz3199);
  CREATE(lbits)(&zghz3200);
  CREATE(lbits)(&zghz3201);
  CREATE(sail_int)(&zghz3202);
  CREATE(lbits)(&zghz3203);
  CREATE(sail_int)(&zghz3204);
  CREATE(sail_int)(&zghz3205);
  CREATE(sail_int)(&zghz3206);
  CREATE(lbits)(&zghz3207);
  CREATE(sail_int)(&zghz3208);
  CREATE(lbits)(&zghz3209);
  CREATE(sail_int)(&zghz3210);
  CREATE(lbits)(&zghz3211);
}

struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 sailgen_setCapBounds(struct zCapability zcap, uint64_t zbase, uint64_t zlength)
{
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z8zE20;
  uint64_t zext_base;
  zext_base = (UINT64_C(0b0) << 32) | zbase;
  uint64_t ztop;
  {
    uint64_t z2zE162;
    z2zE162 = (UINT64_C(0b0) << 32) | zlength;
    ztop = ((zext_base + z2zE162) & UINT64_C(0b111111111111111111111111111111111));
  }
  int64_t ze;
  {
    int64_t z2zE161;
    {
      uint64_t z2zE160;
      {
        RECREATE(lbits)(&zghz3209);
        CONVERT_OF(lbits, fbits)(&zghz3209, zlength, UINT64_C(32) , true);
        RECREATE(sail_int)(&zghz3210);
        CONVERT_OF(sail_int, mach_int)(&zghz3210, INT64_C(23));
        RECREATE(lbits)(&zghz3211);
        sail_truncateLSB(&zghz3211, zghz3209, zghz3210);
        z2zE160 = CONVERT_OF(fbits, lbits)(zghz3211, true);
      }
      {
        RECREATE(lbits)(&zghz3207);
        CONVERT_OF(lbits, fbits)(&zghz3207, z2zE160, UINT64_C(23) , true);
        RECREATE(sail_int)(&zghz3208);
        count_leading_zeros(&zghz3208, zghz3207);
        z2zE161 = CONVERT_OF(mach_int, sail_int)(zghz3208);
      }
    }
    {
      RECREATE(sail_int)(&zghz3204);
      CONVERT_OF(sail_int, mach_int)(&zghz3204, INT64_C(23));
      RECREATE(sail_int)(&zghz3205);
      CONVERT_OF(sail_int, mach_int)(&zghz3205, z2zE161);
      RECREATE(sail_int)(&zghz3206);
      sub_int(&zghz3206, zghz3204, zghz3205);
      ze = CONVERT_OF(mach_int, sail_int)(zghz3206);
    }
  }
  int64_t ze_sat;
  {
    bool z2zE159;
    z2zE159 = (ze > INT64_C(14));
    if (z2zE159) {  ze_sat = zcap_max_E;  } else {  ze_sat = ze;  }
  }
  uint64_t zB;
  {
    uint64_t z2zE157;
    {
      RECREATE(lbits)(&zghz3201);
      CONVERT_OF(lbits, fbits)(&zghz3201, zbase, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3202);
      CONVERT_OF(sail_int, mach_int)(&zghz3202, ze_sat);
      RECREATE(lbits)(&zghz3203);
      shiftr(&zghz3203, zghz3201, zghz3202);
      z2zE157 = CONVERT_OF(fbits, lbits)(zghz3203, true);
    }
    int64_t z2zE158;
    z2zE158 = (zcap_mantissa_width + INT64_C(1));
    {
      RECREATE(lbits)(&zghz3198);
      CONVERT_OF(lbits, fbits)(&zghz3198, z2zE157, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3199);
      CONVERT_OF(sail_int, mach_int)(&zghz3199, z2zE158);
      RECREATE(lbits)(&zghz3200);
      sail_truncate(&zghz3200, zghz3198, zghz3199);
      zB = CONVERT_OF(fbits, lbits)(zghz3200, true);
    }
  }
  uint64_t zT;
  {
    uint64_t z2zE155;
    {
      RECREATE(lbits)(&zghz3195);
      CONVERT_OF(lbits, fbits)(&zghz3195, ztop, UINT64_C(33) , true);
      RECREATE(sail_int)(&zghz3196);
      CONVERT_OF(sail_int, mach_int)(&zghz3196, ze_sat);
      RECREATE(lbits)(&zghz3197);
      shiftr(&zghz3197, zghz3195, zghz3196);
      z2zE155 = CONVERT_OF(fbits, lbits)(zghz3197, true);
    }
    int64_t z2zE156;
    z2zE156 = (zcap_mantissa_width + INT64_C(1));
    {
      RECREATE(lbits)(&zghz3192);
      CONVERT_OF(lbits, fbits)(&zghz3192, z2zE155, UINT64_C(33) , true);
      RECREATE(sail_int)(&zghz3193);
      CONVERT_OF(sail_int, mach_int)(&zghz3193, z2zE156);
      RECREATE(lbits)(&zghz3194);
      sail_truncate(&zghz3194, zghz3192, zghz3193);
      zT = CONVERT_OF(fbits, lbits)(zghz3194, true);
    }
  }
  uint64_t zmaskLo;
  {
    sbits z2zE154;
    {
      RECREATE(sail_int)(&zghz3190);
      CONVERT_OF(sail_int, mach_int)(&zghz3190, ze_sat);
      RECREATE(lbits)(&zghz3191);
      sailgen_ones(&zghz3191, zghz3190);
      z2zE154 = CONVERT_OF(sbits, lbits)(zghz3191, true);
    }
    {
      RECREATE(sail_int)(&zghz3187);
      CONVERT_OF(sail_int, mach_int)(&zghz3187, INT64_C(33));
      RECREATE(lbits)(&zghz3188);
      CONVERT_OF(lbits, sbits)(&zghz3188, z2zE154, true);
      RECREATE(lbits)(&zghz3189);
      sailgen_zzero_extend(&zghz3189, zghz3187, zghz3188);
      zmaskLo = CONVERT_OF(fbits, lbits)(zghz3189, true);
    }
  }
  bool zlostSignificantTop;
  {
    int64_t z2zE153;
    {
      uint64_t z2zE152;
      z2zE152 = (ztop & zmaskLo);
      {
        RECREATE(lbits)(&zghz3185);
        CONVERT_OF(lbits, fbits)(&zghz3185, z2zE152, UINT64_C(33) , true);
        RECREATE(sail_int)(&zghz3186);
        sail_unsigned(&zghz3186, zghz3185);
        z2zE153 = CONVERT_OF(mach_int, sail_int)(zghz3186);
      }
    }
    {
      RECREATE(sail_int)(&zghz3183);
      CONVERT_OF(sail_int, mach_int)(&zghz3183, z2zE153);
      RECREATE(sail_int)(&zghz3184);
      CONVERT_OF(sail_int, mach_int)(&zghz3184, INT64_C(0));
      zlostSignificantTop = sailgen_neq_int(zghz3183, zghz3184);
    }
  }
  unit z3zE76;
  if (zlostSignificantTop) {
    {
      RECREATE(lbits)(&zghz3180);
      CONVERT_OF(lbits, fbits)(&zghz3180, zT, UINT64_C(10) , true);
      RECREATE(sail_int)(&zghz3181);
      CONVERT_OF(sail_int, mach_int)(&zghz3181, INT64_C(1));
      RECREATE(lbits)(&zghz3182);
      add_bits_int(&zghz3182, zghz3180, zghz3181);
      zT = CONVERT_OF(fbits, lbits)(zghz3182, true);
    }
    z3zE76 = UNIT;
  } else {  z3zE76 = UNIT;  }
  bool z2zE137;
  {
    uint64_t z2zE136;
    z2zE136 = ((zT - zB) & UINT64_C(0b1111111111));
    {
      RECREATE(lbits)(&zghz3178);
      CONVERT_OF(lbits, fbits)(&zghz3178, UINT64_C(0b0111111111), UINT64_C(10) , true);
      RECREATE(lbits)(&zghz3179);
      CONVERT_OF(lbits, fbits)(&zghz3179, z2zE136, UINT64_C(10) , true);
      z2zE137 = sailgen_z8operatorz0zI_uz9(zghz3178, zghz3179);
    }
  }
  unit z3zE70;
  if (z2zE137) {
    bool z2zE138;
    z2zE138 = (ze_sat < INT64_C(14));
    unit z3zE75;
    if (z2zE138) {
      int64_t z2zE139;
      {
        RECREATE(sail_int)(&zghz3175);
        CONVERT_OF(sail_int, mach_int)(&zghz3175, ze_sat);
        RECREATE(sail_int)(&zghz3176);
        CONVERT_OF(sail_int, mach_int)(&zghz3176, INT64_C(1));
        RECREATE(sail_int)(&zghz3177);
        add_int(&zghz3177, zghz3175, zghz3176);
        z2zE139 = CONVERT_OF(mach_int, sail_int)(zghz3177);
      }
      {
        RECREATE(sail_int)(&zghz3172);
        CONVERT_OF(sail_int, mach_int)(&zghz3172, z2zE139);
        RECREATE(sail_int)(&zghz3173);
        CONVERT_OF(sail_int, mach_int)(&zghz3173, zcap_max_E);
        RECREATE(sail_int)(&zghz3174);
        min_int(&zghz3174, zghz3172, zghz3173);
        ze_sat = CONVERT_OF(mach_int, sail_int)(zghz3174);
      }
      z3zE75 = UNIT;
    } else {
      ze_sat = zcap_max_E;
      z3zE75 = UNIT;
    }
    uint64_t z2zE140;
    {
      RECREATE(lbits)(&zghz3169);
      CONVERT_OF(lbits, fbits)(&zghz3169, zbase, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3170);
      CONVERT_OF(sail_int, mach_int)(&zghz3170, ze_sat);
      RECREATE(lbits)(&zghz3171);
      shiftr(&zghz3171, zghz3169, zghz3170);
      z2zE140 = CONVERT_OF(fbits, lbits)(zghz3171, true);
    }
    int64_t z2zE141;
    z2zE141 = (zcap_mantissa_width + INT64_C(1));
    {
      RECREATE(lbits)(&zghz3166);
      CONVERT_OF(lbits, fbits)(&zghz3166, z2zE140, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3167);
      CONVERT_OF(sail_int, mach_int)(&zghz3167, z2zE141);
      RECREATE(lbits)(&zghz3168);
      sail_truncate(&zghz3168, zghz3166, zghz3167);
      zB = CONVERT_OF(fbits, lbits)(zghz3168, true);
    }
    unit z3zE74;
    z3zE74 = UNIT;
    uint64_t z2zE142;
    {
      RECREATE(lbits)(&zghz3163);
      CONVERT_OF(lbits, fbits)(&zghz3163, ztop, UINT64_C(33) , true);
      RECREATE(sail_int)(&zghz3164);
      CONVERT_OF(sail_int, mach_int)(&zghz3164, ze_sat);
      RECREATE(lbits)(&zghz3165);
      shiftr(&zghz3165, zghz3163, zghz3164);
      z2zE142 = CONVERT_OF(fbits, lbits)(zghz3165, true);
    }
    int64_t z2zE143;
    z2zE143 = (zcap_mantissa_width + INT64_C(1));
    {
      RECREATE(lbits)(&zghz3160);
      CONVERT_OF(lbits, fbits)(&zghz3160, z2zE142, UINT64_C(33) , true);
      RECREATE(sail_int)(&zghz3161);
      CONVERT_OF(sail_int, mach_int)(&zghz3161, z2zE143);
      RECREATE(lbits)(&zghz3162);
      sail_truncate(&zghz3162, zghz3160, zghz3161);
      zT = CONVERT_OF(fbits, lbits)(zghz3162, true);
    }
    unit z3zE73;
    z3zE73 = UNIT;
    sbits z2zE144;
    {
      RECREATE(sail_int)(&zghz3158);
      CONVERT_OF(sail_int, mach_int)(&zghz3158, ze_sat);
      RECREATE(lbits)(&zghz3159);
      sailgen_ones(&zghz3159, zghz3158);
      z2zE144 = CONVERT_OF(sbits, lbits)(zghz3159, true);
    }
    {
      RECREATE(sail_int)(&zghz3155);
      CONVERT_OF(sail_int, mach_int)(&zghz3155, INT64_C(33));
      RECREATE(lbits)(&zghz3156);
      CONVERT_OF(lbits, sbits)(&zghz3156, z2zE144, true);
      RECREATE(lbits)(&zghz3157);
      sailgen_zzero_extend(&zghz3157, zghz3155, zghz3156);
      zmaskLo = CONVERT_OF(fbits, lbits)(zghz3157, true);
    }
    unit z3zE72;
    z3zE72 = UNIT;
    int64_t z2zE146;
    {
      uint64_t z2zE145;
      z2zE145 = (ztop & zmaskLo);
      {
        RECREATE(lbits)(&zghz3153);
        CONVERT_OF(lbits, fbits)(&zghz3153, z2zE145, UINT64_C(33) , true);
        RECREATE(sail_int)(&zghz3154);
        sail_unsigned(&zghz3154, zghz3153);
        z2zE146 = CONVERT_OF(mach_int, sail_int)(zghz3154);
      }
    }
    {
      RECREATE(sail_int)(&zghz3151);
      CONVERT_OF(sail_int, mach_int)(&zghz3151, z2zE146);
      RECREATE(sail_int)(&zghz3152);
      CONVERT_OF(sail_int, mach_int)(&zghz3152, INT64_C(0));
      zlostSignificantTop = sailgen_neq_int(zghz3151, zghz3152);
    }
    unit z3zE71;
    z3zE71 = UNIT;
    if (zlostSignificantTop) {
      {
        RECREATE(lbits)(&zghz3148);
        CONVERT_OF(lbits, fbits)(&zghz3148, zT, UINT64_C(10) , true);
        RECREATE(sail_int)(&zghz3149);
        CONVERT_OF(sail_int, mach_int)(&zghz3149, INT64_C(1));
        RECREATE(lbits)(&zghz3150);
        add_bits_int(&zghz3150, zghz3148, zghz3149);
        zT = CONVERT_OF(fbits, lbits)(zghz3150, true);
      }
      z3zE70 = UNIT;
    } else {  z3zE70 = UNIT;  }
  } else {  z3zE70 = UNIT;  }
  uint64_t zencE;
  {
    RECREATE(sail_int)(&zghz3145);
    CONVERT_OF(sail_int, mach_int)(&zghz3145, zcap_E_width);
    RECREATE(sail_int)(&zghz3146);
    CONVERT_OF(sail_int, mach_int)(&zghz3146, ze_sat);
    RECREATE(lbits)(&zghz3147);
    sailgen_to_bits(&zghz3147, zghz3145, zghz3146);
    zencE = CONVERT_OF(fbits, lbits)(zghz3147, true);
  }
  struct zCapability zghz3133;
  {
    uint64_t z2zE150;
    {
      RECREATE(lbits)(&zghz3142);
      CONVERT_OF(lbits, fbits)(&zghz3142, zB, UINT64_C(10) , true);
      RECREATE(sail_int)(&zghz3143);
      CONVERT_OF(sail_int, mach_int)(&zghz3143, zcap_mantissa_width);
      RECREATE(lbits)(&zghz3144);
      sail_truncate(&zghz3144, zghz3142, zghz3143);
      z2zE150 = CONVERT_OF(fbits, lbits)(zghz3144, true);
    }
    uint64_t z2zE151;
    {
      RECREATE(lbits)(&zghz3139);
      CONVERT_OF(lbits, fbits)(&zghz3139, zT, UINT64_C(10) , true);
      RECREATE(sail_int)(&zghz3140);
      CONVERT_OF(sail_int, mach_int)(&zghz3140, zcap_mantissa_width);
      RECREATE(lbits)(&zghz3141);
      sail_truncate(&zghz3141, zghz3139, zghz3140);
      z2zE151 = CONVERT_OF(fbits, lbits)(zghz3141, true);
    }
    struct zCapability zghz3138;
    zghz3138 = zcap;
    zghz3138.zB = z2zE150;
    zghz3138.zE = zencE;
    zghz3138.zT = z2zE151;
    zghz3138.zaddress = zbase;
    zghz3133 = zghz3138;
  }
  bool zlostSignificantBase;
  {
    int64_t z2zE149;
    {
      uint64_t z2zE148;
      z2zE148 = (zext_base & zmaskLo);
      {
        RECREATE(lbits)(&zghz3136);
        CONVERT_OF(lbits, fbits)(&zghz3136, z2zE148, UINT64_C(33) , true);
        RECREATE(sail_int)(&zghz3137);
        sail_unsigned(&zghz3137, zghz3136);
        z2zE149 = CONVERT_OF(mach_int, sail_int)(zghz3137);
      }
    }
    {
      RECREATE(sail_int)(&zghz3134);
      CONVERT_OF(sail_int, mach_int)(&zghz3134, z2zE149);
      RECREATE(sail_int)(&zghz3135);
      CONVERT_OF(sail_int, mach_int)(&zghz3135, INT64_C(0));
      zlostSignificantBase = sailgen_neq_int(zghz3134, zghz3135);
    }
  }
  bool zexact;
  {
    bool z2zE147;
    {
      bool z3zE78;
      if (zlostSignificantBase) {  z3zE78 = true;  } else {  z3zE78 = zlostSignificantTop;  }
      z2zE147 = z3zE78;
    }
    zexact = sailgen_not(z2zE147);
  }
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z3zE79;
  z3zE79.ztup0 = zexact;
  z3zE79.ztup1 = zghz3133;
  z8zE20 = z3zE79;
end_function_115: ;
  return z8zE20;
end_block_exception_116: ;
  struct zCapability z8zE44 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z8zE43 = { .ztup0 = false, .ztup1 = z8zE44 };
  return z8zE43;
}



void finish_sailgen_setCapBounds(void)
{
  KILL(lbits)(&zghz3211);
  KILL(sail_int)(&zghz3210);
  KILL(lbits)(&zghz3209);
  KILL(sail_int)(&zghz3208);
  KILL(lbits)(&zghz3207);
  KILL(sail_int)(&zghz3206);
  KILL(sail_int)(&zghz3205);
  KILL(sail_int)(&zghz3204);
  KILL(lbits)(&zghz3203);
  KILL(sail_int)(&zghz3202);
  KILL(lbits)(&zghz3201);
  KILL(lbits)(&zghz3200);
  KILL(sail_int)(&zghz3199);
  KILL(lbits)(&zghz3198);
  KILL(lbits)(&zghz3197);
  KILL(sail_int)(&zghz3196);
  KILL(lbits)(&zghz3195);
  KILL(lbits)(&zghz3194);
  KILL(sail_int)(&zghz3193);
  KILL(lbits)(&zghz3192);
  KILL(lbits)(&zghz3191);
  KILL(sail_int)(&zghz3190);
  KILL(lbits)(&zghz3189);
  KILL(lbits)(&zghz3188);
  KILL(sail_int)(&zghz3187);
  KILL(sail_int)(&zghz3186);
  KILL(lbits)(&zghz3185);
  KILL(sail_int)(&zghz3184);
  KILL(sail_int)(&zghz3183);
  KILL(lbits)(&zghz3182);
  KILL(sail_int)(&zghz3181);
  KILL(lbits)(&zghz3180);
  KILL(lbits)(&zghz3179);
  KILL(lbits)(&zghz3178);
  KILL(sail_int)(&zghz3177);
  KILL(sail_int)(&zghz3176);
  KILL(sail_int)(&zghz3175);
  KILL(sail_int)(&zghz3174);
  KILL(sail_int)(&zghz3173);
  KILL(sail_int)(&zghz3172);
  KILL(lbits)(&zghz3171);
  KILL(sail_int)(&zghz3170);
  KILL(lbits)(&zghz3169);
  KILL(lbits)(&zghz3168);
  KILL(sail_int)(&zghz3167);
  KILL(lbits)(&zghz3166);
  KILL(lbits)(&zghz3165);
  KILL(sail_int)(&zghz3164);
  KILL(lbits)(&zghz3163);
  KILL(lbits)(&zghz3162);
  KILL(sail_int)(&zghz3161);
  KILL(lbits)(&zghz3160);
  KILL(lbits)(&zghz3159);
  KILL(sail_int)(&zghz3158);
  KILL(lbits)(&zghz3157);
  KILL(lbits)(&zghz3156);
  KILL(sail_int)(&zghz3155);
  KILL(sail_int)(&zghz3154);
  KILL(lbits)(&zghz3153);
  KILL(sail_int)(&zghz3152);
  KILL(sail_int)(&zghz3151);
  KILL(lbits)(&zghz3150);
  KILL(sail_int)(&zghz3149);
  KILL(lbits)(&zghz3148);
  KILL(lbits)(&zghz3147);
  KILL(sail_int)(&zghz3146);
  KILL(sail_int)(&zghz3145);
  KILL(lbits)(&zghz3144);
  KILL(sail_int)(&zghz3143);
  KILL(lbits)(&zghz3142);
  KILL(lbits)(&zghz3141);
  KILL(sail_int)(&zghz3140);
  KILL(lbits)(&zghz3139);
  KILL(sail_int)(&zghz3137);
  KILL(lbits)(&zghz3136);
  KILL(sail_int)(&zghz3135);
  KILL(sail_int)(&zghz3134);
}

uint64_t sailgen_getCapPerms(struct zCapability zcap)
{
  uint64_t z8zE21;
  uint64_t z2zE124;
  {
    bool z2zE112;
    z2zE112 = zcap.zperm_user0;
    z2zE124 = sailgen_bool_to_bit(z2zE112);
  }
  uint64_t z2zE125;
  {
    bool z2zE113;
    z2zE113 = zcap.zpermit_seal;
    z2zE125 = sailgen_bool_to_bit(z2zE113);
  }
  uint64_t z2zE126;
  {
    bool z2zE114;
    z2zE114 = zcap.zpermit_unseal;
    z2zE126 = sailgen_bool_to_bit(z2zE114);
  }
  uint64_t z2zE127;
  {
    bool z2zE115;
    z2zE115 = zcap.zpermit_execute;
    z2zE127 = sailgen_bool_to_bit(z2zE115);
  }
  uint64_t z2zE128;
  {
    bool z2zE116;
    z2zE116 = zcap.zaccess_system_regs;
    z2zE128 = sailgen_bool_to_bit(z2zE116);
  }
  uint64_t z2zE129;
  {
    bool z2zE117;
    z2zE117 = zcap.zpermit_load_store_cap;
    z2zE129 = sailgen_bool_to_bit(z2zE117);
  }
  uint64_t z2zE130;
  {
    bool z2zE118;
    z2zE118 = zcap.zpermit_load;
    z2zE130 = sailgen_bool_to_bit(z2zE118);
  }
  uint64_t z2zE131;
  {
    bool z2zE119;
    z2zE119 = zcap.zpermit_store_local_cap;
    z2zE131 = sailgen_bool_to_bit(z2zE119);
  }
  uint64_t z2zE132;
  {
    bool z2zE120;
    z2zE120 = zcap.zpermit_load_mutable;
    z2zE132 = sailgen_bool_to_bit(z2zE120);
  }
  uint64_t z2zE133;
  {
    bool z2zE121;
    z2zE121 = zcap.zpermit_store;
    z2zE133 = sailgen_bool_to_bit(z2zE121);
  }
  uint64_t z2zE134;
  {
    bool z2zE122;
    z2zE122 = zcap.zpermit_load_global;
    z2zE134 = sailgen_bool_to_bit(z2zE122);
  }
  uint64_t z2zE135;
  {
    bool z2zE123;
    z2zE123 = zcap.zglobal;
    z2zE135 = sailgen_bool_to_bit(z2zE123);
  }
  uint64_t z3zE69;
  z3zE69 = UINT64_C(0x000);
  z3zE69 = update_fbits(z3zE69, INT64_C(0), z2zE135);
  z3zE69 = update_fbits(z3zE69, INT64_C(1), z2zE134);
  z3zE69 = update_fbits(z3zE69, INT64_C(2), z2zE133);
  z3zE69 = update_fbits(z3zE69, INT64_C(3), z2zE132);
  z3zE69 = update_fbits(z3zE69, INT64_C(4), z2zE131);
  z3zE69 = update_fbits(z3zE69, INT64_C(5), z2zE130);
  z3zE69 = update_fbits(z3zE69, INT64_C(6), z2zE129);
  z3zE69 = update_fbits(z3zE69, INT64_C(7), z2zE128);
  z3zE69 = update_fbits(z3zE69, INT64_C(8), z2zE127);
  z3zE69 = update_fbits(z3zE69, INT64_C(9), z2zE126);
  z3zE69 = update_fbits(z3zE69, INT64_C(10), z2zE125);
  z3zE69 = update_fbits(z3zE69, INT64_C(11), z2zE124);
  z8zE21 = z3zE69;
end_function_113: ;
  return z8zE21;
end_block_exception_114: ;

  return UINT64_C(0xdeadc0de);
}

struct zCapability zghz3212;
struct zCapability zghz3213;

void startup_sailgen_setCapPerms(void)
{


}

struct zCapability sailgen_setCapPerms(struct zCapability zcap, uint64_t zperms)
{
  struct zCapability zghz3212;
  bool z2zE89;
  {
    uint64_t z2zE88;
    z2zE88 = (UINT64_C(1) & (zperms >> INT64_C(11)));
    z2zE89 = sailgen_bit_to_bool(z2zE88);
  }
  bool z2zE91;
  {
    uint64_t z2zE90;
    z2zE90 = (UINT64_C(1) & (zperms >> INT64_C(10)));
    z2zE91 = sailgen_bit_to_bool(z2zE90);
  }
  bool z2zE93;
  {
    uint64_t z2zE92;
    z2zE92 = (UINT64_C(1) & (zperms >> INT64_C(9)));
    z2zE93 = sailgen_bit_to_bool(z2zE92);
  }
  bool z2zE95;
  {
    uint64_t z2zE94;
    z2zE94 = (UINT64_C(1) & (zperms >> INT64_C(8)));
    z2zE95 = sailgen_bit_to_bool(z2zE94);
  }
  bool z2zE97;
  {
    uint64_t z2zE96;
    z2zE96 = (UINT64_C(1) & (zperms >> INT64_C(7)));
    z2zE97 = sailgen_bit_to_bool(z2zE96);
  }
  bool z2zE99;
  {
    uint64_t z2zE98;
    z2zE98 = (UINT64_C(1) & (zperms >> INT64_C(6)));
    z2zE99 = sailgen_bit_to_bool(z2zE98);
  }
  bool z2zE101;
  {
    uint64_t z2zE100;
    z2zE100 = (UINT64_C(1) & (zperms >> INT64_C(5)));
    z2zE101 = sailgen_bit_to_bool(z2zE100);
  }
  bool z2zE103;
  {
    uint64_t z2zE102;
    z2zE102 = (UINT64_C(1) & (zperms >> INT64_C(4)));
    z2zE103 = sailgen_bit_to_bool(z2zE102);
  }
  bool z2zE105;
  {
    uint64_t z2zE104;
    z2zE104 = (UINT64_C(1) & (zperms >> INT64_C(3)));
    z2zE105 = sailgen_bit_to_bool(z2zE104);
  }
  bool z2zE107;
  {
    uint64_t z2zE106;
    z2zE106 = (UINT64_C(1) & (zperms >> INT64_C(2)));
    z2zE107 = sailgen_bit_to_bool(z2zE106);
  }
  bool z2zE109;
  {
    uint64_t z2zE108;
    z2zE108 = (UINT64_C(1) & (zperms >> INT64_C(1)));
    z2zE109 = sailgen_bit_to_bool(z2zE108);
  }
  bool z2zE111;
  {
    uint64_t z2zE110;
    z2zE110 = (UINT64_C(1) & (zperms >> INT64_C(0)));
    z2zE111 = sailgen_bit_to_bool(z2zE110);
  }
  struct zCapability zghz3213;
  zghz3213 = zcap;
  zghz3213.zaccess_system_regs = z2zE97;
  zghz3213.zglobal = z2zE111;
  zghz3213.zperm_user0 = z2zE89;
  zghz3213.zpermit_execute = z2zE95;
  zghz3213.zpermit_load = z2zE101;
  zghz3213.zpermit_load_global = z2zE109;
  zghz3213.zpermit_load_mutable = z2zE105;
  zghz3213.zpermit_load_store_cap = z2zE99;
  zghz3213.zpermit_seal = z2zE91;
  zghz3213.zpermit_store = z2zE107;
  zghz3213.zpermit_store_local_cap = z2zE103;
  zghz3213.zpermit_unseal = z2zE93;
  zghz3212 = zghz3213;
end_function_111: ;
  return zghz3212;
end_block_exception_112: ;
  struct zCapability z8zE45 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  return z8zE45;
}



void finish_sailgen_setCapPerms(void)
{
}

sail_int zghz3214;
sail_int zghz3215;
lbits zghz3216;
sail_int zghz3217;

void startup_sailgen_isCapSealed(void)
{
  CREATE(sail_int)(&zghz3214);
  CREATE(sail_int)(&zghz3215);
  CREATE(lbits)(&zghz3216);
  CREATE(sail_int)(&zghz3217);
}

bool sailgen_isCapSealed(struct zCapability zcap)
{
  bool z8zE23;
  int64_t z2zE87;
  {
    uint64_t z2zE86;
    z2zE86 = zcap.zotype;
    {
      RECREATE(lbits)(&zghz3216);
      CONVERT_OF(lbits, fbits)(&zghz3216, z2zE86, UINT64_C(4) , true);
      RECREATE(sail_int)(&zghz3217);
      sail_signed(&zghz3217, zghz3216);
      z2zE87 = CONVERT_OF(mach_int, sail_int)(zghz3217);
    }
  }
  {
    RECREATE(sail_int)(&zghz3214);
    CONVERT_OF(sail_int, mach_int)(&zghz3214, z2zE87);
    RECREATE(sail_int)(&zghz3215);
    CONVERT_OF(sail_int, mach_int)(&zghz3215, zotype_unsealed);
    z8zE23 = sailgen_neq_int(zghz3214, zghz3215);
  }
end_function_109: ;
  return z8zE23;
end_block_exception_110: ;

  return false;
}



void finish_sailgen_isCapSealed(void)
{
  KILL(sail_int)(&zghz3217);
  KILL(lbits)(&zghz3216);
  KILL(sail_int)(&zghz3215);
  KILL(sail_int)(&zghz3214);
}

sail_int zghz3218;
sail_int zghz3219;
sail_int zghz3220;
sail_int zghz3221;
sail_int zghz3222;
sail_int zghz3223;
sail_int zghz3224;
sail_int zghz3225;
sail_int zghz3226;
sail_int zghz3227;

void startup_sailgen_getCapLength(void)
{
  CREATE(sail_int)(&zghz3218);
  CREATE(sail_int)(&zghz3219);
  CREATE(sail_int)(&zghz3220);
  CREATE(sail_int)(&zghz3221);
  CREATE(sail_int)(&zghz3222);
  CREATE(sail_int)(&zghz3223);
  CREATE(sail_int)(&zghz3224);
  CREATE(sail_int)(&zghz3225);
  CREATE(sail_int)(&zghz3226);
  CREATE(sail_int)(&zghz3227);
}

int64_t sailgen_getCapLength(struct zCapability zc)
{
  int64_t z8zE24;
  struct ztuple_z8z5i64zCz0z5i64z9 z2zE80;
  z2zE80 = sailgen_getCapBounds(zc);
  int64_t z3zE64;
  {
    int64_t zbase;
    zbase = z2zE80.ztup0;
    int64_t ztop;
    ztop = z2zE80.ztup1;
    bool z2zE83;
    {
      bool z2zE82;
      {
        bool z2zE81;
        z2zE81 = zc.ztag;
        z2zE82 = sailgen_not(z2zE81);
      }
      bool z3zE65;
      if (z2zE82) {  z3zE65 = true;  } else {
        {
          RECREATE(sail_int)(&zghz3226);
          CONVERT_OF(sail_int, mach_int)(&zghz3226, ztop);
          RECREATE(sail_int)(&zghz3227);
          CONVERT_OF(sail_int, mach_int)(&zghz3227, zbase);
          z3zE65 = gteq(zghz3226, zghz3227);
        }
      }
      z2zE83 = z3zE65;
    }
    unit z3zE66;
    z3zE66 = sail_assert(z2zE83, "src/cheri_cap_common.sail:688.40-688.41");
    int64_t z2zE84;
    {
      RECREATE(sail_int)(&zghz3223);
      CONVERT_OF(sail_int, mach_int)(&zghz3223, ztop);
      RECREATE(sail_int)(&zghz3224);
      CONVERT_OF(sail_int, mach_int)(&zghz3224, zbase);
      RECREATE(sail_int)(&zghz3225);
      sub_int(&zghz3225, zghz3223, zghz3224);
      z2zE84 = CONVERT_OF(mach_int, sail_int)(zghz3225);
    }
    int64_t z2zE85;
    {
      RECREATE(sail_int)(&zghz3221);
      CONVERT_OF(sail_int, mach_int)(&zghz3221, zcap_len_width);
      RECREATE(sail_int)(&zghz3222);
      pow2(&zghz3222, zghz3221);
      z2zE85 = CONVERT_OF(mach_int, sail_int)(zghz3222);
    }
    {
      RECREATE(sail_int)(&zghz3218);
      CONVERT_OF(sail_int, mach_int)(&zghz3218, z2zE84);
      RECREATE(sail_int)(&zghz3219);
      CONVERT_OF(sail_int, mach_int)(&zghz3219, z2zE85);
      RECREATE(sail_int)(&zghz3220);
      emod_int(&zghz3220, zghz3218, zghz3219);
      z3zE64 = CONVERT_OF(mach_int, sail_int)(zghz3220);
    }
    goto finish_match_105;
  }
case_106: ;
  sail_match_failure("getCapLength");
finish_match_105: ;
  z8zE24 = z3zE64;
end_function_107: ;
  return z8zE24;
end_block_exception_108: ;

  return INT64_C(0xdeadc0de);
}



void finish_sailgen_getCapLength(void)
{
  KILL(sail_int)(&zghz3227);
  KILL(sail_int)(&zghz3226);
  KILL(sail_int)(&zghz3225);
  KILL(sail_int)(&zghz3224);
  KILL(sail_int)(&zghz3223);
  KILL(sail_int)(&zghz3222);
  KILL(sail_int)(&zghz3221);
  KILL(sail_int)(&zghz3220);
  KILL(sail_int)(&zghz3219);
  KILL(sail_int)(&zghz3218);
}

sail_int zghz3228;
sail_int zghz3229;
sail_int zghz3230;
sail_int zghz3231;
lbits zghz3232;
sail_int zghz3233;

void startup_sailgen_inCapBounds(void)
{
  CREATE(sail_int)(&zghz3228);
  CREATE(sail_int)(&zghz3229);
  CREATE(sail_int)(&zghz3230);
  CREATE(sail_int)(&zghz3231);
  CREATE(lbits)(&zghz3232);
  CREATE(sail_int)(&zghz3233);
}

bool sailgen_inCapBounds(struct zCapability zcap, uint64_t zaddr, int64_t zsizze)
{
  bool z8zE25;
  struct ztuple_z8z5i64zCz0z5i64z9 z2zE77;
  z2zE77 = sailgen_getCapBounds(zcap);
  bool z3zE61;
  {
    int64_t zbase;
    zbase = z2zE77.ztup0;
    int64_t ztop;
    ztop = z2zE77.ztup1;
    int64_t za;
    {
      RECREATE(lbits)(&zghz3232);
      CONVERT_OF(lbits, fbits)(&zghz3232, zaddr, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3233);
      sail_unsigned(&zghz3233, zghz3232);
      za = CONVERT_OF(mach_int, sail_int)(zghz3233);
    }
    bool z2zE79;
    {
      RECREATE(sail_int)(&zghz3230);
      CONVERT_OF(sail_int, mach_int)(&zghz3230, za);
      RECREATE(sail_int)(&zghz3231);
      CONVERT_OF(sail_int, mach_int)(&zghz3231, zbase);
      z2zE79 = gteq(zghz3230, zghz3231);
    }
    bool z3zE62;
    if (z2zE79) {
      int64_t z2zE78;
      z2zE78 = (za + zsizze);
      {
        RECREATE(sail_int)(&zghz3228);
        CONVERT_OF(sail_int, mach_int)(&zghz3228, z2zE78);
        RECREATE(sail_int)(&zghz3229);
        CONVERT_OF(sail_int, mach_int)(&zghz3229, ztop);
        z3zE62 = lteq(zghz3228, zghz3229);
      }
    } else {  z3zE62 = false;  }
    z3zE61 = z3zE62;
    goto finish_match_101;
  }
case_102: ;
  sail_match_failure("inCapBounds");
finish_match_101: ;
  z8zE25 = z3zE61;
end_function_103: ;
  return z8zE25;
end_block_exception_104: ;

  return false;
}



void finish_sailgen_inCapBounds(void)
{
  KILL(sail_int)(&zghz3233);
  KILL(lbits)(&zghz3232);
  KILL(sail_int)(&zghz3231);
  KILL(sail_int)(&zghz3230);
  KILL(sail_int)(&zghz3229);
  KILL(sail_int)(&zghz3228);
}

struct zCapability zghz3234;
struct zCapability zghz3235;

void startup_sailgen_clearTagIf(void)
{


}

struct zCapability sailgen_clearTagIf(struct zCapability zcap, bool zcond)
{
  struct zCapability zghz3234;
  bool z2zE76;
  {
    bool z2zE75;
    z2zE75 = zcap.ztag;
    bool z3zE59;
    if (z2zE75) {  z3zE59 = sailgen_not(zcond);  } else {  z3zE59 = false;  }
    z2zE76 = z3zE59;
  }
  struct zCapability zghz3235;
  zghz3235 = zcap;
  zghz3235.ztag = z2zE76;
  zghz3234 = zghz3235;
end_function_99: ;
  return zghz3234;
end_block_exception_100: ;
  struct zCapability z8zE46 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  return z8zE46;
}



void finish_sailgen_clearTagIf(void)
{
}

struct zCapability zghz3236;

void startup_sailgen_clearTagIfSealed(void)
{
}

struct zCapability sailgen_clearTagIfSealed(struct zCapability zcap)
{
  struct zCapability zghz3236;
  bool z2zE74;
  z2zE74 = sailgen_isCapSealed(zcap);
  zghz3236 = sailgen_clearTagIf(zcap, z2zE74);
end_function_97: ;
  return zghz3236;
end_block_exception_98: ;
  struct zCapability z8zE47 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  return z8zE47;
}



void finish_sailgen_clearTagIfSealed(void)
{
}

sail_int zghz3237;
sail_int zghz3238;
sail_int zghz3239;
sail_int zghz3240;

void startup_sailgen_capBoundsEqual(void)
{
  CREATE(sail_int)(&zghz3237);
  CREATE(sail_int)(&zghz3238);
  CREATE(sail_int)(&zghz3239);
  CREATE(sail_int)(&zghz3240);
}

bool sailgen_capBoundsEqual(struct zCapability zc1, struct zCapability zc2)
{
  bool z8zE28;
  struct ztuple_z8z5i64zCz0z5i64z9 z2zE71;
  z2zE71 = sailgen_getCapBounds(zc1);
  bool z3zE54;
  {
    int64_t zbase1;
    zbase1 = z2zE71.ztup0;
    int64_t ztop1;
    ztop1 = z2zE71.ztup1;
    struct ztuple_z8z5i64zCz0z5i64z9 z2zE72;
    z2zE72 = sailgen_getCapBounds(zc2);
    bool z3zE55;
    {
      int64_t zbase2;
      zbase2 = z2zE72.ztup0;
      int64_t ztop2;
      ztop2 = z2zE72.ztup1;
      bool z2zE73;
      {
        RECREATE(sail_int)(&zghz3239);
        CONVERT_OF(sail_int, mach_int)(&zghz3239, zbase1);
        RECREATE(sail_int)(&zghz3240);
        CONVERT_OF(sail_int, mach_int)(&zghz3240, zbase2);
        z2zE73 = eq_int(zghz3239, zghz3240);
      }
      bool z3zE56;
      if (z2zE73) {
        {
          RECREATE(sail_int)(&zghz3237);
          CONVERT_OF(sail_int, mach_int)(&zghz3237, ztop1);
          RECREATE(sail_int)(&zghz3238);
          CONVERT_OF(sail_int, mach_int)(&zghz3238, ztop2);
          z3zE56 = eq_int(zghz3237, zghz3238);
        }
      } else {  z3zE56 = false;  }
      z3zE55 = z3zE56;
      goto finish_match_93;
    }
  case_94: ;
    sail_match_failure("capBoundsEqual");
  finish_match_93: ;
    z3zE54 = z3zE55;
    goto finish_match_91;
  }
case_92: ;
  sail_match_failure("capBoundsEqual");
finish_match_91: ;
  z8zE28 = z3zE54;
end_function_95: ;
  return z8zE28;
end_block_exception_96: ;

  return false;
}



void finish_sailgen_capBoundsEqual(void)
{
  KILL(sail_int)(&zghz3240);
  KILL(sail_int)(&zghz3239);
  KILL(sail_int)(&zghz3238);
  KILL(sail_int)(&zghz3237);
}

struct zCapability zghz3241;
struct zCapability zghz3242;

void startup_sailgen_setCapAddr(void)
{


}

struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 sailgen_setCapAddr(struct zCapability zc, uint64_t zaddr)
{
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z8zE29;
  struct zCapability zghz3241;
  {
    struct zCapability zghz3242;
    zghz3242 = zc;
    zghz3242.zaddress = zaddr;
    zghz3241 = zghz3242;
  }
  bool zrepresentable;
  zrepresentable = sailgen_capBoundsEqual(zc, zghz3241);
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z3zE53;
  z3zE53.ztup0 = zrepresentable;
  z3zE53.ztup1 = zghz3241;
  z8zE29 = z3zE53;
end_function_89: ;
  return z8zE29;
end_block_exception_90: ;
  struct zCapability z8zE49 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z8zE48 = { .ztup0 = false, .ztup1 = z8zE49 };
  return z8zE48;
}



void finish_sailgen_setCapAddr(void)
{
}

lbits zghz3243;
lbits zghz3244;
lbits zghz3245;
lbits zghz3246;
lbits zghz3247;
sail_int zghz3248;
sail_int zghz3249;
lbits zghz3250;

void startup_sailgen_capToString(void)
{
  CREATE(lbits)(&zghz3243);
  CREATE(lbits)(&zghz3244);
  CREATE(lbits)(&zghz3245);
  CREATE(lbits)(&zghz3246);
  CREATE(lbits)(&zghz3247);
  CREATE(sail_int)(&zghz3248);
  CREATE(sail_int)(&zghz3249);
  CREATE(lbits)(&zghz3250);
}

void sailgen_capToString(sail_string *z8zE30, struct zCapability zcap)
{
  int64_t zlen;
  zlen = sailgen_getCapLength(zcap);
  sail_string zlen_str;
  CREATE(sail_string)(&zlen_str);
  {
    uint64_t z2zE70;
    {
      int64_t z2zE69;
      z2zE69 = (zcap_len_width + INT64_C(3));
      {
        RECREATE(sail_int)(&zghz3248);
        CONVERT_OF(sail_int, mach_int)(&zghz3248, z2zE69);
        RECREATE(sail_int)(&zghz3249);
        CONVERT_OF(sail_int, mach_int)(&zghz3249, zlen);
        RECREATE(lbits)(&zghz3250);
        sailgen_to_bits(&zghz3250, zghz3248, zghz3249);
        z2zE70 = CONVERT_OF(fbits, lbits)(zghz3250, true);
      }
    }
    {
      RECREATE(lbits)(&zghz3247);
      CONVERT_OF(lbits, fbits)(&zghz3247, z2zE70, UINT64_C(36) , true);
      string_of_lbits(&zlen_str, zghz3247);
    }
  }
  struct ztuple_z8z5bv32zCz0z5bv33z9 z2zE14;
  z2zE14 = sailgen_getCapBoundsBits(zcap);
  sail_string z3zE50;
  CREATE(sail_string)(&z3zE50);
  {
    uint64_t zbase;
    zbase = z2zE14.ztup0;
    uint64_t ztop;
    ztop = z2zE14.ztup1;
    sail_string ztop_str;
    CREATE(sail_string)(&ztop_str);
    {
      uint64_t z2zE68;
      z2zE68 = (UINT64_C(0b000) << 33) | ztop;
      {
        RECREATE(lbits)(&zghz3246);
        CONVERT_OF(lbits, fbits)(&zghz3246, z2zE68, UINT64_C(36) , true);
        string_of_lbits(&ztop_str, zghz3246);
      }
    }
    sail_string z2zE66;
    CREATE(sail_string)(&z2zE66);
    {
      uint64_t z2zE15;
      z2zE15 = zcap.zaddress;
      {
        RECREATE(lbits)(&zghz3245);
        CONVERT_OF(lbits, fbits)(&zghz3245, z2zE15, UINT64_C(32) , true);
        string_of_lbits(&z2zE66, zghz3245);
      }
    }
    sail_string z2zE67;
    CREATE(sail_string)(&z2zE67);
    {
      sail_string z2zE65;
      CREATE(sail_string)(&z2zE65);
      {
        sail_string z2zE63;
        CREATE(sail_string)(&z2zE63);
        {
          bool z2zE16;
          z2zE16 = zcap.ztag;
          if (z2zE16) {  COPY(sail_string)(&z2zE63, "1 ");  } else {  COPY(sail_string)(&z2zE63, "0 ");  }
        }
        sail_string z2zE64;
        CREATE(sail_string)(&z2zE64);
        {
          sail_string z2zE61;
          CREATE(sail_string)(&z2zE61);
          {
            RECREATE(lbits)(&zghz3244);
            CONVERT_OF(lbits, fbits)(&zghz3244, zbase, UINT64_C(32) , true);
            string_of_lbits(&z2zE61, zghz3244);
          }
          sail_string z2zE62;
          CREATE(sail_string)(&z2zE62);
          {
            sail_string z2zE60;
            CREATE(sail_string)(&z2zE60);
            {
              sail_string z2zE59;
              CREATE(sail_string)(&z2zE59);
              {
                sail_string z2zE58;
                CREATE(sail_string)(&z2zE58);
                {
                  sail_string z2zE57;
                  CREATE(sail_string)(&z2zE57);
                  {
                    sail_string z2zE56;
                    CREATE(sail_string)(&z2zE56);
                    {
                      sail_string z2zE54;
                      CREATE(sail_string)(&z2zE54);
                      {
                        uint64_t z2zE17;
                        z2zE17 = zcap.zotype;
                        {
                          RECREATE(lbits)(&zghz3243);
                          CONVERT_OF(lbits, fbits)(&zghz3243, z2zE17, UINT64_C(4) , true);
                          string_of_lbits(&z2zE54, zghz3243);
                        }
                      }
                      sail_string z2zE55;
                      CREATE(sail_string)(&z2zE55);
                      {
                        sail_string z2zE53;
                        CREATE(sail_string)(&z2zE53);
                        {
                          sail_string z2zE51;
                          CREATE(sail_string)(&z2zE51);
                          {
                            bool z2zE18;
                            z2zE18 = zcap.zglobal;
                            if (z2zE18) {  COPY(sail_string)(&z2zE51, "G ");  } else {
                              COPY(sail_string)(&z2zE51, "- ");
                            }
                          }
                          sail_string z2zE52;
                          CREATE(sail_string)(&z2zE52);
                          {
                            sail_string z2zE49;
                            CREATE(sail_string)(&z2zE49);
                            {
                              bool z2zE19;
                              z2zE19 = zcap.zpermit_load;
                              if (z2zE19) {  COPY(sail_string)(&z2zE49, "R");  } else {
                                COPY(sail_string)(&z2zE49, "-");
                              }
                            }
                            sail_string z2zE50;
                            CREATE(sail_string)(&z2zE50);
                            {
                              sail_string z2zE47;
                              CREATE(sail_string)(&z2zE47);
                              {
                                bool z2zE20;
                                z2zE20 = zcap.zpermit_store;
                                if (z2zE20) {  COPY(sail_string)(&z2zE47, "W");  } else {
                                  COPY(sail_string)(&z2zE47, "-");
                                }
                              }
                              sail_string z2zE48;
                              CREATE(sail_string)(&z2zE48);
                              {
                                sail_string z2zE45;
                                CREATE(sail_string)(&z2zE45);
                                {
                                  bool z2zE21;
                                  z2zE21 = zcap.zpermit_load_store_cap;
                                  if (z2zE21) {  COPY(sail_string)(&z2zE45, "c");  } else {
                                    COPY(sail_string)(&z2zE45, "-");
                                  }
                                }
                                sail_string z2zE46;
                                CREATE(sail_string)(&z2zE46);
                                {
                                  sail_string z2zE43;
                                  CREATE(sail_string)(&z2zE43);
                                  {
                                    bool z2zE22;
                                    z2zE22 = zcap.zpermit_load_mutable;
                                    if (z2zE22) {  COPY(sail_string)(&z2zE43, "m");  } else {
                                      COPY(sail_string)(&z2zE43, "-");
                                    }
                                  }
                                  sail_string z2zE44;
                                  CREATE(sail_string)(&z2zE44);
                                  {
                                    sail_string z2zE41;
                                    CREATE(sail_string)(&z2zE41);
                                    {
                                      bool z2zE23;
                                      z2zE23 = zcap.zpermit_load_global;
                                      if (z2zE23) {  COPY(sail_string)(&z2zE41, "g");  } else {
                                        COPY(sail_string)(&z2zE41, "-");
                                      }
                                    }
                                    sail_string z2zE42;
                                    CREATE(sail_string)(&z2zE42);
                                    {
                                      sail_string z2zE39;
                                      CREATE(sail_string)(&z2zE39);
                                      {
                                        bool z2zE24;
                                        z2zE24 = zcap.zpermit_store_local_cap;
                                        if (z2zE24) {  COPY(sail_string)(&z2zE39, "l ");  } else {
                                          COPY(sail_string)(&z2zE39, "- ");
                                        }
                                      }
                                      sail_string z2zE40;
                                      CREATE(sail_string)(&z2zE40);
                                      {
                                        sail_string z2zE37;
                                        CREATE(sail_string)(&z2zE37);
                                        {
                                          bool z2zE25;
                                          z2zE25 = zcap.zpermit_execute;
                                          if (z2zE25) {  COPY(sail_string)(&z2zE37, "X");  } else {
                                            COPY(sail_string)(&z2zE37, "-");
                                          }
                                        }
                                        sail_string z2zE38;
                                        CREATE(sail_string)(&z2zE38);
                                        {
                                          sail_string z2zE35;
                                          CREATE(sail_string)(&z2zE35);
                                          {
                                            bool z2zE26;
                                            z2zE26 = zcap.zaccess_system_regs;
                                            if (z2zE26) {  COPY(sail_string)(&z2zE35, "a ");  } else {
                                              COPY(sail_string)(&z2zE35, "- ");
                                            }
                                          }
                                          sail_string z2zE36;
                                          CREATE(sail_string)(&z2zE36);
                                          {
                                            sail_string z2zE33;
                                            CREATE(sail_string)(&z2zE33);
                                            {
                                              bool z2zE27;
                                              z2zE27 = zcap.zpermit_seal;
                                              if (z2zE27) {  COPY(sail_string)(&z2zE33, "S");  } else {
                                                COPY(sail_string)(&z2zE33, "-");
                                              }
                                            }
                                            sail_string z2zE34;
                                            CREATE(sail_string)(&z2zE34);
                                            {
                                              sail_string z2zE31;
                                              CREATE(sail_string)(&z2zE31);
                                              {
                                                bool z2zE28;
                                                z2zE28 = zcap.zpermit_unseal;
                                                if (z2zE28) {  COPY(sail_string)(&z2zE31, "U");  } else {
                                                  COPY(sail_string)(&z2zE31, "-");
                                                }
                                              }
                                              sail_string z2zE32;
                                              CREATE(sail_string)(&z2zE32);
                                              {
                                                sail_string z2zE30;
                                                CREATE(sail_string)(&z2zE30);
                                                {
                                                  bool z2zE29;
                                                  z2zE29 = zcap.zperm_user0;
                                                  if (z2zE29) {  COPY(sail_string)(&z2zE30, "0");  } else {
                                                    COPY(sail_string)(&z2zE30, "-");
                                                  }
                                                }
                                                concat_str(&z2zE32, z2zE30, ")");
                                                KILL(sail_string)(&z2zE30);
                                              }
                                              concat_str(&z2zE34, z2zE31, z2zE32);
                                              KILL(sail_string)(&z2zE32);
                                              KILL(sail_string)(&z2zE31);
                                            }
                                            concat_str(&z2zE36, z2zE33, z2zE34);
                                            KILL(sail_string)(&z2zE34);
                                            KILL(sail_string)(&z2zE33);
                                          }
                                          concat_str(&z2zE38, z2zE35, z2zE36);
                                          KILL(sail_string)(&z2zE36);
                                          KILL(sail_string)(&z2zE35);
                                        }
                                        concat_str(&z2zE40, z2zE37, z2zE38);
                                        KILL(sail_string)(&z2zE38);
                                        KILL(sail_string)(&z2zE37);
                                      }
                                      concat_str(&z2zE42, z2zE39, z2zE40);
                                      KILL(sail_string)(&z2zE40);
                                      KILL(sail_string)(&z2zE39);
                                    }
                                    concat_str(&z2zE44, z2zE41, z2zE42);
                                    KILL(sail_string)(&z2zE42);
                                    KILL(sail_string)(&z2zE41);
                                  }
                                  concat_str(&z2zE46, z2zE43, z2zE44);
                                  KILL(sail_string)(&z2zE44);
                                  KILL(sail_string)(&z2zE43);
                                }
                                concat_str(&z2zE48, z2zE45, z2zE46);
                                KILL(sail_string)(&z2zE46);
                                KILL(sail_string)(&z2zE45);
                              }
                              concat_str(&z2zE50, z2zE47, z2zE48);
                              KILL(sail_string)(&z2zE48);
                              KILL(sail_string)(&z2zE47);
                            }
                            concat_str(&z2zE52, z2zE49, z2zE50);
                            KILL(sail_string)(&z2zE50);
                            KILL(sail_string)(&z2zE49);
                          }
                          concat_str(&z2zE53, z2zE51, z2zE52);
                          KILL(sail_string)(&z2zE52);
                          KILL(sail_string)(&z2zE51);
                        }
                        concat_str(&z2zE55, " p:", z2zE53);
                        KILL(sail_string)(&z2zE53);
                      }
                      concat_str(&z2zE56, z2zE54, z2zE55);
                      KILL(sail_string)(&z2zE55);
                      KILL(sail_string)(&z2zE54);
                    }
                    concat_str(&z2zE57, " o:", z2zE56);
                    KILL(sail_string)(&z2zE56);
                  }
                  concat_str(&z2zE58, zlen_str, z2zE57);
                  KILL(sail_string)(&z2zE57);
                }
                concat_str(&z2zE59, " l:", z2zE58);
                KILL(sail_string)(&z2zE58);
              }
              concat_str(&z2zE60, ztop_str, z2zE59);
              KILL(sail_string)(&z2zE59);
            }
            concat_str(&z2zE62, "-", z2zE60);
            KILL(sail_string)(&z2zE60);
          }
          concat_str(&z2zE64, z2zE61, z2zE62);
          KILL(sail_string)(&z2zE62);
          KILL(sail_string)(&z2zE61);
        }
        concat_str(&z2zE65, z2zE63, z2zE64);
        KILL(sail_string)(&z2zE64);
        KILL(sail_string)(&z2zE63);
      }
      concat_str(&z2zE67, " (v:", z2zE65);
      KILL(sail_string)(&z2zE65);
    }
    concat_str(&z3zE50, z2zE66, z2zE67);
    KILL(sail_string)(&z2zE67);
    KILL(sail_string)(&z2zE66);
    KILL(sail_string)(&ztop_str);
    goto finish_match_85;
  }
case_86: ;
  sail_match_failure("capToString");
finish_match_85: ;
  COPY(sail_string)((*(&z8zE30)), z3zE50);
  KILL(sail_string)(&z3zE50);
  KILL(sail_string)(&zlen_str);
end_function_87: ;
  goto end_function_173;
end_block_exception_88: ;
  goto end_function_173;
end_function_173: ;
}



void finish_sailgen_capToString(void)
{
  KILL(lbits)(&zghz3250);
  KILL(sail_int)(&zghz3249);
  KILL(sail_int)(&zghz3248);
  KILL(lbits)(&zghz3247);
  KILL(lbits)(&zghz3246);
  KILL(lbits)(&zghz3245);
  KILL(lbits)(&zghz3244);
  KILL(lbits)(&zghz3243);
}

struct zCapability zghz3251;
lbits zghz3252;
sail_int zghz3253;
lbits zghz3254;
lbits zghz3255;
sail_int zghz3256;

void startup_sailgen_getRepresentableAlignmentMask(void)
{

  CREATE(lbits)(&zghz3252);
  CREATE(sail_int)(&zghz3253);
  CREATE(lbits)(&zghz3254);
  CREATE(lbits)(&zghz3255);
  CREATE(sail_int)(&zghz3256);
}

uint64_t sailgen_getRepresentableAlignmentMask(uint64_t zlen)
{
  uint64_t z8zE31;
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z2zE12;
  z2zE12 = sailgen_setCapBounds(zroot_cap_mem, UINT64_C(0x00000000), zlen);
  uint64_t z3zE48;
  {
    bool zexact;
    zexact = z2zE12.ztup0;
    struct zCapability zghz3251;
    zghz3251 = z2zE12.ztup1;
    int64_t ze;
    {
      uint64_t z2zE13;
      z2zE13 = zghz3251.zE;
      {
        RECREATE(lbits)(&zghz3255);
        CONVERT_OF(lbits, fbits)(&zghz3255, z2zE13, UINT64_C(5) , true);
        RECREATE(sail_int)(&zghz3256);
        sail_unsigned(&zghz3256, zghz3255);
        ze = CONVERT_OF(mach_int, sail_int)(zghz3256);
      }
    }
    {
      RECREATE(lbits)(&zghz3252);
      CONVERT_OF(lbits, fbits)(&zghz3252, UINT64_C(0xFFFFFFFF), UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3253);
      CONVERT_OF(sail_int, mach_int)(&zghz3253, ze);
      RECREATE(lbits)(&zghz3254);
      shiftl(&zghz3254, zghz3252, zghz3253);
      z3zE48 = CONVERT_OF(fbits, lbits)(zghz3254, true);
    }
    goto finish_match_81;
  }
case_82: ;
  sail_match_failure("getRepresentableAlignmentMask");
finish_match_81: ;
  z8zE31 = z3zE48;
end_function_83: ;
  return z8zE31;
end_block_exception_84: ;

  return UINT64_C(0xdeadc0de);
}



void finish_sailgen_getRepresentableAlignmentMask(void)
{
  KILL(sail_int)(&zghz3256);
  KILL(lbits)(&zghz3255);
  KILL(lbits)(&zghz3254);
  KILL(sail_int)(&zghz3253);
  KILL(lbits)(&zghz3252);
}

uint64_t sailgen_getRepresentableLength(uint64_t zlen)
{
  uint64_t z8zE32;
  uint64_t zm;
  zm = sailgen_getRepresentableAlignmentMask(zlen);
  uint64_t z2zE11;
  {
    uint64_t z2zE10;
    z2zE10 = (~(zm) & UINT64_C(0xFFFFFFFF));
    z2zE11 = ((zlen + z2zE10) & UINT64_C(0xFFFFFFFF));
  }
  z8zE32 = (z2zE11 & zm);
end_function_79: ;
  return z8zE32;
end_block_exception_80: ;

  return UINT64_C(0xdeadc0de);
}

struct zCapability zghz3257;
struct zCapability zghz3258;
struct zCapability zghz3259;
lbits zghz3260;
sail_int zghz3261;

void startup_sailgen_doCSetBounds(void)
{



  CREATE(lbits)(&zghz3260);
  CREATE(sail_int)(&zghz3261);
}

struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 sailgen_doCSetBounds(struct zCapability zinput, uint64_t zreq_len)
{
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z8zE33;
  uint64_t znewBase;
  znewBase = zinput.zaddress;
  bool zinBounds;
  {
    int64_t z2zE9;
    {
      RECREATE(lbits)(&zghz3260);
      CONVERT_OF(lbits, fbits)(&zghz3260, zreq_len, UINT64_C(32) , true);
      RECREATE(sail_int)(&zghz3261);
      sail_unsigned(&zghz3261, zghz3260);
      z2zE9 = CONVERT_OF(mach_int, sail_int)(zghz3261);
    }
    zinBounds = sailgen_inCapBounds(zinput, znewBase, z2zE9);
  }
  struct zCapability zghz3257;
  zghz3257 = sailgen_clearTagIfSealed(zinput);
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z2zE6;
  z2zE6 = sailgen_setCapBounds(zghz3257, znewBase, zreq_len);
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z3zE45;
  {
    bool zexact;
    zexact = z2zE6.ztup0;
    struct zCapability zghz3258;
    zghz3258 = z2zE6.ztup1;
    struct zCapability zghz3259;
    {
      bool z2zE7;
      z2zE7 = sailgen_not(zinBounds);
      zghz3259 = sailgen_clearTagIf(zghz3258, z2zE7);
    }
    struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z3zE46;
    z3zE46.ztup0 = zexact;
    z3zE46.ztup1 = zghz3259;
    z3zE45 = z3zE46;
    goto finish_match_75;
  }
case_76: ;
  sail_match_failure("doCSetBounds");
finish_match_75: ;
  z8zE33 = z3zE45;
end_function_77: ;
  return z8zE33;
end_block_exception_78: ;
  struct zCapability z8zE51 = { .zB = UINT64_C(0xdeadc0de), .zE = UINT64_C(0xdeadc0de), .zT = UINT64_C(0xdeadc0de), .zaccess_system_regs = false, .zaddress = UINT64_C(0xdeadc0de), .zglobal = false, .zotype = UINT64_C(0xdeadc0de), .zperm_user0 = false, .zpermit_execute = false, .zpermit_load = false, .zpermit_load_global = false, .zpermit_load_mutable = false, .zpermit_load_store_cap = false, .zpermit_seal = false, .zpermit_store = false, .zpermit_store_local_cap = false, .zpermit_unseal = false, .zreserved = UINT64_C(0), .ztag = false };
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z8zE50 = { .ztup0 = false, .ztup1 = z8zE51 };
  return z8zE50;
}



void finish_sailgen_doCSetBounds(void)
{
  KILL(sail_int)(&zghz3261);
  KILL(lbits)(&zghz3260);
}

struct zCapability zghz3262;
struct zCapability zghz3263;
struct zCapability zghz3264;
struct zCapability zghz3265;
struct zCapability zghz3266;
struct zCapability zghz3267;
struct zCapability zghz3268;

void startup_sailgen_main(void)
{







}

unit sailgen_main(unit z3zE39)
{
  unit z8zE34;
  zTestCap = znull_cap;
  unit z3zE40;
  z3zE40 = UNIT;
  struct zCapability zghz3262;
  zghz3262 = zroot_cap_exe;
  struct zCapability zghz3263;
  zghz3263 = zroot_cap_mem;
  struct zCapability zghz3264;
  zghz3264 = zroot_cap_seal;
  uint64_t zbits;
  zbits = sailgen_capToBits(zTestCap);
  struct zCapability zghz3265;
  {
    bool z2zE5;
    z2zE5 = zTestCap.ztag;
    zghz3265 = sailgen_capBitsToCapability(z2zE5, zbits);
  }
  struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z2zE3;
  z2zE3 = sailgen_doCSetBounds(zTestCap, zTestAddr);
  unit z3zE41;
  {
    bool zexact;
    zexact = z2zE3.ztup0;
    struct zCapability zghz3266;
    zghz3266 = z2zE3.ztup1;
    struct ztuple_z8z5boolzCz0z5structz0zzCapabilityz9 z2zE4;
    z2zE4 = sailgen_setCapAddr(zTestCap, zTestAddr);
    unit z3zE42;
    {
      bool zrepresentable;
      zrepresentable = z2zE4.ztup0;
      struct zCapability zghz3267;
      zghz3267 = z2zE4.ztup1;
      struct ztuple_z8z5bv32zCz0z5bv33z9 zbounds_bits;
      zbounds_bits = sailgen_getCapBoundsBits(zTestCap);
      struct ztuple_z8z5i64zCz0z5i64z9 zbounds;
      zbounds = sailgen_getCapBounds(zTestCap);
      uint64_t zperms;
      zperms = sailgen_getCapPerms(zTestCap);
      struct zCapability zghz3268;
      zghz3268 = sailgen_setCapPerms(zTestCap, zperms);
      sail_string zcap_str;
      CREATE(sail_string)(&zcap_str);
      sailgen_capToString(&zcap_str, zTestCap);
      uint64_t zlen;
      zlen = sailgen_getRepresentableLength(zTestAddr);
      uint64_t zmask;
      zmask = sailgen_getRepresentableAlignmentMask(zTestAddr);
      z3zE42 = UNIT;
      KILL(sail_string)(&zcap_str);
      goto finish_match_71;
    }
  case_72: ;
    sail_match_failure("main");
  finish_match_71: ;
    z3zE41 = z3zE42;
    goto finish_match_69;
  }
case_70: ;
  sail_match_failure("main");
finish_match_69: ;
  z8zE34 = z3zE41;
end_function_73: ;
  return z8zE34;
end_block_exception_74: ;

  return UNIT;
}



void finish_sailgen_main(void)
{
}

struct zCapability zghz3269;

void startup_sailgen_initializze_registers(void)
{
}

unit sailgen_initializze_registers(unit z3zE36)
{
  unit z8zE35;
  struct zCapability zghz3269;
  zghz3269.zB = UINT64_C(0b000000000);
  zghz3269.zE = UINT64_C(0b00000);
  zghz3269.zT = UINT64_C(0b000000000);
  zghz3269.zaccess_system_regs = false;
  zghz3269.zaddress = UINT64_C(0x00000000);
  zghz3269.zglobal = false;
  zghz3269.zotype = UINT64_C(0x0);
  zghz3269.zperm_user0 = false;
  zghz3269.zpermit_execute = false;
  zghz3269.zpermit_load = false;
  zghz3269.zpermit_load_global = false;
  zghz3269.zpermit_load_mutable = false;
  zghz3269.zpermit_load_store_cap = false;
  zghz3269.zpermit_seal = false;
  zghz3269.zpermit_store = false;
  zghz3269.zpermit_store_local_cap = false;
  zghz3269.zpermit_unseal = false;
  zghz3269.zreserved = UINT64_C(0b0);
  zghz3269.ztag = false;
  zTestCap = zghz3269;
  unit z3zE38;
  z3zE38 = UNIT;
  zTestAddr = UINT64_C(0x00000000);
  z8zE35 = UNIT;
end_function_67: ;
  return z8zE35;
end_block_exception_68: ;

  return UNIT;
}



void finish_sailgen_initializze_registers(void)
{
}

void model_init(void)
{
  setup_rts();
  current_exception = sail_new(struct zexception);
  CREATE(zexception)(current_exception);
  throw_location = sail_new(sail_string);
  CREATE(sail_string)(throw_location);
  startup_sailgen_sail_ones();
  startup_sailgen_to_bits();
  startup_sailgen_z8operatorz0zI_uz9();
  startup_sailgen_MAX();
  startup_sailgen_capBitsToEncCapability();
  startup_sailgen_undefined_Capability();
  startup_sailgen_encCapabilityToCapability();
  startup_sailgen_capBitsToCapability();
  startup_sailgen_capToEncCap();
  startup_sailgen_capToBits();
  startup_sailgen_getCapBoundsBits();
  startup_sailgen_getCapBounds();
  startup_sailgen_setCapBounds();
  startup_sailgen_setCapPerms();
  startup_sailgen_isCapSealed();
  startup_sailgen_getCapLength();
  startup_sailgen_inCapBounds();
  startup_sailgen_clearTagIf();
  startup_sailgen_clearTagIfSealed();
  startup_sailgen_capBoundsEqual();
  startup_sailgen_setCapAddr();
  startup_sailgen_capToString();
  startup_sailgen_getRepresentableAlignmentMask();
  startup_sailgen_doCSetBounds();
  startup_sailgen_main();
  startup_sailgen_initializze_registers();
  create_letbind_0();
  create_letbind_1();
  create_letbind_2();
  create_letbind_3();
  create_letbind_4();
  create_letbind_5();
  create_letbind_6();
  create_letbind_7();
  create_letbind_8();
  create_letbind_9();
  create_letbind_10();
  create_letbind_11();
  create_letbind_12();
  create_letbind_13();
  create_letbind_14();
  create_letbind_15();
  create_letbind_16();
  create_letbind_17();
  create_letbind_18();
  create_letbind_19();
  create_letbind_20();
  create_letbind_21();
  create_letbind_22();
  create_letbind_23();
  create_letbind_24();
  create_letbind_25();
  create_letbind_26();
  create_letbind_27();
  create_letbind_28();
  create_letbind_29();
  create_letbind_30();
  sailgen_initializze_registers(UNIT);
}

void model_fini(void)
{
  kill_letbind_30();
  kill_letbind_29();
  kill_letbind_28();
  kill_letbind_27();
  kill_letbind_26();
  kill_letbind_25();
  kill_letbind_24();
  kill_letbind_23();
  kill_letbind_22();
  kill_letbind_21();
  kill_letbind_20();
  kill_letbind_19();
  kill_letbind_18();
  kill_letbind_17();
  kill_letbind_16();
  kill_letbind_15();
  kill_letbind_14();
  kill_letbind_13();
  kill_letbind_12();
  kill_letbind_11();
  kill_letbind_10();
  kill_letbind_9();
  kill_letbind_8();
  kill_letbind_7();
  kill_letbind_6();
  kill_letbind_5();
  kill_letbind_4();
  kill_letbind_3();
  kill_letbind_2();
  kill_letbind_1();
  kill_letbind_0();
  finish_sailgen_sail_ones();
  finish_sailgen_to_bits();
  finish_sailgen_z8operatorz0zI_uz9();
  finish_sailgen_MAX();
  finish_sailgen_capBitsToEncCapability();
  finish_sailgen_undefined_Capability();
  finish_sailgen_encCapabilityToCapability();
  finish_sailgen_capBitsToCapability();
  finish_sailgen_capToEncCap();
  finish_sailgen_capToBits();
  finish_sailgen_getCapBoundsBits();
  finish_sailgen_getCapBounds();
  finish_sailgen_setCapBounds();
  finish_sailgen_setCapPerms();
  finish_sailgen_isCapSealed();
  finish_sailgen_getCapLength();
  finish_sailgen_inCapBounds();
  finish_sailgen_clearTagIf();
  finish_sailgen_clearTagIfSealed();
  finish_sailgen_capBoundsEqual();
  finish_sailgen_setCapAddr();
  finish_sailgen_capToString();
  finish_sailgen_getRepresentableAlignmentMask();
  finish_sailgen_doCSetBounds();
  finish_sailgen_main();
  finish_sailgen_initializze_registers();
  cleanup_rts();
  if (have_exception) {fprintf(stderr, "Exiting due to uncaught exception: %s\n", *throw_location);}
  KILL(zexception)(current_exception);
  sail_free(current_exception);
  KILL(sail_string)(throw_location);
  sail_free(throw_location);
  if (have_exception) {exit(EXIT_FAILURE);}
}



void model_pre_exit()
{
}

int model_main(int argc, char *argv[])
{
  model_init();
  if (process_arguments(argc, argv)) exit(EXIT_FAILURE);
  sailgen_main(UNIT);
  model_fini();
  model_pre_exit();
  return EXIT_SUCCESS;
}

void model_test(void)
{
  for (size_t i = 0; i < SAIL_TEST_COUNT; ++i) {
    model_init();
    printf("Testing %s\n", SAIL_TEST_NAMES[i]);
    SAIL_TESTS[i](UNIT);
    printf("Pass\n");
    model_fini();
  }
}



#ifdef __cplusplus
}
#endif

function doCSetBounds(input: Capability, req_len: CapAddrBits) -> (bool, Capability) = {
  let newBase = input.address;
  let inBounds = inCapBounds(input, newBase, unsigned(req_len));
  let inCap = clearTagIfSealed(input);
  let (exact, newCap) = setCapBounds(inCap, newBase, req_len);
  (exact, clearTagIf(newCap, not(inBounds)))
}

register TestCap : Capability
register TestAddr : CapAddrBits

function main () : unit -> unit = {
  TestCap = null_cap;
  let _exe = root_cap_exe;
  let _mem = root_cap_mem;
  let _seal = root_cap_seal;
  let bits = capToBits(TestCap);
  let cap = capBitsToCapability(TestCap.tag, bits);
  let (exact, cap) = doCSetBounds(TestCap, TestAddr);
  let (representable, cap) = setCapAddr(TestCap, TestAddr);
  let bounds_bits = getCapBoundsBits(TestCap);
  let bounds = getCapBounds(TestCap);
  let perms = getCapPerms(TestCap);
  let new_cap = setCapPerms(TestCap, perms);
  let cap_str = capToString(TestCap);
  let len = getRepresentableLength(TestAddr);
  let mask = getRepresentableAlignmentMask(TestAddr);
}

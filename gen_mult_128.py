#!/usr/bin/env python3
"""gen_mult_128.py -- regenerate mult_128.h for d2base.c

The header is a pure lookup table, ~47 MB, and is therefore NOT kept in
git.  This script is the source of truth; run it to rebuild the header.

    ./gen_mult_128.py > mult_128.h

Contents:
  mult_128[N][46]  entry i is the decimal string of (i+1) * 2^128, so
                   the table covers 2^128 .. N * 2^128.  d2base.c
                   strverscmp()s the input against these to find how
                   many times an unsigned __int128 wrapped.
                   45 digits max + NUL = 46.
  bin_str[16][8]   4-bit nibble -> its 4-character binary string.

FIX 2026-08-30: bin_str[0] read "000" (three characters) where every
other entry is four.  Any zero nibble in the most significant bytes
printed one digit short, so `Bin:` output was WRONG for inputs at or
above 65536 * 2^128 (~2.23e43); `Hex:` was unaffected.  Verified by
patching this single entry and re-running the failing values.
"""
N = 983036          # table entries; must match d2base.c's expectation
WIDTH = 46          # 45 decimal digits + NUL

def main():
   P = 1 << 128
   out = []
   out.append("#ifndef MULT_128_H")
   out.append("#define MULT_128_H")
   out.append("#endif")
   out.append("")
   out.append("static const char mult_128[%d][%d] = {" % (N, WIDTH))

   # Comment the powers of two (index 2^k - 1) as the original did.
   pow_idx = {}
   k, i = 129, 1
   while i < N:
      pow_idx[i] = "2^%d" % k
      k += 1
      i = i * 2 + 1
   pow_idx[0] = "index 0"
   pow_idx[9] = "10*"

   for i in range(N):
      s = '    "%d",' % ((i + 1) * P)
      c = pow_idx.get(i)
      if c:
         s = "%-52s// %s" % (s, c)
      out.append(s)
   out.append("};")
   out.append("")
   out.append("static const char bin_str[16][8] = {")
   out.append('    "0000", "0001", "0010", "0011", "0100", "0101",')
   out.append('    "0110", "0111", "1000", "1001", "1010", "1011",')
   out.append('    "1100", "1101", "1110", "1111"')
   out.append("};")
   print("\n".join(out))

if __name__ == "__main__":
   main()

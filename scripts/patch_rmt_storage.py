#!/usr/bin/env python3
"""Patch LineageOS/victara rmt_storage for Huawei hws8701.

Original binary (LineageOS msm8610-common / victara):
  md5 a7df78129de766e80b5e5995a88101ac
Patched binary:
  md5 ff08966785f9a8420665f1aad26f43db

What is changed:
  1. rmt_storage_open_cb (Thumb file offset 0x3002):
     bypass the Motorola GZFSG handler and serve the pre-opened raw
     /boot/modem_fsg partition like modem_fs1/modem_fs2.
       movs r0, #0 ; nop  (00 20 00 bf)
  2. rmt_storage_rw_iovec_cb (offset 0x2a5e):
     force lseek(fd, offset, SEEK_SET): movs r2, #0 (00 22),
     otherwise the strstr() pointer is used as whence.
  3. rmt_storage_rw_iovec_cb (offset 0x2ae4):
     always take raw read(path) instead of gzread(path):
     b.n 0x2aea (01 e0).

Usage:
  python3 patch_rmt_storage.py input_rmt_storage output_rmt_storage
"""
import hashlib
import sys

ORIG_MD5 = "a7df78129de766e80b5e5995a88101ac"
PATCHED_MD5 = "ff08966785f9a8420665f1aad26f43db"

PATCHES = [
    (0x3002, bytes.fromhex("40f09280"), bytes.fromhex("002000bf")),
    (0x2a5e, bytes.fromhex("20b9"), bytes.fromhex("0022")),
    (0x2ae4, bytes.fromhex("08b1"), bytes.fromhex("01e0")),
]


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__)
        return 2

    src, dst = sys.argv[1], sys.argv[2]
    data = open(src, "rb").read()
    digest = hashlib.md5(data).hexdigest()
    if digest != ORIG_MD5:
        print("Unexpected input md5: %s (expected %s)" % (digest, ORIG_MD5))
        return 1

    patched = bytearray(data)
    for offset, old, new in PATCHES:
        if bytes(patched[offset:offset + len(old)]) != old:
            print("Unexpected bytes at 0x%x: %s" % (offset, patched[offset:offset + len(old)].hex()))
            return 1
        patched[offset:offset + len(new)] = new

    open(dst, "wb").write(patched)
    print("written %s (md5 %s)" % (dst, hashlib.md5(patched).hexdigest()))
    if hashlib.md5(patched).hexdigest() != PATCHED_MD5:
        print("Note: output md5 differs from the reference patched binary")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

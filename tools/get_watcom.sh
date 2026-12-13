#!/bin/sh
# Fetch Watcom C/C++ 11.0c (Win32 host, 32-bit Windows target) into 3rdparty/watcom11c.
# Source: the openwatcom.org archive of Sybase's final 11.0c release (2002-12-21).
set -e
cd "$(dirname "$0")/.."
B=https://openwatcom.org/ftp/archive/11.0c/zips
D=3rdparty/watcom11c
mkdir -p "$D/_zips"
for z in core_all core_binnt core_binw c_binnt c_binw clib_hdr clib_w32 clib_a32; do
  [ -f "$D/_zips/$z.zip" ] || curl -sfL -o "$D/_zips/$z.zip" "$B/$z.zip"
  unzip -qo "$D/_zips/$z.zip" -d "$D"
done
echo "Watcom 11.0c in $D"

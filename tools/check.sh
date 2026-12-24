#!/bin/bash
# tools/check.sh [TEST ...]: the slow checks at once, in parallel parts:
# make test with both compilers (Pascal-built build/cc.img and C-built
# build/cc-c.img), checkself's self-compile, checkdriver, checkcapacity,
# and tools/ccdiff.py on each tests/c/TEST.c named. Logs in build/check/;
# prints what did not pass. make checkcpp and make checkpas are separate.
cd "$(dirname "$0")/.." || exit 1
L=build/check; mkdir -p $L; P="python3 tools/pult.py"
make build/si.img build/siads.img build/cc.img build/cc-c.img build/siprep.img >$L/make 2>&1 || { tail -5 $L/make; exit 1; }
($P test >$L/test 2>&1; echo "rc $?" >>$L/test) &
($P test --cc build/cc-c.img >$L/test-c 2>&1; echo "rc $?" >>$L/test-c) &
($P build cc.c --cc build/cc-c.img -o build/cc-cc.img --same-as build/cc-c.img >$L/self 2>&1; echo "rc $?" >>$L/self) &
(python3 tests/driver.py >$L/driver 2>&1; echo "rc $?" >>$L/driver) &
(python3 tests/capacity.py >$L/capacity 2>&1; echo "rc $?" >>$L/capacity) &
wait
for t in "$@"; do python3 tools/ccdiff.py tests/c/$t.c >$L/ccdiff-$t 2>&1 & done; wait
for f in test test-c self driver capacity; do echo "== $f"; grep -v "^PASS tests" $L/$f; done
for t in "$@"; do echo "== ccdiff $t"; tail -2 $L/ccdiff-$t; done

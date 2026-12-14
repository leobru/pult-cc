# СИ: a C compiler for ПУЛЬТ, forked from the Pascal-autocode translator.
# Every target runs dispak on private volume copies (tools/pult.py).
PULT = python3 tools/pult.py

.PHONY: all baseline selfcheck test clean
all: build/cc.img

build/cc.img: cc.pas tools/togost.c tools/pult.py
	$(PULT) build cc.pas -o $@

# The decompiled source at tag pasauto-92d39cb must rebuild the installed
# May translator except for the words in tests/baseline-diff.txt. Its image
# lacks the 16152/16163 patches, so tests/pascal/sets fails with it.
baseline:
	mkdir -p build
	git show pasauto-92d39cb:cc.pas > build/baseline.pas
	$(PULT) build build/baseline.pas -o build/baseline.img --expect tests/baseline-diff.txt

# cc.pas compiled by build/cc.img must give build/cc.img again.
selfcheck: build/cc.img
	$(PULT) build cc.pas --translator build/cc.img -o build/cc2.img --same-as build/cc.img

test: build/cc.img
	$(PULT) test

clean:
	rm -rf build

# СИ: a C compiler for ПУЛЬТ, forked from the Pascal-autocode translator.
# Every target runs dispak on private volume copies (tools/pult.py).
PULT = python3 tools/pult.py

.PHONY: all baseline test clean
all: build/cc.img

build/cc.img: cc.pas tools/togost.c tools/pult.py
	$(PULT) build cc.pas -o $@

# The decompiled source at tag pasauto-92d39cb must rebuild the installed
# May translator except for the words in tests/baseline-diff.txt.
baseline:
	mkdir -p build
	git show pasauto-92d39cb:cc.pas > build/baseline.pas
	$(PULT) build build/baseline.pas -o build/baseline.img --expect tests/baseline-diff.txt
	$(PULT) test --translator build/baseline.img tests/pascal/*.pas

test: build/cc.img
	$(PULT) test

clean:
	rm -rf build

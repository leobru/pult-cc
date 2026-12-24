# СИ: a C compiler for ПУЛЬТ, forked from the Pascal-autocode translator.
# Every target runs dispak on private volume copies (tools/pult.py).
PULT = python3 tools/pult.py

.PHONY: all baseline test checkdriver checkcapacity checkself checkcpp checkpas clean
all: build/cc.img build/si.img build/siads.img build/siprep.img

build/cc.img: cc.pas tools/togost.c tools/pult.py
	$(PULT) build cc.pas -o $@

# The decompiled source at tag pasauto-92d39cb must rebuild the installed
# May translator except for the words in tests/baseline-diff.txt. Its image
# lacks the 16152/16163 patches, so tests/pascal/sets fails with it.
# СИ: ПАСК from 2248 with the archive file СИТРАН as its default translator
build/si.img: tools/mksi.py
	python3 tools/mksi.py -o $@

# СИАДС: АДСИС with printf and files in place of its Pascal-only parts
build/siads.img: siads.itm tools/mkrt.py
	python3 tools/mkrt.py

# СИПРЕП, the preprocessor, compiled by СИ
build/siprep.img: cpp.c build/cc.img build/si.img build/siads.img
	$(PULT) build cpp.c -o $@

baseline:
	mkdir -p build
	git show pasauto-92d39cb:cc.pas > build/baseline.pas
	$(PULT) build build/baseline.pas -o build/baseline.img --expect tests/baseline-diff.txt

test: build/cc.img build/si.img build/siads.img build/siprep.img
	$(PULT) test

# `си` without СИТРАН, комп overrides, and building СИТРАН inside ПУЛЬТ
checkdriver: build/cc.img build/si.img build/siads.img build/siprep.img
	python3 tests/driver.py

# СИ in C: cc.c is made from cc.pas (tools/p2c.py, then the hand fixes of
# tools/ccfix.py and the functions in C idioms of ccidioms.c); compiled by
# the Pascal-built СИ it must pass the tests, and compiled by itself give
# the same image except the date word
cc.c: cc.pas ccidioms.c tools/p2c.py tools/ccfix.py
	python3 tools/p2c.py
	python3 tools/ccfix.py

build/cc-c.img: cc.c build/cc.img build/si.img build/siads.img
	$(PULT) build cc.c --cc build/cc.img -o $@

checkself: build/cc-c.img build/siprep.img
	$(PULT) test --cc build/cc-c.img
	$(PULT) build cc.c --cc build/cc-c.img -o build/cc-cc.img --same-as build/cc-c.img

# a generated program as large as the compiler's own source
checkcapacity: build/cc.img build/si.img build/siprep.img
	python3 tests/capacity.py

# СИПРЕП's output against v7besm's b6cpp and gcc -E, by tokens
checkcpp: build/siprep.img
	python3 tests/cppcmp.py

# The Pascal-autocode translator in C (pc.c, doc/pascal.md), compiled by the
# C-built СИ (its heap); it must compile Pascal programs as the installed
# КВСЕ does, word for word, and pasauto.pas itself into build/baseline.img
build/pc.img: pc.c build/cc-c.img build/si.img build/siads.img
	$(PULT) build pc.c --cc build/cc-c.img -o $@

checkpas: build/pc.img baseline
	python3 tests/pascmp.py
	$(PULT) build build/baseline.pas --translator build/pc.img -o build/baseline-pc.img --same-as build/baseline.img

clean:
	rm -rf build

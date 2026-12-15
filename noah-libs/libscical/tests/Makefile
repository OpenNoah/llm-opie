# Differential tests of the reconstruction against the vendor libscical.so (run under qemu).
#
#   make -C tests run            build difftest and run it against the vendor library
#   make -C tests run TRIALS=N SEED=S
#
# The vendor machine code runs as is (mapped from the library file, GOT patched from
# got_table.inc). The reconstruction is ../scical_calc.o. Both run on the same random states.

TC      ?= mipsel-linux-
QEMU    ?= qemu-mipsel
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libscical.so
TRIALS  ?= 2000
SEED    ?= 12345

all: difftest

got_table.inc: gen_got.py $(VENDOR)
	python3 gen_got.py $(VENDOR) got_table.inc

../scical_calc.o: ../scical_calc.c ../scical_c.h ../scical_formula.inc ../scical_keytab.inc
	$(MAKE) -C .. scical_calc.o TC=$(TC)

# The reconstruction is compiled with the toolchain defaults (no -mips2; file(1) shows
# MIPS-I). The earlier note that it was "built for mips2 in the test" was stale -- the rule
# below passes no -mips2. qemu-mipsel's FP-compare/branch problem is avoided by linking the
# difftest dynamically (the device is MIPS32; the code is the same source).
scical_calc_t.o: ../scical_calc.c ../scical_c.h ../scical_formula.inc ../scical_keytab.inc
	$(TC)gcc -O2 -fPIC -DQWS -std=gnu99 -w -c ../scical_calc.c -o $@

# Dynamic link on purpose: qemu-mipsel mis-executes FP code in STATIC binaries
# (round 6: FP comparisons return contradictory results -- "ip==7 && ip==0 &&
# ip==-99" all true -- and the formatter loop never terminates; the dynamic
# binary is correct).  The vendor image is mapped by the test itself, so only
# the test binary's own FP behaviour depends on the linking.
SYSROOT ?= $(abspath ../../../../mipseltools-gcc412-lnx26)

difftest: difftest.c got_table.inc scical_calc_t.o
	$(TC)gcc -O1 -std=gnu99 -w -o $@ difftest.c scical_calc_t.o -lm

run: difftest
	$(QEMU) -L $(SYSROOT) -E LD_LIBRARY_PATH=$(SYSROOT)/lib:$(SYSROOT)/mipsel-linux/lib ./difftest $(VENDOR) $(TRIALS) $(SEED)

# ---- MySelfNewLineClass wrap-ctor differential test (C++, dlopen-based) ----
# Unlike difftest (which maps the vendor image and mocks libc/libsciparser), this
# dlopen's BOTH libscical.so files and calls the exported wrap ctor directly, so
# the real libqte QString runs on both sides.  Requirements, all handled below:
#   - link with g++ (the vendor libqte references __cxa_guard_acquire from libstdc++);
#   - LD_LIBRARY_PATH must include the device's QtPalmtop, qt and usr/lib dirs;
#   - LD_PRELOAD the device libfreetype: the vendor libqte calls FT_New_Face etc.
#     but has no DT_NEEDED for libfreetype, so RTLD_NOW would fail to bind it.
# qemu-mipsel stores the QChars byte-swapped (0x6100 for 'a') -- a common-mode
# artefact of the vendor libqte's ascii->unicode conversion under qemu; both
# libraries call the SAME libqte, so the comparison stays apples-to-apples (the
# len field and the raw buffer bytes are what is compared).
FRPROG    ?= $(abspath ../../../../np1501/fullrootfs/mnt/ProgFS)
FRUSR     ?= $(abspath ../../../../np1501/fullrootfs/usr/lib)
OURSLIB   ?= ../libscical.so

msnl_test: msnl_test.c
	$(TC)g++ -O1 -std=gnu99 -w -o $@ $< -ldl

run-msnl: msnl_test
	$(QEMU) -L $(SYSROOT) \
	  -E LD_LIBRARY_PATH=$(FRPROG)/QtPalmtop/lib:$(FRPROG)/qt-2.3.10/lib:$(FRUSR):$(SYSROOT)/lib:$(SYSROOT)/mipsel-linux/lib \
	  -E LD_PRELOAD=$(FRUSR)/libfreetype.so.6.3.16 \
	  ./msnl_test $(VENDOR) $(OURSLIB)

clean:
	rm -f difftest got_table.inc scical_calc_t.o msnl_test

.PHONY: all run run-msnl clean

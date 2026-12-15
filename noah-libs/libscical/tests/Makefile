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

clean:
	rm -f difftest got_table.inc scical_calc_t.o

.PHONY: all run clean

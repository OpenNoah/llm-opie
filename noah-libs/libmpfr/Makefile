# libmpfr.so.1.0.1 (NP1501, JZ4740, MIPS o32): MPFR 2.2.1, unmodified. Used by libgiac, see
# ../../../np1501/notes/55-dms.md.
#
#   make          build libmpfr.so.1.0.1 (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check    compare NEEDED, SONAME, exports and imports with the vendor library (VENDOR=<path>)
#   make cmp      compare the functions with the vendor's
#
# The vendor's copy comes from gcc 3.3.1 (np1501/scripts/build-gcc331.sh builds that compiler), the
# only one of dms's libraries. Without it, or with OLDCC=, gcc 4.1.2 compiles it: same behaviour,
# other code.
#
# upstream/ has the files of the release that this build needs. configure is not run: DEFS is its
# result for --host=mipsel-linux with --with-gmp-build (the GMP internals come from ../libgmp).

TC     ?= mipsel-linux-
OLDCC  ?= $(wildcard ../../../build/gcc331/mipsel-linux-gcc331)
OLDCC_ := $(if $(OLDCC),$(abspath $(OLDCC)),$(TC)gcc)
CFLAGS ?= -O2 -ffloat-store
MPFR    = upstream/mpfr-2.2.1
GMPDIR  = ../libgmp
GMP     = $(GMPDIR)/upstream/gmp-4.1.2
VENDOR ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libmpfr.so.1.0.1
NCMP   ?= ../../../np1501/scripts/ncmp.py
LIB     = libmpfr.so.1.0.1

# The objects in the Makefile.am's order (the vendor's too).
SRC     = exceptions extract uceil_exp2 uceil_log2 ufloor_log2 add add1 add_ui agm \
          clear cmp cmp_abs cmp_si cmp_ui comparisons div_2exp div_2si div_2ui div \
          div_ui dump eq exp10 exp2 exp3 exp frac get_d get_exp get_str init inp_str \
          isinteger isinf isnan isnum const_log2 log mul_2exp mul_2si mul_2ui mul \
          mul_ui neg next out_str const_pi pow pow_si pow_ui print_raw print_rnd_mode \
          random2 random reldiff round_prec set setmax setmin set_d set_dfl_prec \
          set_exp set_rnd set_f set_prc_raw set_prec set_q set_si set_str set_str_raw \
          set_ui set_z sqrt sqrt_ui sub sub1 sub_ui rint ui_div ui_sub urandomb \
          get_z_exp swap factorial cosh sinh tanh acosh asinh atanh atan cmp2 exp_2 \
          asin const_euler cos sin tan fma hypot log1p expm1 log2 log10 ui_pow \
          ui_pow_ui minmax dim copysign gmp_op init2 acos sin_cos set_nan set_inf \
          powerof2 gamma set_ld get_ld cbrt volatile fits_sshort fits_sint fits_slong \
          fits_ushort fits_uint fits_ulong fits_uintmax fits_intmax get_si get_ui zeta \
          cmp_d erf inits inits2 clears sgn check sub1sp version mpn_exp mpfr-gmp \
          mp_clz_tab sum add1sp free_cache si_op cmp_ld set_ui_2exp set_si_2exp set_uj \
          set_sj get_sj get_uj get_z iszero cache sqr int_ceil_log2 isqrt strtofr \
          pow_z logging mulders get_f round_p erfc atan2 subnormal const_catalan root \
          sec csc cot eint sech csch coth round_near_x constant abort_prec_max \
          stack_interface lngamma
OBJS    = $(patsubst %,objs/%.o,$(SRC))

DEFS    = -DHAVE_INTTYPES_H=1 -DHAVE_STDINT_H=1 -DTIME_WITH_SYS_TIME=1 -DHAVE_STDARG=1 \
          -DHAVE_SYS_TIME_H=1 -DHAVE_SETLOCALE=1 -DHAVE_GETTIMEOFDAY=1 -DMPFR_HAVE_FESETROUND=1 \
          -DHAVE_FLOOR=1 -DHAVE_CEIL=1 -DHAVE_ATTRIBUTE_MODE=1 -DHAVE_ALLOCA_H=1
INCS    = -Iobjs -I$(MPFR) -I$(GMPDIR)/mips -I$(GMP) -I$(GMP)/mpn/mips32

all: $(LIB)

$(LIB): $(OBJS) $(GMPDIR)/libgmp.so.3.3.2
	$(TC)gcc -shared -Wl,-soname,libmpfr.so.1 $(OBJS) $(GMPDIR)/libgmp.so.3.3.2 -o $@
	ln -sf $@ libmpfr.so.1
	ln -sf $@ libmpfr.so

$(GMPDIR)/libgmp.so.3.3.2:
	$(MAKE) -C $(GMPDIR) TC=$(TC)

# Compiled in the source directory: mpfr's assertions print __FILE__ without a path.
# mparam.h is mparam_h.in as it is.
objs/mparam.h: $(MPFR)/mparam_h.in
	@mkdir -p objs
	cp $< $@

objs/%.o: $(MPFR)/%.c objs/mparam.h
	cd $(MPFR) && $(OLDCC_) $(DEFS) $(patsubst -I%,-I$(CURDIR)/%,$(INCS)) $(CFLAGS) -fPIC -DPIC \
		-c $*.c -o $(CURDIR)/$@

# The vendor's linker also exported _DYNAMIC here; left out of the comparison.
check: $(LIB)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d $(LIB) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@-diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs $(LIB) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" && $$9!="_DYNAMIC" {print $$9}' | sort > exports.vendor
	@-diff exports.vendor exports.ours && echo "exports: identical ($$(wc -l < exports.ours))"
	@$(TC)readelf -DWs $(LIB) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours && echo "imports: identical ($$(wc -l < imports.ours))"

cmp: $(LIB)
	-python3 $(NCMP) $(VENDOR) $(LIB)

clean:
	rm -rf objs libmpfr.so* dynamic.* exports.* imports.*

.PHONY: all check cmp clean

# libgmp.so.3.3.2 (NP1501, JZ4740, MIPS o32, gcc 4.1.2): GMP 4.1.2, unmodified. Used by libgiac,
# libmpfr, bin/cas and bin/prg, see ../../../np1501/notes/55-dms.md.
#
#   make          build libgmp.so.3.3.2 (needs the MIPS toolchain on PATH, or TC=<prefix>, and m4)
#   make check    compare NEEDED, SONAME, exports and imports with the vendor library (VENDOR=<path>)
#   make cmp      compare the functions with the vendor's
#
# upstream/ has the files of the release that this build needs. configure is not run: mips/ has its
# three outputs for --host=mipsel-linux (config.h, gmp.h, config.m4). gmp-mparam.h is upstream's
# mpn/mips32 one.

TC     ?= mipsel-linux-
M4     ?= m4
CFLAGS ?= -O2
GMP     = upstream/gmp-4.1.2
VENDOR ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libgmp.so.3.3.2
NCMP   ?= ../../../np1501/scripts/ncmp.py
LIB     = libgmp.so.3.3.2

# The objects in configure's order (the vendor's too).
TOP     = assert compat errno extract-dbl insert-dbl memory mp_bpl mp_clz_tab \
          mp_minv_tab mp_set_fns rand randclr randdef randlc randlc2s randlc2x randraw \
          rands randsd randsdui version
MPF     = init init2 set set_ui set_si set_str set_d set_z iset iset_ui iset_si \
          iset_str iset_d clear get_str dump size eq reldiff sqrt random2 inp_str \
          out_str add add_ui sub sub_ui ui_sub mul mul_ui div div_ui cmp cmp_d cmp_ui \
          cmp_si mul_2exp div_2exp abs neg set_q get_d get_d_2exp set_dfl_prec set_prc \
          set_prc_raw get_dfl_prec get_prc ui_div sqrt_ui ceilfloor trunc pow_ui \
          urandomb swap fits_sint fits_slong fits_sshort fits_uint fits_ulong \
          fits_ushort get_si get_ui int_p
MPZ     = abs add add_ui aorsmul aorsmul_i and array_init bin_ui bin_uiui cdiv_q \
          cdiv_q_ui cdiv_qr cdiv_qr_ui cdiv_r cdiv_r_ui cdiv_ui cfdiv_q_2exp \
          cfdiv_r_2exp clear clrbit cmp cmp_d cmp_si cmp_ui cmpabs cmpabs_d cmpabs_ui \
          com cong cong_2exp cong_ui divexact divegcd dive_ui divis divis_ui \
          divis_2exp dump export fac_ui fdiv_q fdiv_q_ui fdiv_qr fdiv_qr_ui fdiv_r \
          fdiv_r_ui fdiv_ui fib_ui fib2_ui fits_sint fits_slong fits_sshort fits_uint \
          fits_ulong fits_ushort gcd gcd_ui gcdext get_d get_d_2exp get_si get_str \
          get_ui getlimbn hamdist import init init2 inp_raw inp_str invert ior iset \
          iset_d iset_si iset_str iset_ui jacobi kronsz kronuz kronzs kronzu lcm \
          lcm_ui lucnum_ui lucnum2_ui millerrabin mod mul mul_2exp mul_si mul_ui \
          n_pow_ui neg nextprime out_raw out_str perfpow perfsqr popcount pow_ui powm \
          powm_ui pprime_p random random2 realloc realloc2 remove root rrandomb scan0 \
          scan1 set set_d set_f set_q set_si set_str set_ui setbit size sizeinbase \
          sqrt sqrtrem sub sub_ui swap tdiv_ui tdiv_q tdiv_q_2exp tdiv_q_ui tdiv_qr \
          tdiv_qr_ui tdiv_r tdiv_r_2exp tdiv_r_ui tstbit ui_pow_ui ui_sub urandomb \
          urandomm xor
MPN     = mp_bases umul add add_1 add_n sub sub_1 sub_n mul_1 addmul_1 submul_1 lshift \
          rshift dive_1 diveby3 divis divrem divrem_1 divrem_2 fib2_ui mod_1 \
          mod_34lsub1 mode1o pre_divrem_1 pre_mod_1 dump mul mul_fft mul_n \
          mul_basecase sqr_basecase random random2 pow_1 rootrem sqrtrem get_str \
          set_str scan0 scan1 popcount hamdist cmp perfsqr bdivmod gcd_1 gcd gcdext \
          tdiv_qr dc_divrem_n sb_divrem_mn jacbase
MPQ     = abs aors canonicalize clear cmp cmp_si cmp_ui div get_d get_den get_num \
          get_str init inp_str inv md_2exp mul neg out_str set set_den set_num set_si \
          set_str set_ui equal set_z set_d set_f swap
PRINTF  = asprintf asprntffuns doprnt doprntf doprnti fprintf obprintf obvprintf \
          obprntffuns printf printffuns snprintf snprntffuns sprintf sprintffuns \
          vasprintf vfprintf vprintf vsnprintf vsprintf
SCANF   = doscan fscanf fscanffuns scanf sscanf sscanffuns vfscanf vscanf vsscanf
OBJS    = $(patsubst %,objs/%.o,$(TOP) \
            $(addprefix mpf/,$(MPF)) \
            $(addprefix mpz/,$(MPZ)) \
            $(addprefix mpn/,$(MPN)) \
            $(addprefix mpq/,$(MPQ)) \
            $(addprefix printf/,$(PRINTF)) \
            $(addprefix scanf/,$(SCANF)))

# Function sources of mpn: MIPS32 assembler, else the generic C ones.
MPN_ASM = $(patsubst $(GMP)/mpn/mips32/%.asm,%,$(wildcard $(GMP)/mpn/mips32/*.asm))
DEFS    = -DHAVE_CONFIG_H -D__GMP_WITHIN_GMP
INCS    = -I$(CURDIR)/mips -I$(CURDIR)/$(GMP) -I$(CURDIR)/$(GMP)/mpn/mips32
# Compiled in the source directory: ASSERT_ALWAYS prints __FILE__ without a path.
COMPILE = cd $(dir $<) && $(TC)gcc $(DEFS) $(INCS) $(CFLAGS) -fPIC -DPIC

all: $(LIB)

$(LIB): $(OBJS)
	$(TC)gcc -shared -Wl,-soname,libgmp.so.3 $(OBJS) -o $@
	ln -sf $@ libgmp.so.3
	ln -sf $@ libgmp.so

$(patsubst %,objs/mpn/%.o,$(MPN_ASM)): objs/mpn/%.o: $(GMP)/mpn/mips32/%.asm mips/config.m4
	@mkdir -p $(dir $@)
	cp mips/config.m4 objs/
	cd objs/mpn && $(M4) $(DEFS) -DOPERATION_$* -DPIC ../../$< > $*.s
	$(TC)gcc $(DEFS) $(CFLAGS) -fPIC -DPIC -c objs/mpn/$*.s -o $@

objs/mpn/mp_bases.o: $(GMP)/mpn/mp_bases.c
	@mkdir -p $(dir $@)
	$(COMPILE) -c $(notdir $<) -o $(CURDIR)/$@

objs/mpn/%.o: $(GMP)/mpn/generic/%.c
	@mkdir -p $(dir $@)
	$(COMPILE) -DOPERATION_$* -c $(notdir $<) -o $(CURDIR)/$@

objs/%.o: $(GMP)/%.c
	@mkdir -p $(dir $@)
	$(COMPILE) -c $(notdir $<) -o $(CURDIR)/$@

check: $(LIB)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d $(LIB) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@-diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs $(LIB) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@-diff exports.vendor exports.ours && echo "exports: identical ($$(wc -l < exports.ours))"
	@$(TC)readelf -DWs $(LIB) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours && echo "imports: identical ($$(wc -l < imports.ours))"

cmp: $(LIB)
	-python3 $(NCMP) $(VENDOR) $(LIB)

clean:
	rm -rf objs libgmp.so* dynamic.* exports.* imports.*

.PHONY: all check cmp clean

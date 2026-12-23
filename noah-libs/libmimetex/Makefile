# libmimetex.so (NP1501, JZ4740, MIPS o32, gcc 4.1.2): mimeTeX 1.64 with the vendor's changes.
# libdms draws its formulas with it, see ../../../np1501/notes/55-dms.md.
#
#   make          build libmimetex.so (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check    compare NEEDED, SONAME, exports and imports with the vendor library (VENDOR=<path>)
#   make cmp      compare the functions with the vendor's
#   make host     build host/libmimetex.so with the host compiler
#
# upstream/ has the unmodified files; they are copied to objs/src and patched there
#   patches/01  the vendor's changes
#   patches/02  ours, no effect on MIPS: overlapping strcpy() calls (wrong formulas on
#               x86-64), a read behind the bitmap

TC       ?= mipsel-linux-
HOSTCC   ?= gcc
CFLAGS   ?= -O0
MIMETEX   = upstream/mimetex-1.64
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libmimetex.so
NCMP     ?= ../../../np1501/scripts/ncmp.py
LIB       = libmimetex.so
PATCHES   = $(sort $(wildcard patches/*.patch))
SRC       = mimetex gifsave

all: $(LIB)
host: host/$(LIB)

objs/src.stamp: $(PATCHES) $(wildcard $(MIMETEX)/*)
	rm -rf objs/src && mkdir -p objs/src
	cp $(MIMETEX)/*.c $(MIMETEX)/*.h objs/src/
	for p in $(PATCHES); do patch -s -d objs/src -p1 < $$p || exit 1; done
	touch $@

objs/mips/%.o: objs/src.stamp
	@mkdir -p $(dir $@)
	$(TC)gcc $(CFLAGS) -w -DAA -fPIC -c objs/src/$*.c -o $@

objs/host/%.o: objs/src.stamp
	@mkdir -p $(dir $@)
	$(HOSTCC) $(CFLAGS) -std=gnu89 -w -DAA -fPIC -c objs/src/$*.c -o $@

$(LIB): $(patsubst %,objs/mips/%.o,$(SRC))
	$(TC)gcc -shared $^ -lm -o $@

host/$(LIB): $(patsubst %,objs/host/%.o,$(SRC))
	@mkdir -p host
	$(HOSTCC) -shared $^ -lm -o $@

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
	rm -rf objs host $(LIB) dynamic.* exports.* imports.*

.PHONY: all host check cmp clean

# libDictEngine.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2): the dictionary
# engines, C.
#
#   make                 build libDictEngine.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check           compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#   make sweep [U="gc nt"]   strict fdiff of all functions, static ones included (or of
#                        those units only) against the vendor
#   make fd F=sym        strict fdiff of one function (exported or static)
#   ... O=DIR            objects, library and outputs in DIR instead of here
#   ... ONLY="gc nt"     link those units only (plus the helpers), whatever SRCS says
#   ... LDX=...              extra link options (a script that puts .bss at the vendor's address, so
#                        that fdiff sees the same offsets)
#
# SRCS has one object per vendor object, in the vendor's link order: .text, .data and .bss of
# the library follow from it. functions.txt has the vendor's address of every function; it
# needs the names of static functions as in the source.
#
# The helper units headword, decode and huffman are ../libNETEngine's sources (the NETEngine
# libraries link the same units, built -O0 there).

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
CFLAGS   ?= -O2 -fPIC -w
CPPFLAGS ?= -I. -I../libNETEngine -I../libpcre
DEPFLAGS  = -MMD -MP
VENDOR   ?= $(LIBDIR)/libDictEngine.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib

O      ?= .
TARGET = $(O)/libDictEngine.so
SRCS   =
SRCS += bxck
SRCS += ee
SRCS += abbrev
SRCS += fjxx
SRCS += grade
SRCS += gc
SRCS += history
SRCS += nt
SRCS += nkb
SRCS += chs
SRCS += wordbook
SRCS += znbdc
SRCS += lmce
SRCS += meta
SRCS += mul
SRCS += nec
SRCS += necadd
SRCS += idiom
SRCS += headword
SRCS += decode
SRCS += huffman
SRCS += std
SRCS += usr
SRCS += xh
SRCS += ct
SRCS += nmd
SRCS += srch
SRCS += clsfy
SRCS += lmec
SRCS += tj
SRCS += ox
SRCS += cb
SRCS += lmdd
SRCS += dictmmap

ifneq ($(ONLY),)
SRCS   = $(ONLY) headword decode huffman
endif
OBJS   = $(addprefix $(O)/,$(addsuffix .o,$(SRCS)))

# These units print Chinese. The vendor's sources were GBK; ours are UTF-8 and the compiler
# converts the string literals. The toolchain's i386 cc1 needs the gconv modules of the
# host-i386 sysroot it was built against for that.
$(O)/fjxx.o $(O)/meta.o $(O)/znbdc.o: CPPFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)

# The order of the functions in most sources is not a natural one: gcc emits them roughly from
# the last to the first, callees before callers, and the vendor's order of code and .rodata
# comes out only like this. The vendor's dictmmap.o was built without unit-at-a-time (its order
# cannot come from it).
$(O)/dictmmap.o: CFLAGS += -fno-unit-at-a-time
LIBS   = -lpcre -lqte -lstdc++ -lm -lgcc_s -lc

all: $(TARGET)

$(O)/%.o: %.c | $(O)
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) $(CPPFLAGS) -c $< -o $@

$(O)/%.o: ../libNETEngine/%.c | $(O)
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) $(CPPFLAGS) -c $< -o $@

-include $(OBJS:.o=.d)

$(O):
	mkdir -p $(O)

$(TARGET): $(OBJS) Makefile
	$(TC)g++ -shared -nodefaultlibs $(LDX) -o $@ $(OBJS) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)

check: $(TARGET)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d $(TARGET) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > $(O)/needed.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > $(O)/needed.vendor
	@diff $(O)/needed.vendor $(O)/needed.ours && echo "NEEDED/SONAME/RPATH: identical"
	@for k in exports:--defined-only imports:-u; do n=$(O)/$${k%%:*}; o=$${k#*:}; \
		$(TC)nm -D $$o $(TARGET) | awk '{print $$(NF-1), $$NF}' | sort -k2 -u > $$n.ours; \
		$(TC)nm -D $$o $(VENDOR) | awk '{print $$(NF-1), $$NF}' | sort -k2 -u > $$n.vendor; \
		cmp -s $$n.vendor $$n.ours && echo "$${n##*/}: identical" || \
		echo "$${n##*/}: $$(comm -23 <(sort $$n.vendor) <(sort $$n.ours) | wc -l) vendor-only, $$(comm -13 <(sort $$n.vendor) <(sort $$n.ours) | wc -l) ours-only"; done

sweep: $(TARGET)
	@TC=$(TC) bash ./sweep.sh $(VENDOR) $(TARGET) $(FDIFF) $(U)

fd: $(TARGET)
	@v=$$(awk '$$3=="$(F)" {print $$1, $$2}' functions.txt); \
	o=$$($(TC)nm -S $(TARGET) | awk '$$4=="$(F)" {print $$1, $$2}'); \
	[ -n "$$v" ] && [ -n "$$o" ] || { echo "$(F): not in functions.txt or not built"; exit 1; }; \
	set -- $$o; FD_ADDR1="$$v" FD_ADDR2="$$1 $$(printf %x $$((0x$$1 + 0x$$2)))" \
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) '$(F)'

clean:
	cd $(O) && rm -f *.o *.d libDictEngine.so needed.* exports.* imports.*

SHELL = /bin/bash
.PHONY: all check sweep fd clean

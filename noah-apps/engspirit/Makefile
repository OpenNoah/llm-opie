# engspirit (宠物创世纪 "Petsworld", English vocabulary pet game) reconstruction.
# An executable over the vendor libraries (libqpe, libqte, libmadplayer, the
# dictionary engine libraries, toolchain libs).
#
#   make            build engspirit (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / imports / exports with the vendor binary
#   make fd F=sym   fdiff one function against the vendor
#
# Flags: every vendor function has an s8 frame pointer and keeps all values on
# the stack, so the vendor built with -O0. There is no .gcc_except_table and
# .eh_frame is 4 bytes (empty), and no typeinfo symbols: -fno-exceptions
# -fno-rtti.
#
# While the reconstruction is partial, the link ignores unresolved symbols
# (PARTIAL=1, the default) so fdiff can compare the functions that exist.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= ../../../np1501/fullrootfs/lib
QTLIBDIR ?= ../../../qt-2.3.10/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O0 -fno-rtti -fno-exceptions -DQWS -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the
# string literals. The toolchain's i386 cc1plus needs the gconv modules of the
# host-i386 sysroot it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
INCPATH   = -I$(OPIEINC) -I$(QTINC) -I$(LIBINC)
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/engspirit
PARTIAL  ?= 1
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

# Source files, in the vendor's link order as far as known (notes 17).
GROUPS = sysset startslots startwin main
OBJS   = $(addsuffix .o,$(GROUPS))
DEPS   = $(OBJS:.o=.d)

# Headers with Q_OBJECT; moc output is compiled as separate objects like the
# vendor's (the *_metaObj_Unloader functions sit in their own TUs after all the
# sources).
MOCGROUPS = sysset startwin
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lopiecore2 -lnmui -lfreetype -lmadplayer -lpthread -lpcre \
       -lDictEngine -ldictDataParser -lspeakword -lqte -lstdc++ -lm -lgcc_s -lc -ldl

ifeq ($(PARTIAL),1)
LINKX = -Wl,--unresolved-symbols=ignore-all
endif

all: engspirit

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

moc_%.o: moc_%.cpp
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

-include $(DEPS)

engspirit: $(OBJS) $(MOCOBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) $(LINKX) -Wl,--no-as-needed \
		-L$(LIBDIR) -L$(SYSLIB) -L$(QTLIBDIR) $(LIBS)

check: engspirit
	@$(TC)readelf -d engspirit | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@readelf -W --dyn-syms engspirit | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms engspirit | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

# Per-unit test build (parallel work): unit_<U>.mk defines U_SRCS (.cpp base
# names) and U_MOC (Q_OBJECT header base names); "make unit U=<U>" links
# engspirit-<U> from just those objects (unresolved symbols ignored) for fdiff.
ifdef U
include unit_$(U).mk
U_OBJS = $(addsuffix .o,$(U_SRCS)) $(addprefix moc_,$(addsuffix .o,$(U_MOC)))
unit: engspirit-$(U)
engspirit-$(U): $(U_OBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(U_OBJS) -Wl,--unresolved-symbols=ignore-all \
		-Wl,--no-as-needed -L$(LIBDIR) -L$(SYSLIB) -L$(QTLIBDIR) $(LIBS)
endif

fd: engspirit
	@FD_DATA=1 bash $(FDIFF) $(VENDOR) engspirit '$(F)'

clean:
	rm -f *.o $(DEPS) moc_*.cpp engspirit needed.* imports.* exports.*

.PRECIOUS: moc_%.cpp

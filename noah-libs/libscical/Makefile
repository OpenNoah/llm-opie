# libscical.so reconstruction (NP1501, JZ4740, MIPS o32, SciCal calculator UI, Qt 2.3.10 / Opie).
#
#   make            build libscical.so (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare exports, NEEDED and imports with the vendor library (VENDOR=<path>)
#
# Link inputs: libsciparser.so and libmadplayer.so are built from the sibling directories.
# The other NEEDED libraries (libqpe, libopiecore2, libnmui) are taken from the vendor
# rootfs copy (VENDORLIB) only to get their SONAME into NEEDED; no symbol is bound to them.
# MOC is the host moc from the Qt 2.3.10 tree.

TC       ?= mipsel-linux-
OPIEDIR  ?= ../..
QTDIR    ?= ../../../qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
CFLAGS   ?= -O2 -fPIC -DQWS -std=gnu99 -w
INCPATH  = -I$(OPIEDIR)/include -I$(QTDIR)/include -I$(OPIEDIR)/library
SCIPDIR  ?= ../libsciparser
MADDIR   ?= ../libmadplayer
VENDORLIB ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
VENDOR   ?= $(VENDORLIB)/libscical.so

GROUPS = mypushbutton nmtagbutton myselfnewline nmqtextview nk2lineedit nk2multilineedit \
	nk2simplecal nk2simplecalimpl nk2scical nk2scicalimpl nk2calculator

# C-level SciCal code (no class headers): scical_calc.c (pure logic, plain C), scical_conv.cpp
# (C++-linkage window entry points) and scical_keys.cpp (Qt side: ScicalProgram, key entry).
CGROUPS = scical_conv scical_keys scical_calc

SRCS = $(addsuffix .cpp,$(GROUPS))
OBJS = $(addsuffix .o,$(GROUPS)) $(addsuffix .o,$(CGROUPS))
# Groups whose header has Q_OBJECT (their .cpp includes the moc output).
MOCGROUPS = nmqtextview nk2lineedit nk2multilineedit nk2simplecal nk2simplecalimpl nk2scical nk2scicalimpl nk2calculator
MOCS = $(addsuffix .moc,$(MOCGROUPS))

all: libscical.so

%.moc: %.h
	$(MOC) $< -o $@

%.o: %.cpp %.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

$(addsuffix .o,$(MOCGROUPS)): $(MOCS)

scical_conv.o scical_keys.o: %.o: %.cpp scical_c.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

scical_calc.o: scical_calc.c scical_c.h scical_formula.inc
	$(TC)gcc $(CFLAGS) -c $< -o $@

# Every object depends on every header: a changed class declaration changes the vtables.
$(OBJS): $(wildcard *.h)

$(SCIPDIR)/libsciparser.so:
	$(MAKE) -C $(SCIPDIR) TC=$(TC) libsciparser.so

$(MADDIR)/libmadplayer.so:
	$(MAKE) -C $(MADDIR) TC=$(TC) libmadplayer.so

# NEEDED order matches the vendor: libqpe, libopiecore2, libsciparser, libmadplayer,
# libpthread, libnmui, libqte, libstdc++, libm, libgcc_s, libc.
libscical.so: $(OBJS) $(SCIPDIR)/libsciparser.so $(MADDIR)/libmadplayer.so
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) \
		-Wl,--no-as-needed \
		$(VENDORLIB)/libqpe.so.1 $(VENDORLIB)/libopiecore2.so.1 \
		-L$(SCIPDIR) -lsciparser -L$(MADDIR) -lmadplayer -lpthread \
		$(VENDORLIB)/libnmui.so.1 \
		-L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

check: libscical.so
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libscical.so | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -DWs libscical.so | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)readelf -DWs libscical.so | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f $(OBJS) $(MOCS) libscical.so needed.* exports.* imports.*

.PHONY: all check clean

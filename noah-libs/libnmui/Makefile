# libnmui.so.1 reconstruction (NP1501, JZ4740, MIPS o32, Qt 2.3.10 / Opie): the file
# browser, save-file dialog and icon-view item widgets used by the vendor applications.
#
#   make            build libnmui.so.1 (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#                   library (VENDOR=<path>)
#   make fd F=sym   strict per-function diff of one function against the vendor
#   make VENDORPATHS=1
#                   build with the Qt headers at the vendor's path (see below)
#
# Translation units, in the vendor's link order (the order of their code in the vendor's
# .text; notes 22). The moc output is compiled as separate objects linked after the
# sources, as in the vendor build (each moc object ends with its static initialiser and
# holds the vtables of its classes, whose key function is className()).

TC       ?= mipsel-linux-
OPIEDIR  ?= ../..
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the string
# literals. The toolchain's i386 cc1plus needs the gconv modules of the host-i386 sysroot
# it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
INCPATH   = -I. -I$(OPIEDIR)/include -I$(OPIEDIR)/library -I$(QTINC)
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnmui.so.1.0.0
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

# The vendor's build trees. The library's RPATH names both lib directories, and
# QValueList's Q_ASSERT carries __FILE__ = $(VENDORQT)/include/qvaluelist.h (one string in
# .rodata).
VENDORQT   = /home/log/gui/np1500/source/qt-2.3.10
VENDOROPIE = /home/log/gui/np1500/source/opie-1.2.0
RPATH     ?= $(VENDORQT)/lib:$(VENDOROPIE)/lib
# VENDORPATHS=1 compiles with QTINC at the vendor's path, so that string (and the .rodata
# layout) match. The path does not exist here: make runs itself again under bwrap in a
# private mount namespace with a tmpfs over /home (the existing /home entries are bound
# back) and our Qt tree bound at $(VENDORQT). Nothing is created on the real filesystem.
VENDORPATHS ?= 0
ifeq ($(VENDORPATHS),1)
QTINC     = $(VENDORQT)/include
endif

GROUPS    = filebrowser nmfilerename nmqiconviewitem nmfiletypeiconset savefiledialog
OBJS      = $(addsuffix .o,$(GROUPS))
# Headers with Q_OBJECT, in the vendor's order of their moc objects.
MOCGROUPS = nmfilebrowser nmfilerename nmsavefiledialog
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))
DEPS      = $(OBJS:.o=.d) $(MOCOBJS:.o=.d)

ifeq ($(VENDORPATHS)/$(VENDORNS),1/)
# Outside the namespace: run the requested goals once, inside it.
GOALS := $(or $(MAKECMDGOALS),all)
.PHONY: $(GOALS)
$(firstword $(GOALS)):
	bwrap --dev-bind / / --tmpfs /home \
		$(foreach d,$(wildcard /home/*),--bind $(d) $(d)) \
		--bind $(abspath $(QTDIR)) $(VENDORQT) \
		$(MAKE) VENDORNS=1 $(GOALS)
$(wordlist 2,$(words $(GOALS)),$(GOALS)):
	@:
else

all: libnmui.so.1

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS)
$(PATHSTAMP):
	@rm -f .paths-*; touch $@

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(DEPS)

$(OBJS) $(MOCOBJS): $(PATHSTAMP)

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc.
libnmui.so.1: $(OBJS) $(MOCOBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) -Wl,-soname,libnmui.so.1 \
		-Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

check: libnmui.so.1
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libnmui.so.1 | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@-diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs libnmui.so.1 | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"
	@$(TC)readelf -DWs libnmui.so.1 | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"

fd: libnmui.so.1
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) libnmui.so.1 '$(F)'

clean:
	rm -f *.o *.d moc_*.cpp libnmui.so.1 dynamic.* exports.* imports.* .paths-*

.PRECIOUS: moc_%.cpp

endif

.PHONY: all check fd clean

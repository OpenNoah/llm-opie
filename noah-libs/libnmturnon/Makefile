# libnmturnon.so.1 reconstruction (NP1501, JZ4740, MIPS o32, Qt 2.3.10 / Opie).
#
#   make            build libnmturnon.so.1 (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#                   library (VENDOR=<path>)
#
# MOC is the host moc from the Qt 2.3.10 tree; the class meta-objects come from it.
# StopMp3 / repeatPlaymp3 / playmp3 / InitMp3 / IsMp3OnIdle / DestroyMp3 are libmadplayer
# symbols: left undefined here, as in the vendor (libmadplayer is not in NEEDED).

TC       ?= mipsel-linux-
OPIEDIR  ?= ../..
QTDIR    ?= ../../../qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
INCPATH  = -I$(OPIEDIR)/include -I$(QTDIR)/include
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnmturnon.so.1

# The vendor's build tree: the library's RPATH names its Qt and Opie lib directories (no
# __FILE__ or other build-tree strings in this library, so no vendor-path build mode).
VENDORQT   = /home/log/gui/np1500/source/qt-2.3.10
VENDOROPIE = /home/log/gui/np1500/source/opie-1.2.0
RPATH     ?= $(VENDORQT)/lib:$(VENDOROPIE)/lib

# The vendor compiles the moc output as separate translation units (8 .comment
# entries, .bss 0x40, the vtables/pmf tables and both staticMetaObject functions
# layout-identical). Audit 2026-12-15 2a verified this; we match it (the moc code
# is no longer #included into the main .cpp).
OBJS = nmturnondisplay.o nmturnonlabel.o moc_nmturnondisplay.o moc_nmturnonlabel.o

all: libnmturnon.so.1

moc_nmturnondisplay.cpp: nmturnondisplay.h
	$(MOC) $< -o $@

moc_nmturnonlabel.cpp: nmturnonlabel.h
	$(MOC) $< -o $@

nmturnondisplay.o: nmturnondisplay.cpp nmturnondisplay.h nmturnonlabel.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

nmturnonlabel.o: nmturnonlabel.cpp nmturnonlabel.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

moc_nmturnondisplay.o: moc_nmturnondisplay.cpp nmturnondisplay.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

moc_nmturnonlabel.o: moc_nmturnonlabel.cpp nmturnonlabel.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc.
libnmturnon.so.1: $(OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,-soname,libnmturnon.so.1 \
		-Wl,-rpath,$(RPATH) -L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

check: libnmturnon.so.1
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libnmturnon.so.1 | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs libnmturnon.so.1 | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)readelf -DWs libnmturnon.so.1 | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f $(OBJS) moc_nmturnondisplay.cpp moc_nmturnonlabel.cpp libnmturnon.so.1 dynamic.* needed.* exports.* imports.*

.PHONY: all check clean

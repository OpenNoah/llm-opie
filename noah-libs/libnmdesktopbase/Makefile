# libnmdesktopbase.so.1 reconstruction (NP1501, JZ4740, MIPS o32, Qt 2.3.10 / Opie).
#
#   make            build libnmdesktopbase.so.1 (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#                   library (VENDOR=<path>)
#
# MOC is the host moc from the Qt 2.3.10 tree; the class meta-object comes from it.

TC       ?= mipsel-linux-
OPIEDIR  ?= ../..
QTDIR    ?= ../../../qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
INCPATH  = -I$(OPIEDIR)/include -I$(QTDIR)/include
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnmdesktopbase.so.1

# The vendor's build tree: the library's RPATH names its Qt and Opie lib directories (no
# __FILE__ or other build-tree strings in this library, so no vendor-path build mode).
VENDORQT   = /home/log/gui/np1500/source/qt-2.3.10
VENDOROPIE = /home/log/gui/np1500/source/opie-1.2.0
RPATH     ?= $(VENDORQT)/lib:$(VENDOROPIE)/lib

all: libnmdesktopbase.so.1

nmdesktopbase.moc: nmdesktopbase.h
	$(MOC) $< -o $@

nmdesktopbase.o: nmdesktopbase.cpp nmdesktopbase.h nmdesktopbase.moc
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc.
libnmdesktopbase.so.1: nmdesktopbase.o
	$(TC)g++ -shared -nodefaultlibs -o $@ $< -Wl,-soname,libnmdesktopbase.so.1 \
		-Wl,-rpath,$(RPATH) -L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

check: libnmdesktopbase.so.1
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libnmdesktopbase.so.1 | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs libnmdesktopbase.so.1 | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)readelf -DWs libnmdesktopbase.so.1 | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f nmdesktopbase.o nmdesktopbase.moc libnmdesktopbase.so.1 dynamic.* needed.* exports.* imports.*

.PHONY: all check clean

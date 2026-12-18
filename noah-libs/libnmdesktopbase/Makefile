# libnmdesktopbase.so.1 reconstruction (NP1501, JZ4740, MIPS o32, Qt 2.3.10 / Opie).
#
#   make            build libnmdesktopbase.so.1 (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare exports, NEEDED and imports with the vendor library (VENDOR=<path>)
#
# MOC is the host moc from the Qt 2.3.10 tree; the class meta-object comes from it.

TC       ?= mipsel-linux-
OPIEDIR  ?= ../..
QTDIR    ?= ../../../qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
INCPATH  = -I$(OPIEDIR)/include -I$(QTDIR)/include
VENDOR   ?= libnmdesktopbase.so.1.vendor

all: libnmdesktopbase.so.1

nmdesktopbase.moc: nmdesktopbase.h
	$(MOC) $< -o $@

nmdesktopbase.o: nmdesktopbase.cpp nmdesktopbase.h nmdesktopbase.moc
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc.
libnmdesktopbase.so.1: nmdesktopbase.o
	$(TC)g++ -shared -nodefaultlibs -o $@ $< -Wl,-soname,libnmdesktopbase.so.1 \
		-L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

check: libnmdesktopbase.so.1
	@$(TC)readelf -d libnmdesktopbase.so.1 | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -DWs libnmdesktopbase.so.1 | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)readelf -DWs libnmdesktopbase.so.1 | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f nmdesktopbase.o nmdesktopbase.moc libnmdesktopbase.so.1 needed.* exports.* imports.*

.PHONY: all check clean

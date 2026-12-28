# librecorder.so.1 reconstruction (NP1501, JZ4740, MIPS o32).
#
# Needs the NP1501 MIPS toolchain on PATH (mipsel-linux-gcc 4.1.2), or set TC to its
# prefix. QTLIBDIR points at the tree libqte (only used to link the vendor NEEDED list).
#
#   make            build librecorder.so.1
#   make check      compare exports, NEEDED and imports with the vendor library (VENDOR=...)

TC      ?= mipsel-linux-
CFLAGS  ?= -O0 -fPIC -Wall -Wno-unused
QTLIBDIR ?= ../../../qt-2.3.10/lib
VENDOR  ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/librecorder.so.1

all: librecorder.so.1

librecorder.o: librecorder.c
	$(TC)gcc $(CFLAGS) -c $< -o $@

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc.
librecorder.so.1: librecorder.o
	$(TC)g++ -shared -nodefaultlibs -o $@ $< -Wl,-soname,librecorder.so.1 \
		-L$(QTLIBDIR) -lqte -lstdc++ -lm -lgcc_s -lc

check: librecorder.so.1
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d librecorder.so.1 | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -DWs librecorder.so.1 | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)readelf -DWs librecorder.so.1 | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical"

clean:
	rm -f librecorder.o librecorder.so.1 needed.ours needed.vendor exports.ours exports.vendor imports.ours imports.vendor

.PHONY: all check clean

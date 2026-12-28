# libsciparser.so reconstruction (NP1501, JZ4740, MIPS o32, SciCal expression parser).
#
#   make            build libsciparser.so (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare exports, NEEDED and imports with the vendor library (VENDOR=<path>)
#
# The soname is libsciparser.so: libscical's NEEDED entry is unversioned, so the name matches.

TC       ?= mipsel-linux-
QTDIR    ?= ../../../qt-2.3.10
CC       = $(TC)gcc
CFLAGS   ?= -O2 -fPIC -w
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libsciparser.so

all: libsciparser.so

sciparser.o: sciparser.c sciparser.h
	$(CC) $(CFLAGS) -c $< -o $@

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc (the vendor
# also lists libqte and libstdc++, which it does not call; kept so NEEDED matches).
libsciparser.so: sciparser.o
	$(TC)g++ -shared -nodefaultlibs -o $@ $< -Wl,-soname,libsciparser.so \
		-L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

check: libsciparser.so
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libsciparser.so | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -DWs libsciparser.so | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)readelf -DWs libsciparser.so | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f sciparser.o libsciparser.so needed.* exports.* imports.*

.PHONY: all check clean

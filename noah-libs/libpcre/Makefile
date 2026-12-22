# libpcre.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2): unmodified upstream
# PCRE 6.3 (15-Aug-2005), see ../../../np1501/notes/23-libpcre.md.
#
#   make                 build libpcre.so (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check           compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#                        library (VENDOR=<path>)
#   make fd F=sym        strict per-function diff of one function against the vendor
#   make chartables      regenerate pcre_chartables.c with upstream dftables (host cc,
#                        C locale); the committed file is that output and matches the
#                        vendor's _pcre_default_tables byte for byte
#
# Sources: the upstream files the library build reads (pcre_*.c, pcre_internal.h, ucp*.{c,h},
# dftables.c, LICENCE, AUTHORS), unchanged. config.h = upstream config.in with HAVE_MEMMOVE
# and HAVE_STRERROR set to 1 as configure does; pcre.h = pcre.in with the version filled in.
# No pcreposix, no C++ wrapper (the vendor has neither).
#
# The vendor built the C sources as a Qt project: every symbol is exported (no libtool
# export list), and it was linked by g++ against libqte with the Qt lib directory as RPATH,
# without a SONAME. Nothing from libqte or libstdc++ is used; they are NEEDED only.

TC       ?= mipsel-linux-
CC       := $(TC)gcc
CXX      := $(TC)g++
HOSTCC   ?= cc
QTDIR    ?= ../../../qt-2.3.10
CFLAGS   ?= -O2 -fPIC
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libpcre.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib

# Upstream Makefile.in order (= the vendor's .text order).
SRC  = chartables compile config dfa_exec exec fullinfo get globals info maketables \
       ord2utf8 printint refcount study tables try_flipped ucp_findchar valid_utf8 \
       version xclass
OBJS = $(addprefix pcre_,$(addsuffix .o,$(SRC)))

all: libpcre.so

pcre_%.o: pcre_%.c config.h pcre.h pcre_internal.h
	$(CC) $(CFLAGS) -DHAVE_CONFIG_H -I. -c $< -o $@

pcre_ucp_findchar.o: ucp_findchar.c ucp.h ucpinternal.h ucptable.c

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc.
libpcre.so: $(OBJS)
	$(CXX) -shared -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

chartables: dftables.c config.h pcre.h pcre_internal.h pcre_maketables.c
	$(HOSTCC) -DHAVE_CONFIG_H -I. -o dftables dftables.c
	LC_ALL=C ./dftables pcre_chartables.c
	rm -f dftables

check: libpcre.so
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libpcre.so | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@-diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs libpcre.so | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"
	@$(TC)readelf -DWs libpcre.so | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"

fd: libpcre.so
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) libpcre.so '$(F)'

clean:
	rm -f *.o libpcre.so dftables dynamic.* exports.* imports.*

.PHONY: all check fd chartables clean

# SciCal (NP1501) reconstruction. The executable is a shim over the vendor libscical.
#
#   make            build SciCal (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED and the undefined imports with the vendor binary
#
# LIBDIR holds the vendor libraries that SciCal links against (libqpe, libscical, ...).
# By default it is the vendor rootfs copy in the workspace.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
QTLIBDIR ?= ../../../qt-2.3.10/lib
QTDIR    ?= ../../../qt-2.3.10
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w -I$(QTDIR)/include
VENDOR   ?= SciCal.vendor

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lopiecore2 -lsciparser -lmadplayer -lpthread -lnmui -lscical \
       -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc

all: SciCal

main.o: main.cpp
	$(TC)g++ $(CXXFLAGS) -c $< -o $@

SciCal: main.o
	$(TC)g++ -nodefaultlibs -o $@ $< -Wl,--no-as-needed -L$(LIBDIR) -L$(QTLIBDIR) $(LIBS) -Wl,--as-needed

check: SciCal
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d SciCal | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -DWs SciCal | awk 'NR>2 && $$8=="UND" {print $$NF}' | sort > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" {print $$NF}' | sort > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f main.o SciCal needed.* imports.*

.PHONY: all check clean

# VLE (电学实验室, virtuallab suite) reconstruction. An executable over the
# vendor libraries (libqpe, libnmui, libnm, libmadplayer, libqte, libfreetype,
# toolchain libs), like the rmanager/SciCal apps.
#
#   make            build VLE (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / imports / exports with the vendor binary
#
# Flags note: the vendor VLE HAS exception tables (.gcc_except_table 13,940 B;
# _Unwind_Resume landing pads inside main @0x51ba14) but NO typeinfo symbols →
# exceptions ON, -fno-rtti (unlike the libqpe spec's -fno-exceptions).
#
# VENDOR defaults to the vendor firmware binary; pass VENDOR=... to override.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
QTLIBDIR ?= ../../../qt-2.3.10/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
CXXFLAGS ?= -O2 -fno-rtti -DQWS -w
INCPATH   = -I$(OPIEINC) -I$(QTINC)
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/VLE

# Round 1: main.cpp only (the integrity gate + createDefautDir + globals +
# dispatch skeleton with VLMainWnd/VLEMainWindow stubs). Extend as classes
# are reconstructed.
GROUPS =
SRCS   = $(addsuffix .cpp,$(GROUPS))
OBJS   = $(addsuffix .o,$(GROUPS)) main.o

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lnmui -lpthread -lfreetype -lnm -lmadplayer -lqte -lstdc++ -lm -lgcc_s -lc

all: VLE

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

main.o: main.cpp

VLE: $(OBJS)
	$(TC)g++ -nodefaultlibs -rdynamic -o $@ $(OBJS) -Wl,--no-as-needed -L$(LIBDIR) -L$(QTLIBDIR) $(LIBS) -Wl,--as-needed

check: VLE
	@$(TC)readelf -d VLE | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -DWs VLE | awk 'NR>2 && $$8=="UND" {print $$NF}' | sort > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" {print $$NF}' | sort > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"
	@$(TC)readelf -DWs VLE | awk 'NR>2 && $$8!="UND" && $$5!="LOCAL" {print $$NF}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" && $$5!="LOCAL" {print $$NF}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"

clean:
	rm -f $(OBJS) VLE needed.* imports.* exports.*

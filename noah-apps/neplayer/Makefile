# neplayer (NP1501's player of .nwf animations) reconstruction. An executable over the
# player's libraries (libAbstractLayer, libNeplayerEngine, libnflash_ctrl, ...).
#
#   make            build neplayer (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / RPATH / imports / exports with the vendor binary
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#   make LIBCHSHW=  link without libchshw, which the vendor names but does not use
#
# Flags: -O2; no .gcc_except_table, .eh_frame is 4 bytes and there are no typeinfo
# symbols: -fno-exceptions -fno-rtti. Unlike most of the libraries it was built with -DQWS.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= ../../../np1501/fullrootfs/lib
USRLIB   ?= ../../../np1501/fullrootfs/usr/lib
QTDIR    ?= ../../../qt-2.3.10
QTLIBDIR ?= $(QTDIR)/lib
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
NLIBS     = ../../noah-libs
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
CFLAGS   ?= -O2 -w
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/neplayer
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
INCPATH   = -I. -I$(NLIBS)/libNeplayerEngine -I$(NLIBS)/libNMqHWInput -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP

# One object per vendor object, in the vendor's order.
GROUPS    = main nflashplay fillblank wordtaxis hintwnd popkeyboard
MOCGROUPS = nflashplay fillblank wordtaxis popkeyboard
# The protection of the movies: C objects built by gcc 3.3.1 (the vendor's .comment says so).
# np1501/scripts/build-gcc331.sh builds that compiler; without it (or with OLDCC=) gcc 4.1.2
# compiles them: same behaviour, other code.
CGROUPS   = noahplay noahplaymips noahplayprog d3des
OLDCC    ?= $(wildcard ../../../build/gcc331/mipsel-linux-gcc331)

OBJS    = $(addsuffix .o,$(GROUPS))
MOCOBJS = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))
COBJS   = $(addsuffix .o,$(CGROUPS))

# NEEDED order matches the vendor binary.
LIBCHSHW ?= -lchshw
LIBS = -lqpe -lnmui $(LIBCHSHW) -lfreetype -lAbstractLayer -lnepexam -lNeplayerEngine -lnflash_ctrl \
       -lnflash_nor_ctrl -lNepStudyWords -lOSAL -lGetRandomWordListEngine -lDictEngine -lpcre \
       -lspeakword -lNMqHWInput -lrecorder -lqte -lstdc++ -lm -lgcc_s -lc -ldl

all: neplayer

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

%.o: %.c
ifneq ($(OLDCC),)
	$(abspath $(OLDCC)) -O2 -c $< -o $@
else
	$(TC)gcc $(CFLAGS) -c $< -o $@
endif

noahplay.o noahplaymips.o noahplayprog.o: noahplay.h noahtables.h
noahplayprog.o d3des.o: d3des.h

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d) $(MOCOBJS:.o=.d)

neplayer: $(OBJS) $(MOCOBJS) $(COBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) $(COBJS) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTLIBDIR) $(LIBS)

check: neplayer
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d neplayer | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d neplayer | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms neplayer | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms neplayer | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

fd: neplayer
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) neplayer '$(F)'

clean:
	rm -f *.o *.d moc_*.cpp neplayer needed.* rpath.* imports.* exports.*

.PRECIOUS: moc_%.cpp

.PHONY: all check fd clean

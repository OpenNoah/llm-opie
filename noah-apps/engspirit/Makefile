# engspirit (宠物创世纪 "Petsworld", English vocabulary pet game) reconstruction.
# An executable over the vendor libraries (libqpe, libqte, libmadplayer, the
# dictionary engine libraries, toolchain libs).
#
#   make            build engspirit (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / imports / exports with the vendor binary
#   make fd F=sym   fdiff one function against the vendor
#   make VENDORPATHS=1
#                   build with the Qt headers at the vendor's path (see below)
#
# Flags: every vendor function has an s8 frame pointer and keeps all values on
# the stack, so the vendor built with -O0. There is no .gcc_except_table and
# .eh_frame is 4 bytes (empty), and no typeinfo symbols: -fno-exceptions
# -fno-rtti.
#
# PARTIAL=1 makes the link ignore unresolved symbols (for test builds of an
# incomplete source set); the full build needs none.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= ../../../np1501/fullrootfs/lib
QTLIBDIR ?= ../../../qt-2.3.10/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O0 -fno-rtti -fno-exceptions -DQWS -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the
# string literals. The toolchain's i386 cc1plus needs the gconv modules of the
# host-i386 sysroot it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
# libDictEngine: nkbengine.h (sysdict.cpp).
DICTLIBS ?= ../../noah-libs
INCPATH   = -I$(OPIEINC) -I$(QTINC) -I$(LIBINC) -I$(DICTLIBS)/libDictEngine
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/engspirit
PARTIAL  ?= 0
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

# The vendor's Qt/Embedded tree. The binary's RPATH names its lib directory,
# and QValueList's Q_ASSERTs carry __FILE__ = <this>/include/qvaluelist.h
# (21 strings in .rodata).
VENDORQT  = /home/1500/source/np1500_sdk/qt-2.3.10
RPATH    ?= $(VENDORQT)/lib
# VENDORPATHS=1 compiles with QTINC at the vendor's path, so those strings
# (and the .rodata layout) match. The path does not exist here: make runs
# itself again under bwrap in a private mount namespace with a tmpfs over
# /home (the existing /home entries are bound back) and our Qt tree bound at
# $(VENDORQT). Nothing is created on the real filesystem.
VENDORPATHS ?= 0
ifeq ($(VENDORPATHS),1)
QTINC     = $(VENDORQT)/include
endif

# Source files, in the vendor's link order (the order of their code in the
# vendor's .text and of their .pdr records, notes 17). src/QScreenWindows.cpp
# is in src/ because the vendor's debug printf prints that __FILE__.
# qlistonly stands in for a vendor object with no code or data of its own
# (see qlistonly.cpp).
GROUPS = src/QScreenWindows mapitems maze inifile respack resbase consumeobj \
         decorateobj equipobj hospital shop ressave ressbinfile backpack \
         mainerasewnd eraserwordview eraserbasview mainlinewnd linewordview \
         gamelineview basegamewindow wordview gamebaseview basketgame baswordview \
         gamebasview drumroll drumwnd gamemusiclist colortextchain timeinfochain \
         musicianwnd qpianokey mybutton mypopmenu petrole newcreate randtrigger \
         sysset startwin room npcdialog balancewnd main qtextformat qlistonly \
         qpetsoundplayer qpetcontentratiobtn graph qpetfightanswerdata \
         qmydatabase qpettasklist qpetnwfplayer librarywnd wordgamewnd \
         formatstring nsrfile lsrfile wordqueue wqwindows exefuncpoint sysdict \
         cwjlendian cwjlfileio cwjldictfile cwjlheadinfo cwjldirtable cwjlaz \
         cwjlliju cwjlword cwjlpic cwjldictapi
OBJS   = $(addsuffix .o,$(GROUPS))
DEPS   = $(OBJS:.o=.d)

# Headers with Q_OBJECT, in the vendor's order of their moc TUs. The moc output
# is compiled as separate objects linked after all the sources, like the
# vendor's (each moc TU ends with its *_metaObj_Unloader static object).
MOCGROUPS = QScreenWindows hospital shop backpack mainerasewnd eraserwordview \
            eraserbasview mainlinewnd linewordview gamelineview basegamewindow \
            wordview gamebaseview basketgame baswordview gamebasview drumroll \
            drumwnd musicianwnd qpianokey mybutton mypopmenu petrole randtrigger \
            sysset startwin newcreate room npcdialog balancewnd qpetcontentratiobtn \
            graph qpettasklist librarywnd wordgamewnd wordqueue wqwindows \
            exefuncpoint
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lopiecore2 -lnmui -lfreetype -lmadplayer -lpthread -lpcre \
       -lDictEngine -ldictDataParser -lspeakword -lqte -lstdc++ -lm -lgcc_s -lc -ldl

ifeq ($(PARTIAL),1)
LINKX = -Wl,--unresolved-symbols=ignore-all
endif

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

all: engspirit

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS)
$(PATHSTAMP):
	@rm -f .paths-*; touch $@

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

moc_%.o: moc_%.cpp
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

-include $(DEPS)

$(OBJS) $(MOCOBJS): $(PATHSTAMP)

engspirit: $(OBJS) $(MOCOBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) $(LINKX) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(SYSLIB) -L$(QTLIBDIR) $(LIBS)

check: engspirit
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d engspirit | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@readelf -W --dyn-syms engspirit | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms engspirit | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

fd: engspirit
	@FD_DATA=1 bash $(FDIFF) $(VENDOR) engspirit '$(F)'

clean:
	rm -f *.o src/*.o $(DEPS) moc_*.cpp engspirit needed.* imports.* exports.* .paths-*

.PRECIOUS: moc_%.cpp

endif

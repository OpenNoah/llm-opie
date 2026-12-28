# ChineseSearch (语文搜学, search for Chinese lessons) reconstruction. An executable over the
# vendor libraries (libqpe, libqte, libnmui, libTxtView, the TTS, capture-word and
# dictionary-query libraries).
#
#   make            build ChineseSearch (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / RPATH / imports / exports with the vendor binary
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#   make VENDORPATHS=1
#                   build with the Qt headers at the vendor's path (see below)
#
# The vendor built the app from its own directory with the shared sources of the search
# apps (HandBookcase, ChineseSearch, WikipediaSearch) in ../nk2public/src (the NK2 widget
# framework, the Qt 2.3.10 rich-text engine copy) and ../WikiHandPublic/src (the result
# browser and the data-pack views); so does this tree (same layout, so the __FILE__
# strings of CHECK_PTR/ASSERT come out the same).
#
# Flags: -O2; no .gcc_except_table, .eh_frame is 4 bytes and there are no typeinfo
# symbols: -fno-exceptions -fno-rtti.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= ../../../np1501/fullrootfs/lib
USRLIB   ?= ../../../np1501/fullrootfs/usr/lib
QTDIR    ?= ../../../qt-2.3.10
QTLIBDIR ?= $(QTDIR)/lib
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
CFLAGS   ?= -O2 -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the string
# literals. The toolchain's i386 cc1plus needs the gconv modules of the host-i386 sysroot
# it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/ChineseSearch
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

# The vendor SDK's Qt tree. The binary's RPATH names its lib directory, and QValueList's
# Q_ASSERT carries __FILE__ = $(VENDORQT)/include/qvaluelist.h (a string in .rodata).
VENDORQT  = /home/1500/source/np1500_sdk/qt-2.3.10
RPATH    ?= $(VENDORQT)/lib
# VENDORPATHS=1 compiles with QTINC at the vendor's path, so that string (and the .rodata
# layout) match. The path does not exist here: make runs itself again under bwrap in a
# private mount namespace with a tmpfs over /home (the existing /home entries are bound
# back) and our Qt tree bound at $(VENDORQT). Nothing is created on the real filesystem.
VENDORPATHS ?= 0
ifeq ($(VENDORPATHS),1)
QTINC     = $(VENDORQT)/include
endif

# The vendor dictionary libraries' headers (noah-libs/lib*/).
include ../dictcommon/dictinc.mk
NK2SRC    = ../nk2public/src
WHSRC     = ../WikiHandPublic/src
INCPATH   = -I$(NK2SRC) -I$(WHSRC) -I. $(DICTINC) -I$(DICTLIBS)/libnmui -I$(DICTLIBS)/libTxtView -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP
vpath %.cpp $(NK2SRC) $(WHSRC)
vpath %.h   $(NK2SRC) $(WHSRC)
vpath %.c   $(NK2SRC) $(WHSRC)

# Source files, in the vendor's link order (the order of their code in the vendor's
# .text). One object per vendor object.
NK2GROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2config nk2searchfiledialog nk2spinbox nk2waitdialog nk2playwnd mytoolbar \
            nk2tts nk2noh nk2readzip nk2dictmmap nk2qtextview nk2qtextbrowser qrichtext
WHGROUPS  = wsformat wstextbrowser hbresult wsdatapackview hbthreaddialog
APPGROUPS = main csbookselector csmainwindow csviewmenu csadvanced csbookmark \
            csreadhitdialog cspixmap csfolderselected
GROUPS    = $(NK2GROUPS) $(WHGROUPS) $(APPGROUPS)

# Headers with Q_OBJECT, in the vendor's order of their moc objects (linked after all
# the sources, in the same order).
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2playwnd mytoolbar \
            nk2qtextview nk2qtextbrowser wstextbrowser hbresult wsdatapackview \
            hbthreaddialog csbookselector csmainwindow csviewmenu csadvanced csbookmark \
            csreadhitdialog csfolderselected

# The vendor's cipher library: two C objects built by gcc 3.3.1 (their .comment says so),
# linked last. np1501/scripts/build-gcc331.sh builds that compiler; without it (or with
# OLDCC=) gcc 4.1.2 compiles them: same behaviour, other code.
CGROUPS   = tqcrypt tqkey
OLDCC    ?= $(wildcard ../../../build/gcc331/mipsel-linux-gcc331)

OBJS    = $(addsuffix .o,$(GROUPS))
MOCOBJS = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))
COBJS   = $(addsuffix .o,$(CGROUPS))
DEPS    = $(OBJS:.o=.d) $(MOCOBJS:.o=.d) $(COBJS:.o=.d)

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lpthread -lnmui -lfreetype -lTTS -ldl -lTxtView -lDictEngine -lCaptureWord \
       -lpcre -lNMGui -lDictQueryClient -lNMCommonWidget -ldictDataParser -lspeakword \
       -lmadplayer -lSysThread -lqte -lstdc++ -lm -lgcc_s -lc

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

all: ChineseSearch

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS)
$(PATHSTAMP):
	@rm -f .paths-*; touch $@

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

%.o: %.c
ifneq ($(OLDCC),)
	$(abspath $(OLDCC)) -O2 -c $< -o $@
else
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) -c $< -o $@
endif

$(COBJS): $(NK2SRC)/tqcrypt.h $(NK2SRC)/tqtables.h

moc_%.cpp: %.h
	$(MOC) $< -o $@

moc_%.o: moc_%.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

-include $(DEPS)

$(OBJS) $(MOCOBJS): $(PATHSTAMP)

ChineseSearch: $(OBJS) $(MOCOBJS) $(COBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) $(COBJS) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTLIBDIR) $(LIBS)

check: ChineseSearch
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d ChineseSearch | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d ChineseSearch | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms ChineseSearch | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms ChineseSearch | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

fd: ChineseSearch
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) ChineseSearch '$(F)'

clean:
	rm -f *.o *.d moc_*.cpp ChineseSearch needed.* rpath.* imports.* exports.* .paths-*

.PRECIOUS: moc_%.cpp

.PHONY: all check fd clean

endif

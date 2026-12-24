# VLP (初中物理实验室, the middle-school physics lab, virtuallab suite) reconstruction. An executable over
# the vendor libraries (libqpe, libnmui, libnm, libfreetype, libqte, toolchain libs), like VLE.
#
#   make            build VLP (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / RPATH / imports / exports with the vendor binary
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#   make VENDORPATHS=1
#                   build with the Qt headers at the vendor's path (see below)
#
# The reference is the np1501 firmware's mnt/ProgFS/QtPalmtop/bin/VLP. The shared layers
# (the NK2 framework, the VL* framework, the CRichText engine, CTextEdit) started as copies
# of noah-apps/VLO and VLC (np1501/notes/54-vlp.md).
#
# Flags: as VLE: exception tables but no typeinfo symbols -> exceptions on, -fno-rtti.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
QTDIR    ?= ../../../qt-2.3.10
QTLIBDIR ?= $(QTDIR)/lib
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
NMLIB    ?= ../../noah-libs/libnm
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fno-rtti -DQWS -w
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/VLP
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

INCPATH   = -I. -I$(OPIEINC) -I$(QTINC) -I$(LIBINC) -I$(NMLIB)
DEPFLAGS  = -MMD -MP

# Source files in the vendor's link order (the order of their code in the vendor's .text).
# The VL* framework files keep VLE's split.
NK2GROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2config nk2searchfiledialog nk2spinbox nk2waitdialog nk2pub nk2table nk2widget \
            nk2multlineedit nk2skinlabel nk2tabbar nk2tabbutton nk2tabitem mytoolbar
VLGROUPS  = vlcrypt vlmath vlpainter vlstorage vlcolorlabel vlcolordialog \
            vlnoteedit vlfile vlmainwnd vldeps vlpkgbrowser vlfilebrowser vlinstructor \
            ctextedit crichtext vlkeyboardpanel vllineedit
UTENSILGROUPS = vlputensil vlpvessel vlpruler vlpbalance vlpspringbalance vlpgraduatedflask vlpthermometer vlpmercurybaro vlpliquidpiez vlpstopwatch vlplever vlpgrapnel vlppulleygroup vlpalcoholburner vlphobdais \
            vlpwood vlpstone vlpmovingobject vlpfireballon vlppigboat vlptempcard vlpnote vlppicture \
            vlppoisebox vlppoise vlpfoam vlptable vlptinsel \
            vlpbeaker vlpoverflowcup vlptools vlpbuble
EDITGROUPS = vlpliangtong vlpshaobei vlpyishuibei vlptiejiatai vlpmukuai vlpshitou vlpreqiqiu vlpyundong vlphualun vlpzhongwu vlpchoicehualun vlplabsetdialog vlptupian vlpnoteedit vlpwenduka vlpqianshuiting vlpgouma
VLPGROUPS = main vlpmainwindow vlpcanvasview vlptoolbox vlploadpixmap vlpglobal
GROUPS    = $(NK2GROUPS) $(VLGROUPS) $(UTENSILGROUPS) $(EDITGROUPS) $(VLPGROUPS)
# After the moc units.
TAILGROUPS = vlfree

# As in the vendor binary every moc output is a separate unit (moc_<name>.cpp), linked after
# the application's units.
MOCUNITS  = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2table nk2widget nk2multlineedit \
            nk2skinlabel nk2tabbar nk2tabitem mytoolbar vlcolorlabel \
            vlcolordialog vlnoteedit vlmainwnd vlpkgbrowser vlfilebrowser \
            vlinstructor ctextedit vlkeyboardpanel vllineedit $(EDITGROUPS) vlpmainwindow vlpcanvasview vlptoolbox

# While the reconstruction is incomplete the link tolerates missing symbols
# (PARTIAL=0 for a strict link).
PARTIAL  ?= 0
ifeq ($(PARTIAL),1)
LINKMODE  = -Wl,--warn-unresolved-symbols
endif

OBJS   = $(addsuffix .o,$(GROUPS)) $(addprefix moc_,$(addsuffix .o,$(MOCUNITS))) \
         $(addsuffix .o,$(TAILGROUPS))
DEPS   = $(OBJS:.o=.d)

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lnmui -lpthread -lfreetype -lnm -lqte -lstdc++ -lm -lgcc_s -lc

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

all: VLP

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS)
$(PATHSTAMP):
	@rm -f .paths-*; touch $@

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

.SECONDARY: $(addprefix moc_,$(addsuffix .cpp,$(MOCUNITS)))
moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(DEPS)

$(OBJS): $(PATHSTAMP)

VLP: $(OBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed $(LINKMODE) \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(QTLIBDIR) $(LIBS)

check: VLP
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d VLP | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d VLP | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms VLP | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms VLP | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

fd: VLP
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) VLP '$(F)'

clean:
	rm -f *.o *.d moc_*.cpp VLP needed.* rpath.* imports.* exports.* .paths-*

.PHONY: all check fd clean
endif

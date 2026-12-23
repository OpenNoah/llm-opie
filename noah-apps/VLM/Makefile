# VLM (力学实验室, the mechanics lab, virtuallab suite) reconstruction. An executable over
# the vendor libraries (libqpe, libnmui, libnm, libfreetype, libqte, toolchain libs), like VLE.
#
#   make            build VLM (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / RPATH / imports / exports with the vendor binary, and
#                   check the 32-bit record constants (vlreccheck.sh)
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#   make VENDORPATHS=1
#                   build with the Qt headers at the vendor's path (see below)
#
# The reference is the np1501 firmware's mnt/ProgFS/QtPalmtop/bin/VLM. The shared layers
# (the NK2 framework, the VL* framework, the CRichText engine, CTextEdit) are copies of
# noah-apps/VLE: VLM was built from the same framework revision (notes 45). Addresses in
# the comments of the copied files are VLE's (notes 16) unless they say otherwise.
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
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/VLM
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

# Source files in the vendor's link order (the order of their code in the vendor's .text):
#   the NK2 framework, VLKeyboardPanel, VLLineEdit;
#   VLM's windows and dialogs (variant/program windows, the 30-odd setting dialogs, the curve
#     windows, VLMFlashData);
#   vlcrypt, vlmath, vlpainter, vlstorage, the colour family, VLNoteEdit, the file/recent/
#     mount layer, VLMainWnd, the package and file browsers, VLInstructor, CTextEdit, CRichText;
#   main, VLMMainWindow, VLMCanvasView, VLMToolBox, VLMCoordScaleSetupDlg, VLMDraw (with the
#     Draw_* free functions), VLMPositionSetWnd, VLMPainter, VLMCoordItem, the path globals
#     with showMainWindow/createDefautDir (vlfree), VLMRealTimeSetup/Data, the program
#     interpreter (VLE's vlcal);
#   the moc outputs (compiled as separate units; the copies include their .moc instead);
#   the simulation kernel (kernel, deal_*, f_*).
# The VL* framework files keep VLE's split.
NK2GROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2config nk2searchfiledialog nk2spinbox nk2waitdialog nk2table nk2widget \
            nk2multlineedit nk2skinlabel nk2tabbar nk2tabbutton nk2tabitem mytoolbar \
            vlkeyboardpanel vllineedit
VLMWINGROUPS = vlmvariantwnd vlmvarianteditwnd vlmprogramwnd vlmrelatedvarb vlmbaseattr vlmcurvesetup vlmvarbcurve vlmcurvewnd \
            vlmsportobjectset vlmlabsetclass vlmvectorshowset vlmbackpixmapset vlmelewin vlmdengshimian vlmselectobject vlmcheckbox vlmtablabelitem vlmlinelabel vlmnumlineedit \
            vlmguifun vlmsetitemphysic vlmsetitemface vlmsetitemdynamic vlmsetitemblink vlmsetitemvariable vlmsetitemhelp vlmsetitemvector \
            vlmdistancesetup vlmanglesetup vlmobjectpara vlmfuzhupara vlmflashdata
VLGROUPS  = vlcrypt vlmath vlpainter vlstorage vlcolorlabel colorpanelbutton vlcolordialog \
            vlnoteedit vlfile vlmainwnd vldeps vlpkgbrowser vlfilebrowser vlinstructor \
            ctextedit crichtext
VLMGROUPS = main vlmmainwindow vlmcanvasview vlmtoolbox vlmcoordscalesetupdlg vlmdraw vlmpositionsetwnd vlmpainter vlmcoorditem vlfree \
            vlmrealtimesetup vlmrealtimedata vlmcal
GROUPS    = $(NK2GROUPS) $(VLMWINGROUPS) $(VLGROUPS) $(VLMGROUPS)
# After the moc units: the simulation kernel and model globals.
TAILGROUPS = vlmkernel

# Headers with Q_OBJECT (their .cpp includes the generated <name>.moc).
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2table nk2widget \
            nk2multlineedit nk2skinlabel nk2tabbar mytoolbar vlkeyboardpanel vllineedit \
            vlcolorlabel colorpanelbutton vlcolordialog vlnoteedit vlmainwnd vlpkgbrowser \
            vlfilebrowser vlinstructor ctextedit

# VLM's own Q_OBJECT classes: as in the vendor binary, their moc output is a separate unit
# (moc_<name>.cpp, linked after the app units, in the vendor's order of those units).
MOCUNITS  = vlmvariantwnd vlmvarianteditwnd vlmprogramwnd vlmrelatedvarb vlmbaseattr vlmcurvesetup vlmvarbcurve vlmcurvewnd \
            vlmsportobjectset vlmlabsetclass vlmvectorshowset vlmbackpixmapset vlmelewin vlmdengshimian vlmselectobject vlmcheckbox vlmtablabelitem vlmlinelabel vlmnumlineedit \
            vlmsetitemphysic vlmsetitemface vlmsetitemdynamic vlmsetitemblink vlmsetitemvariable vlmsetitemhelp vlmsetitemvector \
            vlmdistancesetup vlmanglesetup vlmobjectpara vlmfuzhupara vlmflashdata \
            vlmmainwindow vlmcanvasview vlmtoolbox vlmcoordscalesetupdlg vlmpositionsetwnd vlmrealtimesetup vlmrealtimedata

OBJS   = $(addsuffix .o,$(GROUPS)) $(addprefix moc_,$(addsuffix .o,$(MOCUNITS))) \
         $(addsuffix .o,$(TAILGROUPS))
MOCS   = $(addsuffix .moc,$(MOCGROUPS))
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

all: VLM

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS)
$(PATHSTAMP):
	@rm -f .paths-*; touch $@

# The kernel unit (vendor 0x633950..0x6520f4) has no .eh_frame FDEs and no
# _Unwind_Resume calls: it was compiled without exceptions.
vlmkernel.o: CXXFLAGS += -fno-exceptions

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

%.moc: %.h
	$(MOC) $< -o $@

.SECONDARY: $(addprefix moc_,$(addsuffix .cpp,$(MOCUNITS)))
moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(DEPS)

$(OBJS): $(PATHSTAMP)
$(addsuffix .o,$(MOCGROUPS)): $(MOCS)

VLM: $(OBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(QTLIBDIR) $(LIBS)

check: VLM
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d VLM | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d VLM | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms VLM | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms VLM | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"
	@sh vlreccheck.sh $(TC)g++ $(CXXFLAGS) $(INCPATH)

fd: VLM
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) VLM '$(F)'

clean:
	rm -f *.o *.d *.moc moc_*.cpp VLM needed.* rpath.* imports.* exports.* .paths-*

.PHONY: all check fd clean
endif

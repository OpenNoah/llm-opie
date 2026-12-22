# VLE (电学实验室, virtuallab suite) reconstruction. An executable over the
# vendor libraries (libqpe, libnmui, libnm, libmadplayer, libqte, libfreetype,
# toolchain libs), like the rmanager/SciCal apps.
#
#   make            build VLE (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / imports / exports with the vendor binary,
#                   and check the 32-bit record constants (vlreccheck.sh)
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
LIBINC   ?= ../../library
NMLIB    ?= ../../noah-libs/libnm
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fno-rtti -DQWS -w
INCPATH   = -I$(OPIEINC) -I$(QTINC) -I$(LIBINC) -I$(NMLIB)
# Automatic header dependencies (-MMD -MP): a header-only edit (e.g. an
# inline method in a .h) must recompile the .cpp that includes it — the
# bare `%.o: %.cpp` rule missed this and produced a STALE ctextedit.o
# (round 8ax's empty event overrides never compiled in). -MP adds phony
# header targets so a deleted header doesn't break the build.
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/VLE

# Round 2: vlfile (framework globals/recent/mount layer).
# Round 3a: nk2dialog (NK2 framework dialog base) + mytoolbar/nk2skinbutton
# (partial declarations + stub bodies — see their headers).
# Round 5a: nk2messagebox (the NK2 message-box dialog: static family +
# common impl at call-flow level; init/standardIcon/events pending).
# Extend as classes are reconstructed.
# vlfree must stay after vlfile: vlfile's exit cleanup reads VLE_TEMP_DIR
# (defined in vlfree) and .dtors run in link order (see vlfile.cpp).
GROUPS = vlfile nk2dialog mytoolbar nk2skinbutton vlmainwnd vldeps vlfree nk2messagebox vlfilebrowser vlinstructor vlevariantwnd vlevarianteditwnd vleprogramwnd vlkeyboardpanel vllineedit vlevarbcurve vlerelatedvarb vlebaseattr vlecurvesetup vlecurvewnd vletablabel vlcrypt vlstorage vleheihezi vleinputpassword vlebaoxiansi vlefadianji vlejidianqi vlexianglabel vlebulbchoice vlenoteedit vleqiegecilixian vlexianquancitie vleyibiaopan vlecellset vleoutwin vleyibiao vledianzu vlpkgbrowser nk2searchfiledialog nk2tabbar nk2tabbutton nk2tabitem ctextedit crichtext nk2lineedit vlmath vlpainter nk2widget nk2window vlcolorlabel colorpanelbutton vlcolordialog vlnoteedit nk2multlineedit nk2skinlabel nk2table nk2waitdialog nk2spinbox nk2inputdialog nk2config nk2mp3 vledraw vlallbl vlemainwindow vlecanvasview vletoolbox vlfactdata vldlk vlcal
SRCS   = $(addsuffix .cpp,$(GROUPS))
OBJS   = $(addsuffix .o,$(GROUPS)) main.o
DEPS   = $(OBJS:.o=.d)

# Headers with Q_OBJECT (their .cpp includes the generated <name>.moc).
MOCGROUPS = nk2dialog vlmainwnd nk2messagebox vlfilebrowser vlinstructor vlevariantwnd vlevarianteditwnd vleprogramwnd vlkeyboardpanel vllineedit vlevarbcurve vlerelatedvarb vlebaseattr vlecurvesetup vlecurvewnd vletablabel vleheihezi vleinputpassword vlebaoxiansi vlefadianji vlejidianqi vlexianglabel vlebulbchoice vlenoteedit vleqiegecilixian vlexianquancitie vleyibiaopan vlecellset vleoutwin vleyibiao vledianzu vlpkgbrowser vlinstructor nk2searchfiledialog nk2tabbar ctextedit mytoolbar nk2skinbutton nk2lineedit nk2widget nk2window vlcolorlabel colorpanelbutton vlcolordialog vlnoteedit nk2multlineedit nk2skinlabel nk2table nk2waitdialog nk2spinbox nk2inputdialog nk2mp3 vledraw vlemainwindow vlecanvasview vletoolbox
MOCS = $(addsuffix .moc,$(MOCGROUPS))

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lnmui -lpthread -lfreetype -lnm -lmadplayer -lqte -lstdc++ -lm -lgcc_s -lc

all: VLE

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

main.o: main.cpp

# The vendor's last free-function TU (0x5C4774..0x5C8570: found_first_jie,
# write_hls, write_answer, auto_make_dotxy, the deal_*_data family,
# fact_to_obj, make_dlk_*) has no .eh_frame entries at all, so it was built
# without exception support.
vldlk.o: CXXFLAGS += -fno-exceptions

-include $(DEPS)

%.moc: %.h
	$(MOC) $< -o $@

$(addsuffix .o,$(MOCGROUPS)): $(MOCS)

VLE: $(OBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -L$(LIBDIR) -L$(QTLIBDIR) $(LIBS) -Wl,--as-needed

check: VLE
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d VLE | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -DWs VLE | awk 'NR>2 && $$8=="UND" {print $$NF}' | sort > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" {print $$NF}' | sort > imports.vendor
	@-diff imports.vendor imports.ours && echo "imports: identical"
	@$(TC)readelf -DWs VLE | awk 'NR>2 && $$8!="UND" && $$5!="LOCAL" {print $$NF}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" && $$5!="LOCAL" {print $$NF}' | sort > exports.vendor
	@-diff exports.vendor exports.ours && echo "exports: identical"
	@sh vlreccheck.sh $(TC)g++ $(CXXFLAGS) $(INCPATH)

clean:
	rm -f $(OBJS) $(DEPS) $(MOCS) VLE needed.* imports.* exports.* vlreccheck.gen.cpp

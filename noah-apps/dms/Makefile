# dms (数学画板, dynamic geometry, V1.00) reconstruction: the start window, the package
# browser and main(). The drawing window (MainWindow) is in libdms.
#
#   make            build dms (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / RPATH / imports / exports with the vendor binary
#   make cmp        compare it with the vendor binary function by function
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#   make VENDORPATHS=1
#                   build with the Qt headers at the vendor's path (see ../HandBookcase)
#
# Flags: -O2; no .gcc_except_table and no typeinfo: -fno-exceptions -fno-rtti.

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
# The sources are UTF-8, the strings in the binary GBK (see ../HandBookcase/Makefile).
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/dms
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
NCMP     ?= ../../../np1501/scripts/ncmp.py

# The vendor SDK's Qt tree (RPATH, and __FILE__ in the Qt headers' asserts).
VENDORQT  = /home/1500/source/np1500_sdk/qt-2.3.10
RPATH    ?= $(VENDORQT)/lib
VENDORPATHS ?= 0
ifeq ($(VENDORPATHS),1)
QTINC     = $(VENDORQT)/include
endif

# The NK2 framework. dms has its own revision, in ../nkpublic/src as the vendor (CHECK_PTR's
# __FILE__ strings); NK2LineEdit and MyToolBar are the same as in ../nk2public/src.
NK2SRC    = ../nkpublic/src
NK2OLD    = ../nk2public/src
# The drawing window and the statistics table are classes of libdms.
LIBDMS    = ../../noah-libs/libdms
INCPATH   = -I. -I$(NK2SRC) -I$(NK2OLD) -I$(LIBDMS) -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP
vpath %.cpp $(NK2SRC) $(NK2OLD)
vpath %.h   $(NK2SRC) $(NK2OLD)

# In the vendor's link order.
GROUPS    = main DMVMainWindow DMVDirView DMVParseISO9660 DMVXmlParse DMVShowWidget DMVShowPublisher DMVHelper \
            nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2config nk2searchfiledialog nk2spinbox nk2waitdialog nk2loadpixmap nk2table nk2widget \
            nk2pushbutton nk2tool mytoolbar
MOCGROUPS = DMVMainWindow DMVDirView DMVShowWidget DMVShowPublisher DMVHelper nk2window nk2dialog nk2skinbutton \
            nk2messagebox \
            nk2lineedit nk2inputdialog nk2searchfiledialog nk2spinbox nk2waitdialog \
            nk2table nk2widget nk2pushbutton mytoolbar

OBJS      = $(addsuffix .o,$(GROUPS))
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))
DEPS      = $(OBJS:.o=.d) $(MOCOBJS:.o=.d)

# NEEDED order matches the vendor binary.
LIBS = -lfreetype -lqpe -lnmui -lpthread -ldms -lqte -lstdc++ -lm -lgcc_s -lc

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

all: dms

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS)
$(PATHSTAMP):
	@rm -f .paths-*; touch $@

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

moc_%.o: moc_%.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

-include $(DEPS)

$(OBJS) $(MOCOBJS): $(PATHSTAMP)

dms: $(OBJS) $(MOCOBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTLIBDIR) $(LIBS)

check: dms
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d dms | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d dms | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms dms | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms dms | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

cmp: dms
	-python3 $(NCMP) $(VENDOR) dms

fd: dms
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) dms '$(F)'

clean:
	rm -f *.o *.d moc_*.cpp dms needed.* rpath.* imports.* exports.* .paths-*

.PRECIOUS: moc_%.cpp

.PHONY: all check cmp fd clean

endif

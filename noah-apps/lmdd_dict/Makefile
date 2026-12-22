# lmdd_dict (朗文当代, the Longman contemporary dictionary) reconstruction. An
# executable over the vendor libraries (libqpe, libqte, the dictionary engine,
# widget, setup, query, capture-word, pronunciation, TTS and study libraries).
#
#   make            build lmdd_dict (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make VENDORPATHS=1  the same with the vendor's Qt header path (needs bwrap), for
#                   the vendor's .rodata layout (see below)
#   make check      compare NEEDED / imports / exports with the vendor binary
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#
# Flags: the vendor's leaf functions have no frame pointer (-O2); there is no
# .gcc_except_table, .eh_frame is 4 bytes and there are no typeinfo symbols:
# -fno-exceptions -fno-rtti.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= ../../../np1501/fullrootfs/lib
USRLIB   ?= ../../../np1501/fullrootfs/usr/lib
QTLIBDIR ?= ../../../qt-2.3.10/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the
# string literals. The toolchain's i386 cc1plus needs the gconv modules of the
# host-i386 sysroot it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
# libNMCommonWidget's header declares NMIcon3Button::changeButtonFlag only for the
# apps that define this (the entry window calls it).
CXXFLAGS += -DNMCOMMONWIDGET_CHANGEBUTTONFLAG
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
# The vendor dictionary libraries' headers (noah-libs/lib*/) and the shared
# app-side code (dictcommon/).
include ../dictcommon/dictinc.mk
INCPATH   = $(DICTINC) -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/lmdd_dict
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

# Source files, in the vendor's link order (the order of their code in the
# vendor's .text). One object per vendor object.
GROUPS = main mainwindow display wordlist dictinfo extmsg listdlg contentdlg listbox picdlg
OBJS   = $(addsuffix .o,$(GROUPS))
DEPS   = $(OBJS:.o=.d)

# Headers with Q_OBJECT, in the vendor's order of their moc objects (linked
# after all the sources, in the same order).
MOCGROUPS = mainwindow display wordlist dictinfo extmsg listdlg contentdlg listbox picdlg
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

# NEEDED order matches the vendor binary (the second family's shape: libnmui
# and the query server early, the read-after and recorder libraries).
LIBS = -lqpe -lnmui -lDictQueryServer -lNMCommonWidget -lNMGui -lDictQueryClient \
       -lDictSetup -ldictDataParser -lDictEngine -lpcre -lCaptureWord -lspeakword \
       -lmadplayer -lSysThread -lTTS -lreadafter -lrecorder -lfreetype \
       -lStudyEngine -lqte -lstdc++ -lm -lgcc_s -lc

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

all: lmdd_dict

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

lmdd_dict: $(OBJS) $(MOCOBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTLIBDIR) $(LIBS)

check: lmdd_dict
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d lmdd_dict | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d lmdd_dict | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms lmdd_dict | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms lmdd_dict | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

fd: lmdd_dict
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) lmdd_dict '$(F)'

clean:
	rm -f *.o $(DEPS) moc_*.cpp lmdd_dict needed.* rpath.* imports.* exports.* .paths-*

.PRECIOUS: moc_%.cpp

.PHONY: all check fd clean
endif

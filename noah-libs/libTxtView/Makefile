# libTxtView.so reconstruction (NP1501, JZ4740, MIPS o32, g++ 4.1.2): the vendor's text
# reader (TVViewWnd and its dialogs) behind a small C API (txtview.h).
#
#   make            build libTxtView.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sweep      strict fdiff of every exported function (T and W) against the vendor
#   make sweep-local
#                   strict fdiff of the unexported functions (the vendor is stripped): the
#                   i-th .pdr entry of both libraries is paired (pdrsweep.py), so a function
#                   order that differs from the vendor's shows up here
#   make fd F=sym   strict fdiff of one function
#   make VENDORPATHS=0
#                   build without bwrap (see below)
#
# Flags: -O2 -fPIC -fno-exceptions -fno-rtti, as the other vendor libraries (no
# .gcc_except_table, .eh_frame 4 bytes, no typeinfo), except txtview.o (the C API): no
# -fPIC (see its rule). The vendor has no SONAME; its RPATH
# names the vendor's SDK directory. The vendor built from the directory above src/
# (__FILE__ is "src/tvviewwnd.cpp"), so the sources live in src/ and are compiled by that
# relative path. Objects in the vendor's address order (.comment: 24 objects): the C API,
# the mmap helpers (libTTS's dictmmap.c, compiled from there), one object per class
# family, then the moc objects in the same order.
#
# NEEDED is the vendor's list (--no-as-needed); libqpe is not in it although the library
# imports Config, NMQDialog and NMQWidget from it (the apps load libqpe), so it is not
# linked: those symbols stay undefined in the link.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
CXXFLAGS ?= -O2 -fPIC -fno-exceptions -fno-rtti -DQWS -w
# dictmmap.c: as in libTTS (C, source order kept by -fno-unit-at-a-time)
CFLAGS   ?= -O2 -fPIC -w -fno-unit-at-a-time
MOC      ?= $(QTDIR)/bin/moc
VENDOR   ?= $(LIBDIR)/libTxtView.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
TTSDIR   ?= ../libTTS

# The vendor SDK's Qt tree: the RPATH names its lib directory, and inlined Qt ASSERTs carry
# __FILE__ = $(VENDORQT)/include/<header> (strings in .rodata).
VENDORQT  = /home/1500/source/np1500_sdk/qt-2.3.10
RPATH    ?= $(VENDORQT)/lib
# VENDORPATHS=1 (the default) compiles with QTINC at the vendor's path. The path does not
# exist here: make runs itself again under bwrap in a private mount namespace with a tmpfs
# over /home (the existing /home entries are bound back) and our Qt tree bound at
# $(VENDORQT). Nothing is created on the real filesystem.
VENDORPATHS ?= 1
ifeq ($(VENDORPATHS),1)
QTINC     = $(VENDORQT)/include
endif
INCPATH   = -I. -Isrc -I$(TTSDIR) -I../libCaptureWord -I../libDictQueryClient \
            -I../../include -I../../library -I$(QTINC)
DEPFLAGS  = -MMD -MP

TARGET = libTxtView.so
# One source per vendor object, in the vendor's order.
SRCS   = txtview tvviewwnd tvload tvskinbutton tvoptionwnd tvfontsetwdt tvframelabel \
         tvpalette tvoptionpreview tvinputwnd tvmsgwnd tvconfig tvbookmarkwnd
# Headers with Q_OBJECT, in the vendor's order of the moc objects.
MOCS   = tvviewwnd tvskinbutton tvoptionwnd tvfontsetwdt tvframelabel tvpalette \
         tvoptionpreview tvinputwnd tvmsgwnd tvbookmarkwnd

# While the reconstruction is incomplete only the existing sources are built
# (PARTIAL=0 to require all of them).
PARTIAL  ?= 1
ifeq ($(PARTIAL),1)
SRCS     := $(foreach s,$(SRCS),$(if $(wildcard src/$(s).cpp),$(s)))
MOCS     := $(foreach s,$(MOCS),$(if $(wildcard src/$(s).h),$(s)))
endif

# txtview.o first, then dictmmap.o (vendor object 2), then the rest.
OBJS   = $(addprefix src/,$(addsuffix .o,$(firstword $(SRCS)))) src/dictmmap.o \
         $(addprefix src/,$(addsuffix .o,$(wordlist 2,99,$(SRCS)))) \
         $(addprefix src/moc_,$(addsuffix .o,$(MOCS)))
LIBS   = -lTTS -lDictEngine -lCaptureWord -lpcre -lNMGui -lDictQueryClient \
         -lNMCommonWidget -ldictDataParser -lspeakword -lmadplayer -lSysThread \
         -lqte -lstdc++ -lm -lgcc_s -lc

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

all: $(TARGET)

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS)
$(PATHSTAMP):
	@rm -f .paths-*; touch $@

src/%.o: src/%.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

# txtview.o (the C API) was built without -fPIC. Evidence: TV_OpenFileInSSL and
# NK2_TV_OpenLocalFile only match without it (the stores around getParentWidget(),
# which gcc 4.1 treats as const only when it binds locally); tvconfig.o and
# tvviewwnd.o only match with it.
src/txtview.o: src/txtview.cpp
	$(TC)g++ $(filter-out -fPIC,$(CXXFLAGS)) $(DEPFLAGS) $(INCPATH) -c $< -o $@

src/dictmmap.o: $(TTSDIR)/dictmmap.c
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) -I$(TTSDIR) -c $< -o $@

src/moc_%.cpp: src/%.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d)

$(OBJS): $(PATHSTAMP)

$(TARGET): $(OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)

check: $(TARGET)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d $(TARGET) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)nm -D --defined-only $(TARGET) | awk '{print $$2, $$3}' | sort -k2 > exports.ours
	@$(TC)nm -D --defined-only $(VENDOR) | awk '{print $$2, $$3}' | sort -k2 > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)nm -D -u $(TARGET) | awk '{print $$NF}' | sort -u > imports.ours
	@$(TC)nm -D -u $(VENDOR) | awk '{print $$NF}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

sweep: $(TARGET)
	@n=0; t=0; for s in $$($(TC)nm -D --defined-only $(VENDOR) | awk '($$2=="T"||$$2=="W") && $$3!="_init" && $$3!="_fini" && $$3!="_ftext" {print $$3}'); do \
		t=$$((t+1)); d=$$(FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $$s 2>&1 | grep -c '^[<>]\|^MISSING'); \
		[ $$d = 0 ] && n=$$((n+1)) || echo "$$d $$s"; done; echo "identical: $$n / $$t"

# The vendor library is stripped: its local functions are found by their .pdr entries
# (pdrsweep.py pairs the i-th entry of both libraries, so it also checks the order).
sweep-local: $(TARGET)
	@python3 pdrsweep.py $(VENDOR) $(TARGET) $(FDIFF)

fd: $(TARGET)
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $(F)

clean:
	rm -f src/*.o src/*.d src/moc_*.cpp $(TARGET) needed.* exports.* imports.* .paths-*

.PRECIOUS: src/moc_%.cpp

.PHONY: all check sweep sweep-local fd clean

endif

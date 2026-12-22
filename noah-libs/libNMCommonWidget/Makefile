# libNMCommonWidget.so reconstruction (NP1501, JZ4740, MIPS o32, g++ 4.1.2).
#
#   make            build libNMCommonWidget.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sizecheck  the apps' header reserves enough room for the classes (also in check)
#   make sweep      strict fdiff of every exported function against the vendor
#   make fd F=sym   strict fdiff of one function
#   make VENDORPATHS=0
#                   build without bwrap (see below; only one .rodata string differs)
#
# Flags: -O2 -fPIC -fno-exceptions -fno-rtti, as the other dictionary libraries (the button
# picture tables are relocated data in .data.rel.ro). The vendor has no SONAME; its RPATH names
# the vendor's SDK directory. Objects in the vendor's address order: one per widget class
# (nmicon2button.o ... nmtimermsgbox.o, Dict_qembed_findData in dictqembed.o; nmcommonwidget.o
# is empty, see there), then the moc objects. The library's own class headers are private: the
# apps use nmcommonwidget.h. The sweep counts fdiff's MISSING lines (a function the vendor
# exports that we lack) as differences.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
CXXFLAGS ?= -O2 -fPIC -fno-exceptions -fno-rtti -DQWS -w
DEFINES   = -DNMCOMMONWIDGET_LIBRARY
MOC      ?= $(QTDIR)/bin/moc
VENDOR   ?= $(LIBDIR)/libNMCommonWidget.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

# The vendor SDK's Qt tree. The RPATH names its lib directory, and NMCategoryList's
# QStringList::operator[] inlines QValueList's ASSERT with
# __FILE__ = $(VENDORQT)/include/qvaluelist.h (a string in .rodata).
VENDORQT  = /home/1500/source/np1500_sdk/qt-2.3.10
RPATH    ?= $(VENDORQT)/lib
# VENDORPATHS=1 (the default) compiles with QTINC at the vendor's path, so that string and the
# .rodata layout match. The path does not exist here: make runs itself again under bwrap in a
# private mount namespace with a tmpfs over /home (the existing /home entries are bound back)
# and our Qt tree bound at $(VENDORQT). Nothing is created on the real filesystem.
VENDORPATHS ?= 1
ifeq ($(VENDORPATHS),1)
QTINC     = $(VENDORQT)/include
endif
INCPATH   = -I. -I../libNMGui -I../../include -I../../library -I$(QTINC)
DEPFLAGS  = -MMD -MP

TARGET = libNMCommonWidget.so
SRCS   = nmicon2button nmicon3button nminputwidget nmmainfunwidget nmmainnewwordwidget \
         nmwndheader nmwndfooter nmlineedit nmlistbox nmexplainwidget nmfollowlist \
         nmcategorylist nmmessagedialog dictqembed nmtimermsgbox nmcommonwidget
MOCS   = nmicon2button nmicon3button nminputwidget nmmainfunwidget nmmainnewwordwidget \
         nmlineedit nmlistbox nmexplainwidget nmfollowlist nmcategorylist nmmessagedialog \
         nmtimermsgbox
OBJS   = $(addsuffix .o,$(SRCS)) $(addprefix moc_,$(addsuffix .o,$(MOCS)))
LIBS   = -lqpe -lNMGui -lqte -lstdc++ -lm -lgcc_s -lc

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

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEFINES) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d)

$(OBJS): $(PATHSTAMP)

$(TARGET): $(OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)

# The apps' header must reserve at least the real classes' sizes (see sizecheck.cpp).
HOSTCXX  ?= g++
sizecheck:
	@$(TC)g++ $(CXXFLAGS) $(DEFINES) $(INCPATH) -fsyntax-only sizecheck.cpp && echo "sizes (target): ok"
	@$(HOSTCXX) -m64 -std=gnu++98 -fpermissive $(CXXFLAGS) $(DEFINES) $(INCPATH) -fsyntax-only sizecheck.cpp && echo "sizes (64-bit): ok"

check: $(TARGET) sizecheck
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

fd: $(TARGET)
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $(F)

clean:
	rm -f *.o *.d moc_*.cpp $(TARGET) t.so needed.* exports.* imports.* .paths-*

.PRECIOUS: moc_%.cpp

.PHONY: all check sizecheck sweep fd clean

endif

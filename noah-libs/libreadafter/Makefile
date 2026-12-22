# libreadafter.so reconstruction (NP1501, JZ4740, MIPS o32, g++ 4.1.2).
#
#   make            build libreadafter.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sizecheck  the apps' header reserves enough room for the classes (also in check)
#   make sweep      strict fdiff of every exported function against the vendor
#   make fd F=sym   strict fdiff of one function
#
# Flags: leaf functions without frames and sibling calls (-O2), .eh_frame of 4 bytes and no
# typeinfo (-fno-exceptions -fno-rtti). The vendor has no SONAME; its RPATH names the vendor's
# SDK directory. Two objects: readafter.o (ReadAfter, and ColorProcessBar from colorprocessbar.h,
# whose functions are all inline) and its moc object. NMQDialog (libqpe) comes from
# ../../library; libqpe is not in NEEDED (the apps load it).

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
CXXFLAGS ?= -O2 -fPIC -fno-exceptions -fno-rtti -DQWS -w
DEFINES   = -DREADAFTER_LIBRARY
INCPATH   = -I../libspeakword -I../../include -I../../library -I$(QTDIR)/include
MOC      ?= $(QTDIR)/bin/moc
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
VENDOR   ?= $(LIBDIR)/libreadafter.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

TARGET = libreadafter.so
SRCS   = readafter
MOCS   = readafter
OBJS   = $(addsuffix .o,$(SRCS)) $(addprefix moc_,$(addsuffix .o,$(MOCS)))
LIBS   = -lrecorder -lspeakword -lqte -lstdc++ -lm -lgcc_s -lc

all: $(TARGET)

%.o: %.cpp $(wildcard *.h)
	$(TC)g++ $(CXXFLAGS) $(DEFINES) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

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
		t=$$((t+1)); d=$$(FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $$s 2>&1 | grep -c '^[<>]'); \
		[ $$d = 0 ] && n=$$((n+1)) || echo "$$d $$s"; done; echo "identical: $$n / $$t"

fd: $(TARGET)
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $(F)

clean:
	rm -f $(OBJS) moc_*.cpp $(TARGET) needed.* exports.* imports.*

.PHONY: all check sizecheck sweep fd clean

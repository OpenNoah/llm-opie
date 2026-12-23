# libNeplayerEngine.so reconstruction (NP1501, JZ4740, MIPS o32, g++ 4.1.2).
#
#   make            build libNeplayerEngine.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sweep      strict fdiff of every exported function against the vendor
#   make fd F=sym   strict fdiff of one function
#
# Flags: -O0, as the vendor, and without -DQWS: the vendor compiled this library with Qt's X11
# declarations, whose QPixmap is 4 bytes larger than that of the device's Qt. Its own
# QPixmap::width() and height() read the wrong place; it only works because a library that has
# the right ones (libAbstractLayer) comes first.
# The vendor has no SONAME; its RPATH names the vendor's SDK directory.
# The NM_Inst*() and other functions of the player are left undefined: the program has them.
# glyphs.inc, three tables of glyphs, is the vendor's data and made from its library.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
CXXFLAGS ?= -O0 -fPIC -fno-exceptions -fno-rtti -DNM_VENDOR_X11_QT -w
VENDOR   ?= $(LIBDIR)/libNeplayerEngine.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
INCPATH   = -I. -I../../include -I../../library -I$(QTINC)
DEPFLAGS  = -MMD -MP

TARGET = libNeplayerEngine.so
OBJS   = instr.o engine.o env.o md5.o richtext.o
LIBS   = -lqte -lstdc++ -lm -lgcc_s -lc

all: $(TARGET)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

richtext.o: glyphs.inc

glyphs.inc: glyphs.py $(VENDOR)
	python3 glyphs.py $(VENDOR) $@

-include $(OBJS:.o=.d)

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

fd: $(TARGET)
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $(F)

clean:
	rm -f *.o *.d $(TARGET) glyphs.inc needed.* exports.* imports.*

.PHONY: all check sweep fd clean

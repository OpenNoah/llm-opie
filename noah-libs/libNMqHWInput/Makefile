# libNMqHWInput.so reconstruction (NP1501, JZ4740, MIPS o32, g++ 4.1.2).
#
#   make            build libNMqHWInput.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sweep      strict fdiff of every exported function against the vendor
#   make fd F=sym   strict fdiff of one function
#
# Flags: -O2 and -DQWS, unlike the player's other libraries, as the vendor.
# The vendor has no SONAME; its RPATH names the vendor's SDK directory.
# The association lookups are libnmime_pinyin's, built with engine.h.
#
# libchshw.so (the recogniser) is not reconstructed and not in this repository: LIBCHSHW=
# names the vendor's copy, by default in the unpacked rootfs like VENDOR.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
CFLAGS   ?= -O2 -fPIC -w
MOC      ?= $(QTDIR)/bin/moc
ENGINE    = ../nminputmethod/libnmime_pinyin
LIBCHSHW ?= $(ROOT)/mnt/ProgFS/QtPalmtop/3rdParty/libchshw.so.mips
VENDOR   ?= $(LIBDIR)/libNMqHWInput.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
INCPATH   = -I. -I$(ENGINE) -I../../include -I../../library -I$(QTINC)
DEPFLAGS  = -MMD -MP

TARGET = libNMqHWInput.so
OBJS   = imhwframe.o nmime_pinyin.o moc_imhwframe.o
LIBS   = -lqpe $(LIBCHSHW) -lqte -lstdc++ -lm -lgcc_s -lc

all: $(TARGET)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

nmime_pinyin.o: $(ENGINE)/nmime_pinyin.c engine.h
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) -include engine.h $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

.PRECIOUS: moc_%.cpp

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
	rm -f *.o *.d moc_*.cpp $(TARGET) needed.* exports.* imports.*

.PHONY: all check sweep fd clean

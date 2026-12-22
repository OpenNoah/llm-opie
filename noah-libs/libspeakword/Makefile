# libspeakword.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2).
#
#   make            build libspeakword.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sweep      strict fdiff of every exported function against the vendor
#   make fd F=sym   strict fdiff of one function
#
# The library is C (gcc): its statics are laid out in declaration order, which only the C
# front end does. Linked with g++ like the other vendor libraries (NEEDED includes libstdc++
# and libqte although nothing is imported from them). The vendor has no SONAME; its RPATH
# names the vendor's SDK directory.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
CFLAGS   ?= -O2 -fPIC -w
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
VENDOR   ?= $(LIBDIR)/libspeakword.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

TARGET = libspeakword.so
GROUPS = speakword
OBJS   = $(addsuffix .o,$(GROUPS))
LIBS   = -lmadplayer -lpthread -lpcre -lqte -lstdc++ -lm -lgcc_s -lc

all: $(TARGET)

%.o: %.c $(wildcard *.h)
	$(TC)gcc $(CFLAGS) -c $< -o $@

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
		t=$$((t+1)); d=$$(FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $$s 2>&1 | grep -c '^[<>]'); \
		[ $$d = 0 ] && n=$$((n+1)) || echo "$$d $$s"; done; echo "identical: $$n / $$t"

fd: $(TARGET)
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $(F)

clean:
	rm -f $(OBJS) $(TARGET) needed.* exports.* imports.*

.PHONY: all check sweep fd clean

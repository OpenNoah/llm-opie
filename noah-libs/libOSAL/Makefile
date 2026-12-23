# libOSAL.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2).
#
#   make            build libOSAL.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sweep      strict fdiff of every exported function against the vendor
#   make fd F=sym   strict fdiff of one function
#
# Flags: -O0, as the vendor. No RPATH, no SONAME.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
CFLAGS   ?= -O0 -fPIC -w
VENDOR   ?= $(LIBDIR)/libOSAL.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
DEPFLAGS  = -MMD -MP

TARGET = libOSAL.so
OBJS   = task.o semaphore.o memory.o timer.o adapter.o

all: $(TARGET)

%.o: %.c
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) -I. -c $< -o $@

-include $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	$(TC)gcc -shared -nodefaultlibs -o $@ $(OBJS) -lc -lpthread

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
	rm -f *.o *.d $(TARGET) needed.* exports.* imports.*

.PHONY: all check sweep fd clean

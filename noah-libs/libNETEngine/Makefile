# libNETEngine.so, libNETEngine_EC.so and libNETEngine_CE.so reconstruction
# (NP1501, JZ4740, MIPS o32, gcc 4.1.2).
#
#   make            build the three libraries (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor libraries
#   make sweep      strict fdiff of every function (exported by name, static ones by the
#                   vendor address ranges in statics.EC / statics.CE) against the vendor
#   make fd L=EC F=sym   strict fdiff of one function of libNETEngine_EC (or L=CE)
#
# The engines are C built with gcc at -O0 (frame pointer, every local on the stack). Each has
# four objects: its engine (netec.o / netce.o) and three helper units (headword.o, decode.o,
# huffman.o) that compile to the same code in both libraries, so one object of each is linked
# into both. libNETEngine.so has no code of its own: it is linked from the crt files and the
# libraries only. Linked with g++ like the other vendor libraries (NEEDED includes libstdc++
# and libqte although nothing is imported from them). No SONAME; the RPATH names the
# vendor's SDK directory.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
CFLAGS   ?= -O0 -g -fPIC -w
CPPFLAGS ?= -I../libpcre
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

HELPERS = headword.o decode.o huffman.o
LIBS    = -lpcre -lqte -lstdc++ -lm -lgcc_s -lc
LINK    = $(TC)g++ -shared -nodefaultlibs -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
          -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib

TARGETS = libNETEngine.so libNETEngine_EC.so libNETEngine_CE.so

all: $(TARGETS)

%.o: %.c $(wildcard *.h)
	$(TC)gcc $(CFLAGS) $(CPPFLAGS) -c $< -o $@

libNETEngine_EC.so: netec.o $(HELPERS)
	$(LINK) -o $@ $^ $(LIBS)

libNETEngine_CE.so: netce.o $(HELPERS)
	$(LINK) -o $@ $^ $(LIBS)

libNETEngine.so:
	$(LINK) -o $@ $(LIBS)

# check one library: $(call check1,<name>)
define check1
	@echo "== $(1)"
	@$(TC)readelf -d $(1).so | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.$(1).ours
	@$(TC)readelf -d $(LIBDIR)/$(1).so | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.$(1).vendor
	@diff needed.$(1).vendor needed.$(1).ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)nm -D --defined-only $(1).so | awk '{print $$2, $$3}' | sort -k2 > exports.$(1).ours
	@$(TC)nm -D --defined-only $(LIBDIR)/$(1).so | awk '{print $$2, $$3}' | sort -k2 > exports.$(1).vendor
	@diff exports.$(1).vendor exports.$(1).ours && echo "exports: identical"
	@$(TC)nm -D -u $(1).so | awk '{print $$NF}' | sort -u > imports.$(1).ours
	@$(TC)nm -D -u $(LIBDIR)/$(1).so | awk '{print $$NF}' | sort -u > imports.$(1).vendor
	@diff imports.$(1).vendor imports.$(1).ours && echo "imports: identical"
endef

check: $(TARGETS)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	$(call check1,libNETEngine)
	$(call check1,libNETEngine_EC)
	$(call check1,libNETEngine_CE)

# sweep one engine: $(call sweep1,EC|CE)
define sweep1
	@echo "== libNETEngine_$(1)"
	@n=0; t=0; V=$(LIBDIR)/libNETEngine_$(1).so; O=libNETEngine_$(1).so; \
	for s in $$($(TC)nm -D --defined-only $$V | awk '$$2=="T" && $$3!="_init" && $$3!="_fini" && $$3!="_ftext" {print $$3}'); do \
		t=$$((t+1)); d=$$(FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $$V $$O $$s 2>&1 | grep -c '^[<>]'); \
		[ $$d = 0 ] && n=$$((n+1)) || echo "$$d $$s"; done; \
	while read a b s; do \
		t=$$((t+1)); r=$$($(TC)nm $$O | awk -v s=$$s '$$3==s {print $$1}'); \
		e=$$($(TC)nm -n $$O | awk -v s=$$s 'f {print $$1; exit} $$3==s {f=1}'); \
		if [ -z "$$r" ]; then echo "MISSING $$s"; continue; fi; \
		d=$$(FD_ADDR1="$$a $$b" FD_ADDR2="$$r $$e" FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $$V $$O $$s 2>&1 | grep -c '^[<>]'); \
		[ $$d = 0 ] && n=$$((n+1)) || echo "$$d $$s (static)"; done < statics.$(1); \
	echo "identical: $$n / $$t"
endef

sweep: libNETEngine_EC.so libNETEngine_CE.so
	$(call sweep1,EC)
	$(call sweep1,CE)

L ?= EC
fd: libNETEngine_$(L).so
	@a=$$(awk -v s=$(F) '$$3==s {print $$1, $$2}' statics.$(L)); \
	if [ -n "$$a" ]; then O=libNETEngine_$(L).so; \
		r=$$($(TC)nm $$O | awk -v s=$(F) '$$3==s {print $$1}'); \
		e=$$($(TC)nm -n $$O | awk -v s=$(F) 'f {print $$1; exit} $$3==s {f=1}'); \
		FD_ADDR1="$$a" FD_ADDR2="$$r $$e" FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(LIBDIR)/libNETEngine_$(L).so $$O $(F); \
	else FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(LIBDIR)/libNETEngine_$(L).so libNETEngine_$(L).so $(F); fi

clean:
	rm -f *.o $(TARGETS) needed.* exports.* imports.*

.PHONY: all check sweep fd clean

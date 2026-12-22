# common.mk: shared rules for the NP1501 input-method reconstruction (qpe's
# plugins/nminputmethod plugins and their engine libraries in QtPalmtop/lib). One
# directory per vendor .so; each Makefile sets the variables below and includes this file.
#
#   make                build the library (MIPS toolchain on PATH, or TC=<prefix>)
#   make check          compare NEEDED, SONAME, RPATH, exports, imports and (unstripped
#                       vendor files) the .symtab FUNC/OBJECT/FILE names with the vendor's
#   make sweep          strict per-function diff of every vendor function (.symtab, or the
#                       exported functions of a stripped library), plus the data sections
#   make fd F=sym       strict diff of one function
#   make VENDORPATHS=1  build with the Qt headers at the vendor's path (QValueList's
#                       Q_ASSERT puts __FILE__ = $(VENDORQT)/include/qvaluelist.h into
#                       .rodata; the vendor's three build trees differ per library)
#   make NATIVE=1 TC= QTDIR=... OPIEDIR=...
#                       host build: no vendor RPATH, no vendor crt files, not stripped
#
# Per-library variables:
#   TARGET, SONAME   output file name and SONAME (the vendor's)
#   OBJS             objects in the vendor's link order (the .symtab FILE order); moc
#                    objects are moc_<header>.o, built from <header>.h
#   LIBS             -l options in the vendor's NEEDED order
#   LIBDIRS          extra -L directories (our engine libraries, libkeymode)
#   EXTRAINC         extra -I directories (the headers of those libraries)
#   VENDOR           the vendor file
#   RPATH            the vendor's RPATH
#   VENDORQT         the vendor Qt tree named by the assert string (if any)
#   STRIPPED=1       the vendor file is stripped: ours is stripped too (the unstripped
#                    link is kept as $(TARGET).full for the sweep)
#
# Build flags: the vendor's qmake release build (-O2 -fPIC, Qt's -DQWS -fno-exceptions
# -fno-rtti). The vendor sources were GBK; ours are UTF-8 and the compiler converts the
# string literals (the toolchain's i386 cc1plus needs the gconv modules of the host-i386
# sysroot it was built against for that). The vendor linked the crti.o/crtn.o of its own
# glibc build (FILE symbols and DWARF carry its build path); the rootfs has them in
# /usr/lib and they are linked through a .vendorcrt/ symlink directory and -B.

H        ?= ../../../..
TC       ?= mipsel-linux-
OPIEDIR  ?= ../../..
QTDIR    ?= $(H)/qt-2.3.10
QTINC    ?= $(QTDIR)/include
MOC      ?= $(QTDIR)/bin/moc
NATIVE   ?= 0
CFLAGS   ?= -O2 -fPIC -w
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
CHARSET   = -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath $(H)/build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
INCPATH   = -I. $(addprefix -I,$(EXTRAINC)) -I../include -I$(OPIEDIR)/include -I$(OPIEDIR)/library -I$(QTINC)
DEPFLAGS  = -MMD -MP
SCRIPTS  ?= $(H)/np1501/scripts
VENDORDIR ?= $(H)/np1501/fullrootfs/mnt/ProgFS/QtPalmtop
VENDORCRT ?= $(H)/np1501/fullrootfs/usr/lib
VENDORQT ?= /home/log/gui/np1500/source/qt-2.3.10
STRIPPED ?= 0

VENDORPATHS ?= 0
ifeq ($(VENDORPATHS),1)
QTINC     = $(VENDORQT)/include
endif
ifeq ($(NATIVE),1)
LDEXTRA   =
STRIPPED  = 0
else
LDEXTRA   = -Wl,-rpath,$(RPATH) $(if $(wildcard $(VENDORCRT)/crti.o),-B.vendorcrt/)
endif

ifeq ($(VENDORPATHS)/$(VENDORNS),1/)
# Outside the namespace: run the requested goals once, inside it (a private mount
# namespace with a tmpfs over /home, the existing /home entries bound back and our Qt
# tree bound at $(VENDORQT); nothing is created on the real filesystem).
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

# Objects depend on the build settings: switching them rebuilds.
STAMP = .settings-$(VENDORPATHS)-$(NATIVE)
$(STAMP):
	@rm -f .settings-*; touch $@

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(CHARSET) $(DEPFLAGS) $(INCPATH) -c $< -o $@

%.o: %.c
	$(TC)gcc $(CFLAGS) $(CHARSET) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d)

$(OBJS): $(STAMP)

.vendorcrt:
	mkdir -p $@ && ln -sf $(abspath $(VENDORCRT))/crti.o $(abspath $(VENDORCRT))/crtn.o $@/

LINKED = $(if $(filter 1,$(STRIPPED)),$(TARGET).full,$(TARGET))

$(LINKED): $(OBJS) $(if $(filter 0,$(NATIVE)),$(if $(wildcard $(VENDORCRT)/crti.o),.vendorcrt))
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,-soname,$(SONAME) \
		-Wl,--no-as-needed $(LDEXTRA) $(addprefix -L,$(LIBDIRS)) \
		-L$(OPIEDIR)/lib -L$(QTDIR)/lib $(LIBS)

ifeq ($(STRIPPED),1)
$(TARGET): $(TARGET).full
	$(TC)strip -o $@ $<
endif

RE = $(TC)readelf
check: $(TARGET)
	@for f in $(VENDOR):vendor $(TARGET):ours; do \
	  e=$${f%:*}; t=$${f##*:}; \
	  $(RE) -d $$e | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.$$t; \
	  $(RE) -DWs $$e | awk 'NR>2 && $$8!="UND" {print $$4, $$5, $$9}' | sort > exports.$$t; \
	  $(RE) -DWs $$e | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.$$t; \
	  $(RE) -Ws $$e | awk '/^Symbol table .\.symtab/{s=1} s && ($$4=="FUNC"||$$4=="OBJECT"||$$4=="FILE") && $$7!="UND" {print $$4, $$5, $$8}' | sort > symtab.$$t; \
	  $(RE) -SW $$e | awk '{sub(/^ *\[ *[0-9]+\] */,"")} $$1 ~ /^\./ {print $$1, $$2, $$6}' > sections.$$t; \
	done
	@for k in dynamic exports imports symtab sections; do \
	  if diff $$k.vendor $$k.ours >/dev/null; then echo "$$k: identical"; \
	  else echo "$$k: $$(comm -23 $$k.vendor $$k.ours | wc -l) vendor-only, $$(comm -13 $$k.vendor $$k.ours | wc -l) ours-only"; fi; \
	done

sweep: $(LINKED)
ifeq ($(STRIPPED),1)
	@python3 ../tools/dynsweep.py $(VENDOR) $(LINKED) sweep.out
else
	@python3 $(SCRIPTS)/symsweep.py $(VENDOR) $(LINKED) sweep.out
endif
	@grep -v '^0 ' sweep.out || true
	@for s in .text .rodata .data .data.rel.ro; do \
	  $(TC)objcopy -O binary -j $$s $(VENDOR) sec.vendor 2>/dev/null; $(TC)objcopy -O binary -j $$s $(LINKED) sec.ours 2>/dev/null; \
	  if [ -s sec.vendor ] || [ -s sec.ours ]; then \
	  cmp -s sec.vendor sec.ours && echo "$$s: identical" || echo "$$s: differs ($$(stat -c %s sec.vendor) vs $$(stat -c %s sec.ours) bytes)"; fi; \
	done; rm -f sec.vendor sec.ours

fd: $(LINKED)
	@FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(VENDOR) $(LINKED) '$(F)'

clean:
	rm -rf *.o *.d moc_*.cpp $(TARGET) $(TARGET).full .vendorcrt .settings-* \
		dynamic.* exports.* imports.* symtab.* sections.* sweep.out

.PRECIOUS: moc_%.cpp

endif

.PHONY: all check sweep fd clean

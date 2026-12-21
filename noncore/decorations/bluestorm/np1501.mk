# libbluestorm.so.1 (NP1501 window decoration plugin), built outside the qmake build:
#
#   make -f np1501.mk               build libbluestorm.so.1.0.0 (MIPS toolchain on PATH,
#                                   or TC=<prefix>)
#   make -f np1501.mk check         compare NEEDED, SONAME, RPATH, exports, imports and the
#                                   .symtab FUNC/OBJECT names with the vendor plugin
#                                   (VENDOR=<path>)
#   make -f np1501.mk sweep         strict per-function diff of every vendor .symtab
#                                   function, plus the data sections
#   make -f np1501.mk fd F=sym      strict diff of one function
#   make -f np1501.mk NATIVE=1 TC= QTDIR=<native Qt/Embedded 2.3.10> OPIEDIR=<native opie>
#                                   build for the host (no vendor RPATH, no vendor crt files)
#
# The file is called np1501.mk because the top-level Opie build writes a qmake
# Makefile here from bluestorm.pro. The vendor build was the qmake one (release:
# -O2 -fPIC, Qt flags -DQWS -fno-exceptions -fno-rtti, Rules.make adds OPIE_NO_DEBUG);
# the plugin is not stripped. No __FILE__ strings, so no VENDORPATHS mode is needed.

TC       ?= mipsel-linux-
OPIEDIR  ?= ../../..
QTDIR    ?= ../../../../qt-2.3.10
NATIVE   ?= 0
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -DOPIE_NO_DEBUG -w
INCPATH   = -I. -I$(OPIEDIR)/include -I$(QTDIR)/include
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/decorations/libbluestorm.so.1.0.0
SCRIPTS  ?= ../../../../np1501/scripts
# The vendor linked the crt files of its own glibc build (crti.o/crtn.o carry its
# build path in their FILE symbols and DWARF); the rootfs has them.
VENDORCRT ?= ../../../../np1501/fullrootfs/usr/lib

TARGET    = libbluestorm.so.1.0.0
SONAME    = libbluestorm.so.1
OBJS      = bluestorm.o

# The vendor's build tree (RPATH only).
VENDORQT   = /home/log/gui/np1500/source/qt-2.3.10
VENDOROPIE = /home/log/gui/np1500/source/opie-1.2.0
ifeq ($(NATIVE),1)
LDEXTRA    =
else
LDEXTRA    = -Wl,-rpath,$(VENDORQT)/lib:$(VENDOROPIE)/plugins/decorations \
             $(if $(wildcard $(VENDORCRT)/crti.o),-B.vendorcrt/)
endif

all: $(TARGET)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

-include $(OBJS:.o=.d)

# Objects depend on the build settings: switching them rebuilds.
STAMP = .settings-$(NATIVE)
$(STAMP):
	@rm -f .settings-*; touch $@
$(OBJS): $(STAMP)

.vendorcrt:
	mkdir -p $@ && ln -sf $(abspath $(VENDORCRT))/crti.o $(abspath $(VENDORCRT))/crtn.o $@/

# NEEDED order as the vendor's: libqpe, libqte, libstdc++, libm, libgcc_s, libc.
$(TARGET): $(OBJS) $(if $(filter 0,$(NATIVE)),$(if $(wildcard $(VENDORCRT)/crti.o),.vendorcrt))
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,-soname,$(SONAME) \
		-Wl,--no-as-needed $(LDEXTRA) \
		-L$(OPIEDIR)/lib -L$(QTDIR)/lib -lqpe -lqte -lstdc++ -lm -lgcc_s -lc

RE = $(TC)readelf
check: $(TARGET)
	@for f in $(VENDOR):vendor $(TARGET):ours; do \
	  e=$${f%:*}; t=$${f##*:}; \
	  $(RE) -d $$e | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.$$t; \
	  $(RE) -DWs $$e | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.$$t; \
	  $(RE) -DWs $$e | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.$$t; \
	  $(RE) -Ws $$e | awk '/^Symbol table .\.symtab/{s=1} s && ($$4=="FUNC"||$$4=="OBJECT"||$$4=="FILE") && $$7!="UND" {print $$4, $$5, $$8}' | sort > symtab.$$t; \
	done
	@for k in dynamic exports imports symtab; do \
	  if diff $$k.vendor $$k.ours >/dev/null; then echo "$$k: identical"; \
	  else echo "$$k: $$(comm -23 $$k.vendor $$k.ours | wc -l) vendor-only, $$(comm -13 $$k.vendor $$k.ours | wc -l) ours-only"; fi; \
	done

sweep: $(TARGET)
	@python3 $(SCRIPTS)/symsweep.py $(VENDOR) $(TARGET) sweep.out
	@grep -v '^0 ' sweep.out || true
	@for s in .rodata .data .data.rel.ro; do \
	  $(TC)objcopy -O binary -j $$s $(VENDOR) sec.vendor; $(TC)objcopy -O binary -j $$s $(TARGET) sec.ours; \
	  cmp -s sec.vendor sec.ours && echo "$$s: identical" || echo "$$s: differs ($$(stat -c %s sec.vendor) vs $$(stat -c %s sec.ours) bytes)"; \
	done; rm -f sec.vendor sec.ours

fd: $(TARGET)
	@FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(VENDOR) $(TARGET) '$(F)'

clean:
	rm -rf *.o *.d $(TARGET) .vendorcrt .settings-* dynamic.* exports.* imports.* symtab.* sweep.out

.PHONY: all check sweep fd clean

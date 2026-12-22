# helpbrowser (NP1501 vendor build of the Opie help browser), built outside the qmake build:
#
#   make -f np1501.mk               build helpbrowser (MIPS toolchain on PATH, or TC=<prefix>)
#   make -f np1501.mk check         compare NEEDED, RPATH, dynamic exports and imports with
#                                   the vendor binary (VENDOR=<path>)
#   make -f np1501.mk sweep         strict per-function diff of every exported vendor
#                                   function (weak ones included), plus the data sections
#   make -f np1501.mk fd F=sym      strict diff of one function
#   make -f np1501.mk NATIVE=1 TC= QTDIR=<native Qt/Embedded 2.3.10> OPIEDIR=<native opie>
#                                   build for the host (no vendor RPATH)
#
# The file is called np1501.mk because the top-level Opie build writes a qmake Makefile
# here from helpbrowser.pro. The vendor build was the qmake one (release: -O2, Qt's
# -DQWS -fno-exceptions -fno-rtti, Rules.make's -DOPIE_NO_DEBUG), a plain executable
# (not a quick-app plugin), stripped. Objects in qmake order: SOURCES, then the moc file.

TC       ?= mipsel-linux-
OPIEDIR  ?= ../../..
QTDIR    ?= ../../../../qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
NATIVE   ?= 0
CXXFLAGS ?= -O2 -DQWS -fno-exceptions -fno-rtti -DOPIE_NO_DEBUG -w
INCPATH   = -I. -I$(OPIEDIR)/include -I$(QTDIR)/include
DEPFLAGS  = -MMD -MP
FW       ?= ../../../../np1501/fullrootfs
VENDOR   ?= $(FW)/mnt/ProgFS/QtPalmtop/bin/helpbrowser
SCRIPTS  ?= ../../../../np1501/scripts
# The vendor linked the crt files of its own glibc build (crt1.o/crti.o/crtn.o; the
# rootfs has them). With the toolchain's, only the empty .mdebug.abi32 section's sh_addr
# differs.
VENDORCRT ?= $(FW)/usr/lib

TARGET    = helpbrowser
OBJS      = helpbrowser.o magictextbrowser.o main.o moc_helpbrowser.o

# The vendor's Qt build tree (RPATH only).
VENDORQT  = /home/log/gui/np1500/source/qt-2.3.10
ifeq ($(NATIVE),1)
LDEXTRA   =
LIBPATHS  = -L$(OPIEDIR)/lib -L$(QTDIR)/lib
else
LDEXTRA   = -Wl,-rpath,$(VENDORQT)/lib $(if $(wildcard $(VENDORCRT)/crt1.o),-B.vendorcrt/)
# The firmware's own libraries (libqpe and libopiecore2 carry the vendor additions; the
# imported symbols' st_size comes from the libqte linked against).
LIBPATHS  = -L$(FW)/mnt/ProgFS/QtPalmtop/lib -L$(FW)/mnt/ProgFS/qt-2.3.10/lib -L$(FW)/lib -L$(FW)/usr/lib
endif

all: $(TARGET)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d)

# Objects depend on the build settings: switching them rebuilds.
STAMP = .settings-$(NATIVE)
$(STAMP):
	@rm -f .settings-*; touch $@
$(OBJS): $(STAMP)

.vendorcrt:
	mkdir -p $@ && ln -sf $(abspath $(VENDORCRT))/crt1.o $(abspath $(VENDORCRT))/crti.o \
		$(abspath $(VENDORCRT))/crtn.o $@/

# NEEDED order as the vendor's: libqpe, libopiecore2, libfreetype, libqte, libstdc++,
# libm, libgcc_s, libc.
$(TARGET): $(OBJS) $(if $(filter 0,$(NATIVE)),$(if $(wildcard $(VENDORCRT)/crt1.o),.vendorcrt))
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed $(LDEXTRA) $(LIBPATHS) \
		-lqpe -lopiecore2 -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc

RE = $(TC)readelf
check: $(TARGET)
	@for f in $(VENDOR):vendor $(TARGET):ours; do \
	  e=$${f%:*}; t=$${f##*:}; \
	  $(RE) -d $$e | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.$$t; \
	  $(RE) -DWs $$e | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.$$t; \
	  $(RE) -DWs $$e | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.$$t; \
	done
	@for k in dynamic exports imports; do \
	  if diff $$k.vendor $$k.ours >/dev/null; then echo "$$k: identical"; \
	  else echo "$$k: $$(comm -23 $$k.vendor $$k.ours | wc -l) vendor-only, $$(comm -13 $$k.vendor $$k.ours | wc -l) ours-only"; fi; \
	done
	@# The vendor binary is stripped; compare a stripped copy of ours byte for byte.
	@# Known residue (1 byte): the st_size of the import QFrame::drawFrame (vendor 1112,
	@# ours 1156) comes from the libqte linked against; the vendor linked an older libqte
	@# build than the one in its firmware.
	@$(TC)strip -o $(TARGET).stripped $(TARGET); \
	  n=$$(cmp -l $(VENDOR) $(TARGET).stripped | wc -l); \
	  echo "stripped file: $$(stat -c %s $(TARGET).stripped) bytes (vendor $$(stat -c %s $(VENDOR))), $$n bytes differ"; \
	  $(RE) -DWs $(VENDOR) | awk 'NR>2 {print $$9, $$4}' | sort > dynsize.vendor; \
	  $(RE) -DWs $(TARGET).stripped | awk 'NR>2 {print $$9, $$4}' | sort > dynsize.ours; \
	  diff dynsize.vendor dynsize.ours | grep '^[<>]' || true

# Every exported function of the vendor binary (it is stripped: no .symtab), paired by name.
sweep: $(TARGET)
	@n=0; bad=0; for s in $$($(RE) -DWs $(VENDOR) | awk 'NR>2 && $$5=="FUNC" && $$8!="UND" {print $$9}' | sort -u); do \
	  n=$$((n+1)); \
	  if FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(VENDOR) $(TARGET) "$$s" >/dev/null 2>&1; then :; \
	  else bad=$$((bad+1)); echo "differs: $$s"; fi; \
	done; echo "functions: $$((n-bad))/$$n identical"
	@for s in .rodata .data .data.rel.ro; do \
	  $(TC)objcopy -O binary -j $$s $(VENDOR) sec.vendor; $(TC)objcopy -O binary -j $$s $(TARGET) sec.ours; \
	  cmp -s sec.vendor sec.ours && echo "$$s: identical" || echo "$$s: differs ($$(stat -c %s sec.vendor) vs $$(stat -c %s sec.ours) bytes)"; \
	done; rm -f sec.vendor sec.ours

fd: $(TARGET)
	@FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(VENDOR) $(TARGET) '$(F)'

clean:
	rm -rf *.o *.d moc_*.cpp $(TARGET) $(TARGET).stripped .vendorcrt .settings-* dynamic.* exports.* imports.* dynsize.*

.PRECIOUS: moc_%.cpp
.PHONY: all check sweep fd clean

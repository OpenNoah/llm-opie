# libnmdesktop.so.1 reconstruction (NP1501, JZ4740, MIPS o32, Qt 2.3.10 / Opie): the
# desktop plugin bin/qpe loads from plugins/nmdesktop/ (dlopen + createNMDesktop; notes 42).
#
#   make            build libnmdesktop.so.1.0.0 (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports, imports and the .symtab
#                   FUNC/OBJECT/FILE names with the vendor plugin (VENDOR=<path>)
#   make sweep      strict per-function diff of every vendor .symtab function
#                   (np1501/scripts/symsweep.py), plus the data sections
#   make fd F=sym   strict diff of one function
#   make NATIVE=1 TC= QTDIR=<native Qt/Embedded 2.3.10> OPIEDIR=<native opie>
#                   build for the host (no vendor RPATH, no vendor crt files)
#
# The vendor build was a qmake release build (-O2 -fPIC; Qt flags -DQWS -fno-exceptions
# -fno-rtti), not stripped. Translation units in the vendor's link order (its FILE
# symbols), then the moc output of the headers with Q_OBJECT, as separate objects (each
# with its own static initialiser).
#
# NEEDED: libnmdesktopbase, librecorder (the PlayWAV* functions), libpthread, libqte,
# libstdc++, libm, libgcc_s, libc. libqpe is not linked: Config, AppLnk, AppLnkSet,
# NMQWidget and NMTitleButtonsInterface resolve through bin/qpe's libqpe, and
# B_IS_SXC_DESKTOP_SOUND_OPENG through bin/qpe itself.

TC       ?= mipsel-linux-
OPIEDIR  ?= ../..
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
MOC      ?= $(QTDIR)/bin/moc
NATIVE   ?= 0
NMDBASE  ?= ../libnmdesktopbase
RECORDER ?= ../librecorder
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the string
# literals. The toolchain's i386 cc1plus needs the gconv modules of the host-i386 sysroot
# it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
INCPATH   = -I. -I$(NMDBASE) -I$(OPIEDIR)/include -I$(OPIEDIR)/library -I$(QTINC)
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nmdesktop/libnmdesktop.so.1.0.0
SCRIPTS  ?= ../../../np1501/scripts
# The vendor linked the crt files of its own glibc build (crti.o/crtn.o carry its
# build path in their FILE symbols and DWARF); the rootfs has them.
VENDORCRT ?= ../../../np1501/fullrootfs/usr/lib

TARGET    = libnmdesktop.so.1.0.0
SONAME    = libnmdesktop.so.1
SRCS      = nsdsubiconareaview nsdapplistview nsdsubmenuview nsdanimateview desktopbar \
            nsdiconareaview nsdiconareaviewitem nsdtabview nsdtabviewitem nsdesktop
MOCS      = nsdsubiconareaview nsdapplistview nsdsubmenuview nsdanimateview desktopbar \
            nsdiconareaview nsdtabview nsdesktop
OBJS      = $(addsuffix .o,$(SRCS)) $(addprefix moc_,$(addsuffix .o,$(MOCS)))
LIBS      = $(NMDBASE)/libnmdesktopbase.so.1 $(RECORDER)/librecorder.so.1 -lpthread \
            -L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

# The vendor's build trees (RPATH): a different build root from the other plugins.
VENDORQT   = /home/1500/source/np1500_sdk/qt-2.3.10
VENDOROPIE = /home/1500/source/np1500_sdk/opie-1.2.0
ifeq ($(NATIVE),1)
LDEXTRA    =
else
LDEXTRA    = -Wl,-rpath,$(VENDORQT)/lib:$(VENDOROPIE)/plugins/nmdesktop \
             $(if $(wildcard $(VENDORCRT)/crti.o),-B.vendorcrt/)
endif

all: $(TARGET)

# Objects depend on the build settings: switching them rebuilds.
STAMP = .settings-$(NATIVE)
$(STAMP):
	@rm -f .settings-*; touch $@

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d)

$(OBJS): $(STAMP)

.vendorcrt:
	mkdir -p $@ && ln -sf $(abspath $(VENDORCRT))/crti.o $(abspath $(VENDORCRT))/crtn.o $@/

$(TARGET): $(OBJS) $(if $(filter 0,$(NATIVE)),$(if $(wildcard $(VENDORCRT)/crti.o),.vendorcrt))
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,-soname,$(SONAME) \
		-Wl,--no-as-needed $(LDEXTRA) $(LIBS)

RE = $(TC)readelf
check: $(TARGET)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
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
	rm -rf *.o *.d moc_*.cpp $(TARGET) .vendorcrt .settings-* dynamic.* exports.* imports.* symtab.* sweep.out

.PRECIOUS: moc_%.cpp

.PHONY: all check sweep fd clean

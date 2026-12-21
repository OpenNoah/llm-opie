# libtheme.so.1 (the NP1501 theme style plugin), built outside the qmake build:
#
#   make -f np1501.mk               build libtheme.so.1.0.1 (MIPS toolchain on PATH, or
#                                   TC=<prefix>)
#   make -f np1501.mk VENDORPATHS=1 the same with the Qt headers at the vendor's path
#                                   (see below); the build to compare with the vendor's
#   make -f np1501.mk check         compare NEEDED, SONAME, RPATH, exports, imports and the
#                                   .symtab FUNC/OBJECT names with the vendor plugin
#                                   (VENDOR=<path>)
#   make -f np1501.mk sweep         strict per-function diff of every vendor .symtab
#                                   function, plus the data sections
#   make -f np1501.mk fd F=sym      strict diff of one function
#   make -f np1501.mk NATIVE=1 TC= QTDIR=<native Qt/Embedded 2.3.10> OPIEDIR=<native opie>
#                                   build for the host (no vendor RPATH, no vendor crt files)
#   ... ODEBUG=0                    build without libopiecore2: the one remaining owarn
#                                   (OThemePixmap::setBorder, othemebase.h) becomes the
#                                   header-only no-op stream (THEME_NO_OPIECORE); NEEDED
#                                   then lacks libopiecore2.so.1
#
# The file is called np1501.mk because the top-level Opie build writes a qmake
# Makefile here from theme.pro. The vendor build was that qmake build in release mode
# (-O2 -fPIC; Qt flags -DQWS -fno-exceptions -fno-rtti; Rules.make adds OPIE_NO_DEBUG,
# so every odebug line compiles to nothing); not stripped. Units in theme.pro order,
# then the moc output of the HEADERS in their order (the vendor's FILE symbols).

TC       ?= mipsel-linux-
OPIEDIR  ?= ../../..
QTDIR    ?= ../../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
MOC      ?= $(QTDIR)/bin/moc
NATIVE   ?= 0
ODEBUG   ?= 1
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -DOPIE_NO_DEBUG -w
INCPATH   = -I. -I$(OPIEDIR)/include -I$(QTINC)
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/styles/libtheme.so.1.0.1
SCRIPTS  ?= ../../../../np1501/scripts
# The vendor linked the crt files of its own glibc build (crti.o/crtn.o carry its
# build path in their FILE symbols and DWARF); the rootfs has them.
VENDORCRT ?= ../../../../np1501/fullrootfs/usr/lib

TARGET    = libtheme.so.1.0.1
SONAME    = libtheme.so.1
SRCS      = ogfxeffect othemestyle othemebase themeset plugin
MOCS      = othemebase othemestyle themeset
OBJS      = $(addsuffix .o,$(SRCS)) $(addprefix moc_,$(addsuffix .o,$(MOCS)))
LIBS      = -lqpe -lopiecore2 -lqte -lstdc++ -lm -lgcc_s -lc
ifeq ($(ODEBUG),0)
CXXFLAGS += -DTHEME_NO_OPIECORE
LIBS     := $(filter-out -lopiecore2,$(LIBS))
endif

# The vendor's build trees: the RPATH, and QValueList's Q_ASSERT puts __FILE__ =
# $(VENDORQT)/include/qvaluelist.h into .rodata. VENDORPATHS=1 compiles with QTINC at
# that path; it does not exist here, so make runs itself again under bwrap in a private
# mount namespace (tmpfs over /home, the existing /home entries bound back, our Qt tree
# bound at $(VENDORQT)). Nothing is created on the real filesystem.
VENDORQT   = /home/log/gui/np1500/source/qt-2.3.10
VENDOROPIE = /home/log/gui/np1500/source/opie-1.2.0
VENDORPATHS ?= 0
ifeq ($(VENDORPATHS),1)
QTINC      = $(VENDORQT)/include
endif
ifeq ($(NATIVE),1)
LDEXTRA    =
else
LDEXTRA    = -Wl,-rpath,$(VENDORQT)/lib:$(VENDOROPIE)/plugins/styles \
             $(if $(wildcard $(VENDORCRT)/crti.o),-B.vendorcrt/)
endif

ifeq ($(VENDORPATHS)/$(VENDORNS),1/)
# Outside the namespace: run the requested goals once, inside it.
GOALS := $(or $(MAKECMDGOALS),all)
.PHONY: $(GOALS)
$(firstword $(GOALS)):
	bwrap --dev-bind / / --tmpfs /home \
		$(foreach d,$(wildcard /home/*),--bind $(d) $(d)) \
		--bind $(abspath $(QTDIR)) $(VENDORQT) \
		$(MAKE) -f np1501.mk VENDORNS=1 $(GOALS)
$(wordlist 2,$(words $(GOALS)),$(GOALS)):
	@:
else

all: $(TARGET)

# Objects depend on the build settings: switching them rebuilds.
STAMP = .settings-$(VENDORPATHS)-$(NATIVE)-$(ODEBUG)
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

# NEEDED order as the vendor's: libqpe, libopiecore2, libqte, libstdc++, libm,
# libgcc_s, libc.
$(TARGET): $(OBJS) $(if $(filter 0,$(NATIVE)),$(if $(wildcard $(VENDORCRT)/crti.o),.vendorcrt))
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,-soname,$(SONAME) \
		-Wl,--no-as-needed $(LDEXTRA) -L$(OPIEDIR)/lib -L$(QTDIR)/lib $(LIBS)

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
	rm -rf *.o *.d moc_*.cpp $(TARGET) .vendorcrt .settings-* dynamic.* exports.* imports.* symtab.* sweep.out

.PRECIOUS: moc_%.cpp

endif

.PHONY: all check sweep fd clean

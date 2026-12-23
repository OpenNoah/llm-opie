# translate (双向翻译, English-Chinese and Chinese-English text translation)
# reconstruction. An executable over the vendor libraries (libqpe, libnmui,
# libTTS, the dictionary query server). The vendor's program contains two
# translation engines, a commercial product; they are not in this repository.
# transengine.h is their interface.
#
#   make ENGINEDIR=dir   build translate with the engine sources in dir (needs
#                   the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED / imports / exports with the vendor binary
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#
# Flags: the vendor's leaf functions have no frame pointer (-O2); there is no
# .gcc_except_table, .eh_frame is 4 bytes and there are no typeinfo symbols:
# -fno-exceptions -fno-rtti.

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= ../../../np1501/fullrootfs/lib
USRLIB   ?= ../../../np1501/fullrootfs/usr/lib
QTLIBDIR ?= ../../../qt-2.3.10/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
MOC      ?= $(QTDIR)/bin/moc
CFLAGS   ?= -O2 -w
CFLAGS   += -finput-charset=UTF-8 -fexec-charset=GBK
# The translation engines, linked after the moc objects.
ENGINEDIR ?= .
ENGINES = transce.o transec.o transecdic.o transecgen.o transecana.o
# In the English to Chinese engine static functions that are called once are not
# inlined, and the vendor's functions are in the order of our source.
transec.o transecdic.o transecgen.o transecana.o: CFLAGS += -fno-unit-at-a-time
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the
# string literals. The toolchain's i386 cc1plus needs the gconv modules of the
# host-i386 sysroot it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
# The vendor dictionary libraries' headers (noah-libs/lib*/) and the shared
# app-side code (dictcommon/).
include ../dictcommon/dictinc.mk
INCPATH   = $(DICTINC) -I$(DICTLIBS)/libDictQueryServer -I$(DICTLIBS)/libnmui -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/translate
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

# The binary's RPATH names the vendor's SDK library directory.
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib

# Source files, in the vendor's link order (the order of their code in the
# vendor's .text). One object per vendor object.
GROUPS = mainwindow main formtextdefin translatemainwindow myqfiledialog \
         transextmsg mytts myskinbutton
OBJS   = $(addsuffix .o,$(GROUPS))

DEPS   = $(OBJS:.o=.d) $(ENGINES:.o=.d)

# Headers with Q_OBJECT, in the vendor's order of their moc objects.
MOCGROUPS = mainwindow translatemainwindow myqfiledialog transextmsg myskinbutton
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lopiecore2 -lnmui -lpthread -lTTS -lfreetype -lDictQueryServer \
       -lNMGui -lqte -lstdc++ -lm -lgcc_s -lc

all: translate

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

# The engines are C.
$(ENGINES): %.o: $(ENGINEDIR)/%.c
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) -I. -c $< -o $@

$(ENGINEDIR)/trans%.c:
	@echo "$@: the translation engines are not in this repository, set ENGINEDIR"; false

moc_%.cpp: %.h
	$(MOC) $< -o $@

moc_%.o: moc_%.cpp
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

-include $(DEPS)

translate: $(OBJS) $(MOCOBJS) $(ENGINES)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) $(ENGINES) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTLIBDIR) $(LIBS)

check: translate
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d translate | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d translate | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms translate | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms translate | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

fd: translate
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) translate '$(F)'

clean:
	rm -f *.o $(DEPS) moc_*.cpp translate needed.* rpath.* imports.* exports.*

.PRECIOUS: moc_%.cpp

.PHONY: all check fd clean

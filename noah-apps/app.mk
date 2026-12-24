# app.mk: common rules of the small vendor programs. The Makefile of a program sets
#   APP       name of the program
#   GROUPS    source files, in the vendor's link order
#   MOCGROUPS headers with Q_OBJECT, in the vendor's order of their moc objects
#   LIBS      libraries, in the order of the vendor's NEEDED entries
#   OPT       compiler flags (default -O2 -fno-exceptions -fno-rtti)
#   APPINC    further -I options
#   RPATH     the vendor's run path
# and includes this file. Targets:
#   make            build (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      NEEDED / RPATH / imports / exports / code against the vendor's binary
#   make fd F=sym   fdiff one function against the vendor (strict mode)

TC       ?= mipsel-linux-
TOP      ?= ../../..
FIRMWARE ?= $(TOP)/np1501/fullrootfs
VENDOR   ?= $(FIRMWARE)/mnt/ProgFS/QtPalmtop/bin/$(APP)
LIBDIR   ?= $(FIRMWARE)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(FIRMWARE)/lib
USRLIB   ?= $(FIRMWARE)/usr/lib
QTDIR    ?= $(TOP)/qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
OPT      ?= -O2 -fno-exceptions -fno-rtti
CXXFLAGS ?= $(OPT) -DQWS -w
CFLAGS   ?= $(OPT) -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the
# literals. The toolchain is an i386 build: gconv modules of its sysroot.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath $(TOP)/build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
ROOT     ?= ../..
INCPATH   = $(APPINC) -I. -I$(ROOT)/include -I$(ROOT)/library -I$(QTDIR)/include
DEPFLAGS  = -MMD -MP
SCRIPTS   = $(TOP)/np1501/scripts

OBJS     = $(addsuffix .o,$(GROUPS))
MOCOBJS  = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

all: $(APP)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

%.o: %.c
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d) $(MOCOBJS:.o=.d)

LINK ?= $(TC)g++
$(APP): $(OBJS) $(MOCOBJS)
	$(LINK) -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) -Wl,--no-as-needed \
		$(if $(RPATH),-Wl$(comma)-rpath$(comma)$(RPATH)) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)
comma := ,

# lists of one kind of names, vendor's against ours: silent means equal
check: $(APP)
	@for f in ours:$(APP) vendor:$(VENDOR); do n=$${f%%:*}; b=$${f#*:}; \
		readelf -dW $$b | grep -E 'NEEDED|RPATH' | sed 's/.*\[//' > needed.$$n; \
		readelf -W --dyn-syms $$b | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.$$n; \
		readelf -W --dyn-syms $$b | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$4, $$5, $$8}' | sort -u > exports.$$n; done
	@for k in needed imports exports; do diff $$k.vendor $$k.ours > $$k.diff && echo "$$k: identical" || { echo "$$k: DIFFERENT"; cat $$k.diff; }; done
	@python3 $(SCRIPTS)/ncmp.py $(VENDOR) $(APP) 2>/dev/null | head -20

fd: $(APP)
	@FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(VENDOR) $(APP) '$(F)'

clean:
	rm -f *.o *.d moc_*.cpp $(APP) needed.* imports.* exports.*

.PRECIOUS: moc_%.cpp
.PHONY: all check fd clean

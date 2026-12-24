# app.mk: common rules of the small vendor programs. The Makefile of a program sets
#   APP       name of the program
#   GROUPS    source files, in the vendor's link order
#   MOCGROUPS headers with Q_OBJECT, in the vendor's order of their moc objects
#   LIBS      libraries, in the order of the vendor's NEEDED entries
#   OPT       compiler flags (default -O2 -fno-exceptions -fno-rtti)
#   APPINC    further -I options
#   RPATH     the vendor's run path
#   MOCSRC    sources with Q_OBJECT that include their own .moc file
#   UIGROUPS  Qt Designer forms: <name>.ui gives <name>.h, <name>.cpp and its moc file
#   SONAME    set for a shared library: APP is its file name (OPT then needs -fPIC)
#   SHARED    the same for a library without a SONAME
#   LINK      $(TC)gcc for a C program
#   VENDORKEYS 1: the sources include vendorkeys.h, texts read from the firmware (vendorkeys/)
#   VENDORQT  the vendor's Qt tree (__FILE__ in the asserts of the Qt headers)
# and includes this file. Targets:
#   make            build (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      NEEDED / RPATH / imports / exports / code against the vendor's binary
#   make fd F=sym   fdiff one function against the vendor (strict mode)
#   make VENDORPATHS=1 [check]
#                   build with the Qt headers at the vendor's path (needs bwrap): the
#                   file names in the asserts are then the vendor's too

TC       ?= mipsel-linux-
TOP      ?= ../../..
FIRMWARE ?= $(TOP)/np1501/fullrootfs
VENDOR   ?= $(FIRMWARE)/mnt/ProgFS/QtPalmtop/$(if $(SONAME)$(SHARED),lib,bin)/$(APP)
LIBDIR   ?= $(FIRMWARE)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(FIRMWARE)/lib
USRLIB   ?= $(FIRMWARE)/usr/lib
QTDIR    ?= $(TOP)/qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
UIC      ?= $(QTDIR)/bin/uic
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
OPT      ?= -O2 -fno-exceptions -fno-rtti
CXXFLAGS ?= $(OPT) -DQWS -w
CFLAGS   ?= $(OPT) -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the
# literals. The toolchain is an i386 build: gconv modules of its sysroot.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath $(TOP)/build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
ROOT     ?= ../..
VENDORQT ?= $(patsubst %/lib,%,$(firstword $(subst :, ,$(RPATH))))
VENDORPATHS ?= 0
# A program without Qt has no such path.
ifeq ($(VENDORQT),)
override VENDORPATHS = 0
endif
QTINC     = $(if $(filter 1,$(VENDORPATHS)),$(VENDORQT),$(QTDIR))/include
INCPATH   = $(APPINC) -I. -I$(ROOT)/include -I$(ROOT)/library -I$(QTINC)
DEPFLAGS  = -MMD -MP
KEYDIR    = $(ROOT)/noah-apps/vendorkeys
SCRIPTS   = $(TOP)/np1501/scripts

OBJS     = $(addsuffix .o,$(GROUPS))
MOCOBJS  = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

ifeq ($(VENDORPATHS)/$(VENDORNS),1/)
# Outside the namespace: run the requested goals once, inside it.
GOALS := $(or $(MAKECMDGOALS),all)
.PHONY: $(GOALS)
$(firstword $(GOALS)):
	bwrap --dev-bind / / --tmpfs /home \
		$(foreach d,$(wildcard /home/*),--bind $(d) $(d)) \
		--bind $(abspath $(QTDIR)) $(VENDORQT) \
		$(MAKE) $(if $(firstword $(MAKEFILE_LIST)),-f $(firstword $(MAKEFILE_LIST))) VENDORNS=1 $(GOALS)
$(wordlist 2,$(words $(GOALS)),$(GOALS)):
	@:
else

all: $(APP)

# Objects depend on the header-path setting: switching VENDORPATHS rebuilds.
PATHSTAMP = .paths-$(VENDORPATHS).o
$(PATHSTAMP):
	@rm -f .paths-*; touch $@
$(OBJS) $(MOCOBJS): $(PATHSTAMP) $(firstword $(MAKEFILE_LIST))

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

%.o: %.c
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

%.moc: %.cpp
	$(MOC) $< -o $@

$(addsuffix .o,$(MOCSRC)): %.o: %.moc

$(addsuffix .h,$(UIGROUPS)): %.h: %.ui
	$(UIC) $< -o $@

$(addsuffix .cpp,$(UIGROUPS)): %.cpp: %.ui %.h
	$(UIC) -i $*.h $< -o $@

$(OBJS) $(MOCOBJS): $(addsuffix .h,$(UIGROUPS))

# The script runs each time, but writes the header only if a value changes.
ifeq ($(VENDORKEYS),1)
INCPATH += -I$(KEYDIR)
$(OBJS) $(MOCOBJS): $(KEYDIR)/vendorkeys.h
$(KEYDIR)/vendorkeys.h: FORCE
	@python3 $(KEYDIR)/vendorkeys.py $(FIRMWARE) $@
FORCE:
endif

-include $(OBJS:.o=.d) $(MOCOBJS:.o=.d)

LINK ?= $(TC)g++
$(APP): $(OBJS) $(MOCOBJS)
	$(LINK) $(if $(SONAME)$(SHARED),-shared) $(if $(SONAME),-Wl$(comma)-soname$(comma)$(SONAME)) -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) -Wl,--no-as-needed \
		$(if $(RPATH),-Wl$(comma)-rpath$(comma)$(RPATH)) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)
comma := ,

# lists of one kind of names, vendor's against ours: silent means equal
check: $(APP)
	@for f in ours:$(APP) vendor:$(VENDOR); do n=$${f%%:*}; b=$${f#*:}; \
		readelf -dW $$b | grep -E 'NEEDED|RPATH|SONAME' | sed 's/.*\[//' > needed.$$n; \
		readelf -W --dyn-syms $$b | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.$$n; \
		readelf -W --dyn-syms $$b | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$4, $$5, $$8}' | sort -u > exports.$$n; done
	@for k in needed imports exports; do diff $$k.vendor $$k.ours > $$k.diff && echo "$$k: identical" || { echo "$$k: DIFFERENT"; cat $$k.diff; }; done
	@python3 $(SCRIPTS)/ncmp.py $(VENDOR) $(APP) 2>/dev/null | head -20

fd: $(APP)
	@FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(VENDOR) $(APP) '$(F)'

clean:
	rm -f *.o *.d moc_*.cpp $(APP) needed.* imports.* exports.* .paths-* $(addsuffix .moc,$(MOCSRC)) \
		$(addsuffix .h,$(UIGROUPS)) $(addsuffix .cpp,$(UIGROUPS))

endif

.PRECIOUS: moc_%.cpp
.PHONY: all check fd clean

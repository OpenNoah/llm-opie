# libdms (数学画板, dynamic geometry, V1.00) reconstruction, IN PROGRESS: only the objects
# listed here exist (np1501/notes/55-dms.md).
#
#   make            compile the objects and link them into dms-part.so for comparing
#   make cmp        compare it with the vendor library function by function
#
# Flags: -O2 -fPIC; no .gcc_except_table and no typeinfo: -fno-exceptions -fno-rtti.

TC       ?= mipsel-linux-
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
# The sources are UTF-8, the strings in the binary GBK (see ../../noah-apps/HandBookcase).
CXXFLAGS += -fPIC -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libdms.so
NCMP     ?= ../../../np1501/scripts/ncmp.py
INCPATH   = -I. -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP

GROUPS    = myqtable myqheader
MOCGROUPS = myqtable myqheader
OBJS      = $(addsuffix .o,$(GROUPS)) $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

all: dms-part.so

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d)

dms-part.so: $(OBJS)
	$(TC)g++ -shared -o $@ $(OBJS)

cmp: dms-part.so
	-python3 $(NCMP) $(VENDOR) dms-part.so

clean:
	rm -f *.o *.d moc_*.cpp dms-part.so

.PRECIOUS: moc_%.cpp
.PHONY: all cmp clean

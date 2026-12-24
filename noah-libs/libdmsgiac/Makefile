# libdmsgiac.so of 数学画板 (dms): the calls into Giac. np1501/notes/55-dms.md
#
#   make         build it against the vendor's libgiac (which is not in the tree)
#   make cmp     compare it with the vendor library function by function
#   make check   compare NEEDED, SONAME, RPATH, exports and imports
#   make host    build host/libdmsgiac.so against a current Giac: GIACSRC=<source>, patched with patches/, and
#                GIACBUILD=<build directory>, configured with -DDOUBLEVAL in CXXFLAGS; HOSTQTINC, HOSTQTLIB for Qt.
#                Without -fno-exceptions: libdms catches what Giac throws.
#
# Flags: -O2; no .gcc_except_table and no typeinfo: -fno-exceptions -fno-rtti.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
CXXFLAGS ?= -O2 -fPIC -fno-exceptions -fno-rtti -DQWS -w
VENDOR   ?= $(LIBDIR)/libdmsgiac.so
NCMP     ?= ../../../np1501/scripts/ncmp.py
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
INCPATH   = -I. -I../libdms -I$(QTINC)
LIBS      = -lgiac -lgmp -lmpfr -lqte -lstdc++ -lm -lgcc_s -lc

TARGET = libdmsgiac.so
OBJS   = dmsgiac.o

all: $(TARGET)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) -MMD -MP $(INCPATH) -c $< -o $@

-include $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)

HOSTCXX   ?= g++
HOSTQTINC ?= $(QTINC)
HOSTQTLIB ?= $(QTDIR)/lib
HOSTFLAGS ?= -O2 -fPIC -fno-rtti -fwrapv -fno-strict-aliasing -DQWS -w
# as Giac's own files are compiled
GIACFLAGS  = -DDOUBLEVAL -DHAVE_CONFIG_H -DIN_GIAC -DUSE_OBJET_BIDON -DGIAC_GENERIC_CONSTANTS -DTIMEOUT \
             -U_GLIBCXX_ASSERTIONS -I$(GIACBUILD) -I$(GIACBUILD)/src -I$(GIACSRC)/src

host: host/$(TARGET)

host/$(TARGET): dmsgiac.cpp giachost.h dmsgiacprograms.h
	@test -n "$(GIACSRC)" -a -n "$(GIACBUILD)" || { echo "GIACSRC= and GIACBUILD= are needed"; exit 1; }
	@mkdir -p host
	$(HOSTCXX) $(HOSTFLAGS) -fpermissive $(GIACFLAGS) -I. -I../libdms -I$(HOSTQTINC) -c dmsgiac.cpp -o host/dmsgiac.o
	$(HOSTCXX) -shared -o $@ host/dmsgiac.o -L$(GIACBUILD)/src/.libs -lgiac -L$(HOSTQTLIB) -lqte

cmp: $(TARGET)
	-python3 $(NCMP) $(VENDOR) $(TARGET)

check: $(TARGET)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d $(TARGET) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)nm -D --defined-only $(TARGET) | awk '{print $$2, $$3}' | sort -k2 > exports.ours
	@$(TC)nm -D --defined-only $(VENDOR) | awk '{print $$2, $$3}' | sort -k2 > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)nm -D -u $(TARGET) | awk '{print $$NF}' | sort -u > imports.ours
	@$(TC)nm -D -u $(VENDOR) | awk '{print $$NF}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f *.o *.d *.ours *.vendor $(TARGET)
	rm -rf host

.PHONY: all host cmp check clean

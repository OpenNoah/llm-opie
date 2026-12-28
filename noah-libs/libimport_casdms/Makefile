# libimport_casdms.so: the widgets of cas and dms for libnflash_nor_ctrl.so. np1501/notes/55-dms.md
#
#   make         build it against the vendor's libcas and libdms
#   make cmp     compare it with the vendor library function by function
#   make check   compare NEEDED, SONAME, RPATH, exports and imports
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
VENDOR   ?= $(LIBDIR)/libimport_casdms.so
NCMP     ?= ../../../np1501/scripts/ncmp.py
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
INCPATH   = -I. -I../libdms -I../../include -I../../library -I../../noah-apps/nkpublic/src -I$(QTINC) -I../libcas
LIBS      = -lcas -ldms -lqte -lstdc++ -lm -lgcc_s -lc

TARGET = libimport_casdms.so
OBJS   = import_casdms.o

all: $(TARGET)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) -MMD -MP $(INCPATH) -c $< -o $@

-include $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)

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

.PHONY: all cmp check clean

# libdictDataParser.so reconstruction (NP1501, JZ4740, MIPS o32, g++ 4.1.2).
#
#   make            build libdictDataParser.so (MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor library
#   make sweep      strict fdiff of every exported function against the vendor
#   make fd F=sym   strict fdiff of one function
#
# The entry parsers of the dictionary apps: ParserBase and one class per dictionary format,
# and ParseFactory, which picks the parser for a dictionary id. Flags: -O2 -fPIC
# -fno-exceptions -fno-rtti, as the other dictionary libraries. No class is a QObject (no
# moc). The vendor has no SONAME; its RPATH names the vendor's SDK directory. Objects in the
# vendor's address order, one per class. The library's own class headers are private: the
# apps use dictdataparser.h (and lmddparser.h). The sweep counts fdiff's MISSING lines (a
# function the vendor exports that we lack) as differences.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
CXXFLAGS ?= -O2 -fPIC -fno-exceptions -fno-rtti -DQWS -w
DEFINES   = -DDICTDATAPARSER_LIBRARY
INCPATH   = -I. -I../libDictQueryClient -I../libDictEngine -I../../include -I../../library -I$(QTDIR)/include
DEPFLAGS  = -MMD -MP
VENDOR   ?= $(LIBDIR)/libdictDataParser.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib

TARGET = libdictDataParser.so
SRCS   = parserbase parsefactory chsparser ntparser gcparser longmanentryparser mullangparser \
         necentryparser nkbparser changbeiparser engengparser abbrevparser xhsyparser \
         ntceparser dmparser idiomparser gradeparser oxparser lmceparser lmddentryparser
OBJS   = $(addsuffix .o,$(SRCS))
LIBS   = -lqpe -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc

all: $(TARGET)

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEFINES) $(DEPFLAGS) $(INCPATH) -c $< -o $@

-include $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTDIR)/lib $(LIBS)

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

sweep: $(TARGET)
	@n=0; t=0; for s in $$($(TC)nm -D --defined-only $(VENDOR) | awk '($$2=="T"||$$2=="W") && $$3!="_init" && $$3!="_fini" && $$3!="_ftext" {print $$3}'); do \
		t=$$((t+1)); d=$$(FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $$s 2>&1 | grep -c '^[<>]\|^MISSING'); \
		[ $$d = 0 ] && n=$$((n+1)) || echo "$$d $$s"; done; echo "identical: $$n / $$t"

fd: $(TARGET)
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $(F)

clean:
	rm -f *.o *.d $(TARGET) t.so needed.* exports.* imports.*

.PHONY: all check sweep fd clean

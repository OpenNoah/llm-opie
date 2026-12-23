# libbtsoft.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2): the search engine of the
# book packs, CLucene 0.9.10 with the vendor's changes, see ../../../np1501/notes/46-libbtsoft.md.
#
#   make CLUCENE=<dir>        build libbtsoft.so (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make CLUCENE=<dir> host   build host/libbtsoft.so with the host compiler (x86-64)
#   make CLUCENE=<dir> check  compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#                             library (VENDOR=<path>)
#   make CLUCENE=<dir> fd F=sym   strict diff of one function against the vendor
#   make tests                build the search test for both (tests/btsearch.cpp)
#
# CLUCENE is the unpacked upstream release clucene-0.9.10.tar.gz (2005-11-08, SourceForge,
# md5 1401b73a17ae098ab1d67a9ae36a4397; LGPL 2.1 or Apache 2.0). It is not in this tree. It is
# copied to objs/src and patched there; configure is not run (the release has the
# clucene-config.h that the vendor used).
#
# patches/ (in brackets: what the vendor changed)
#   01 tokenizer: 0.9.16a's StandardTokenizer with the vendor's changes, 900 character words,
#      no stop words
#   02 query lexer: terms end only at spaces, OZZ PY SZU for AND OR NOT
#   03 hits: doc() returns the topic number, at most 10001 documents
#   04 CompoundFileReader does not close the stream twice
#   05 float_t: ours, no effect on MIPS; the same order of results on x86-64

TC       ?= mipsel-linux-
HOSTCXX  ?= g++
CXXFLAGS ?= -g -O2
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libbtsoft.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
RPATH    ?= /opt/mipseltools-gcc4-lnx26/mipsel-linux/lib

OURS    = read_zip.h read_zip.cpp TcharAnalyzer.h TcharAnalyzer.cpp ZIPDirectory.h ZIPDirectory.cpp
PATCHES = $(sort $(wildcard patches/*.patch))

# Objects in the vendor's order of directories; ZIPDirectory last in store/.
DIRS = util store debug analysis analysis/standard document index queryParser search
SRC  = $(patsubst $(CLUCENE)/src/CLucene/%.cpp,%,$(sort $(wildcard $(CLUCENE)/src/CLucene/$(1)/*.cpp)))
OBJ  = $(call SRC,config) StdHeader read_zip TcharAnalyzer \
       $(foreach d,$(DIRS),$(call SRC,$(d)) $(if $(filter store,$(d)),store/ZIPDirectory))
MOBJS = $(patsubst %,objs/mips/%.o,$(OBJ))
HOBJS = $(patsubst %,objs/host/%.o,$(OBJ))

all: libbtsoft.so
host: host/libbtsoft.so

# The patched source tree.
objs/src.stamp: $(OURS) $(PATCHES)
	@test -f "$(CLUCENE)/src/CLucene/StdHeader.h" || { echo "set CLUCENE=<unpacked clucene-0.9.10>"; exit 1; }
	rm -rf objs/src && mkdir -p objs/src
	cp -r "$(CLUCENE)/src/CLucene" "$(CLUCENE)/src/CLucene.h" objs/src/
	for p in $(PATCHES); do patch -s -d objs/src -p1 < $$p || exit 1; done
	cp read_zip.h read_zip.cpp TcharAnalyzer.h TcharAnalyzer.cpp objs/src/CLucene/
	cp ZIPDirectory.h ZIPDirectory.cpp objs/src/CLucene/store/
	touch $@

objs/mips/%.o: objs/src.stamp
	@mkdir -p $(dir $@)
	$(TC)g++ $(CXXFLAGS) -w -Iobjs/src -fPIC -DPIC -c objs/src/CLucene/$*.cpp -o $@

objs/host/%.o: objs/src.stamp
	@mkdir -p $(dir $@)
	$(HOSTCXX) $(CXXFLAGS) -w -Iobjs/src -fPIC -DPIC -c objs/src/CLucene/$*.cpp -o $@

# Libraries in libtool's order, as in the vendor's NEEDED.
libbtsoft.so: $(MOBJS)
	$(TC)g++ -shared -Wl,-soname,libclucene.so.0 -Wl,-rpath,$(RPATH) $(MOBJS) -o $@ \
		-nodefaultlibs -lstdc++ -lm -lc -lgcc_s

host/libbtsoft.so: $(HOBJS)
	@mkdir -p host
	$(HOSTCXX) $(CXXFLAGS) -shared -Wl,-soname,libclucene.so.0 $(HOBJS) -o $@

tests: tests/btsearch.mips tests/btsearch.host
tests/btsearch.mips: tests/btsearch.cpp
	$(TC)g++ -O1 $< -o $@ -ldl
tests/btsearch.host: tests/btsearch.cpp
	$(HOSTCXX) -O1 $< -o $@ -ldl

check: libbtsoft.so
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libbtsoft.so | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@-diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs libbtsoft.so | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"
	@$(TC)readelf -DWs libbtsoft.so | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"

fd: libbtsoft.so
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) libbtsoft.so '$(F)'

clean:
	rm -rf objs host libbtsoft.so tests/btsearch.mips tests/btsearch.host dynamic.* exports.* imports.*

.PHONY: all host tests check fd clean

# searchall (诺亚词霸, the search across all dictionaries) reconstruction. An
# executable over the vendor libraries (libqpe, libnmui, libqte, the dictionary
# engine, widget, query, capture-word, pronunciation, TTS and read-after
# libraries).
#
#   make            build searchall (needs the MIPS toolchain on PATH, or TC=<prefix>)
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
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
# The vendor's sources were GBK; ours are UTF-8 and the compiler converts the
# string literals. The toolchain's i386 cc1plus needs the gconv modules of the
# host-i386 sysroot it was built against for that.
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=GBK
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
# The vendor dictionary libraries' headers (noah-libs/lib*/) and the shared
# app-side code (dictcommon/).
include ../dictcommon/dictinc.mk
INCPATH   = $(DICTINC) -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/searchall
FDIFF    ?= ../../../np1501/scripts/fdiff.sh

# The vendor SDK's Qt tree: the binary's RPATH names its lib directory.
VENDORQT  = /home/1500/source/np1500_sdk/qt-2.3.10
RPATH    ?= $(VENDORQT)/lib

# Source files, in the vendor's link order (the order of their code in the
# vendor's .text). One object per vendor object. The last three are
# libStudyEngine's sources: the library's My* classes come from this program.
STUDY  = $(DICTLIBS)/libStudyEngine
GROUPS = main ksmainwindow kssearchdict ksselectdict ksattributewnd ksattrlistwnd \
         ksextmsg kswaiting cbdisplay cbdisplayexam cbanswerresult cbdisplaytext \
         mybutton mynmqtextview mycaptureword
OBJS   = $(addsuffix .o,$(GROUPS))
DEPS   = $(OBJS:.o=.d)

# Headers with Q_OBJECT, in the vendor's order of their moc objects (linked
# after all the sources). nmqtextview.h is libNMGui's: the vendor's program has
# a second copy of its metaobject.
MOCGROUPS = ksmainwindow kssearchdict ksselectdict ksattributewnd ksattrlistwnd \
            ksextmsg kswaiting cbdisplay cbdisplayexam cbanswerresult cbdisplaytext \
            nmqtextview mycaptureword
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

vpath mybutton.cpp $(STUDY)
vpath mynmqtextview.cpp $(STUDY)
vpath mycaptureword.cpp $(STUDY)
vpath mycaptureword.h $(STUDY)
vpath nmqtextview.h $(DICTLIBS)/libNMGui

# NEEDED order matches the vendor binary (its own: libnmui second).
LIBS = -lqpe -lnmui -lDictQueryClient -lDictQueryServer -lNMCommonWidget -lNMGui -lTTS \
       -ldictDataParser -lDictEngine -lpcre -lCaptureWord -lspeakword -lmadplayer \
       -lSysThread -lreadafter -lrecorder -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc


all: searchall


%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

# The path moc writes for a header of another directory is not needed: -I has it.

moc_%.o: moc_%.cpp
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

-include $(DEPS)


searchall: $(OBJS) $(MOCOBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) $(MOCOBJS) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) -L$(QTLIBDIR) $(LIBS)

check: searchall
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d searchall | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@-diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -d searchall | grep RPATH | sed 's/.*\[//' > rpath.ours
	@$(TC)readelf -d $(VENDOR) | grep RPATH | sed 's/.*\[//' > rpath.vendor
	@-diff rpath.vendor rpath.ours && echo "RPATH: identical"
	@readelf -W --dyn-syms searchall | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"
	@readelf -W --dyn-syms searchall | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.ours
	@readelf -W --dyn-syms $(VENDOR) | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$8}' | sort -u > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"

fd: searchall
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) searchall '$(F)'

clean:
	rm -f *.o $(DEPS) moc_*.cpp searchall needed.* rpath.* imports.* exports.*

.PRECIOUS: moc_%.cpp

.PHONY: all check fd clean

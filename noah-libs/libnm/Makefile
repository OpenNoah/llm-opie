# libnm.so.1 reconstruction (NP1501, JZ4740, MIPS o32, Qt 2.3.10 / Opie).
#
#   make            build libnm.so.1 (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make check      compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#                   library (VENDOR=<path>)
#
# Sources are split by class group: one <group>.h/<group>.cpp pair per group. Groups whose
# header declares Q_OBJECT get a moc file (host moc from the Qt 2.3.10 tree).

TC       ?= mipsel-linux-
OPIEDIR  ?= ../..
QTDIR    ?= ../../../qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fPIC -DQWS -fno-exceptions -fno-rtti -w
INCPATH  = -I$(OPIEDIR)/include -I$(QTDIR)/include
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnm.so.1

# The vendor's build tree: the library's RPATH names its Qt and Opie lib directories (no
# __FILE__ or other build-tree strings in this library, so no vendor-path build mode).
VENDORQT   = /home/log/gui/np1500/source/qt-2.3.10
VENDOROPIE = /home/log/gui/np1500/source/opie-1.2.0
RPATH     ?= $(VENDORQT)/lib:$(VENDOROPIE)/lib

GROUPS = nmmsgbutton rcbbutton nmpushbutton nmtapbutton nmcheckbox nmradiobutton nmlabel nmlineedit nmslider nmimagesets nmradiosview nmfontsetting nmdialog nmpopupdialog nmpopupmenu nmanimationdialog nminputdialog nmmessagedialog nmpopupinputdialog nmstyle ringconfirmbox

SRCS = $(addsuffix .cpp,$(GROUPS))
OBJS = $(addsuffix .o,$(GROUPS))
# Groups whose header has Q_OBJECT (their .cpp includes the moc output).
MOCGROUPS = nmpushbutton nmtapbutton nmcheckbox nmradiobutton nmlabel nmlineedit nmslider nmimagesets nmradiosview nmfontsetting nmdialog nmpopupdialog nmpopupmenu nmanimationdialog nminputdialog nmmessagedialog ringconfirmbox
MOCS = $(addsuffix .moc,$(MOCGROUPS))

all: libnm.so.1

%.moc: %.h
	$(MOC) $< -o $@

%.o: %.cpp %.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

$(addsuffix .o,$(MOCGROUPS)): $(MOCS)

# Every object depends on every header: a changed class declaration changes the vtables.
$(OBJS): $(wildcard *.h)

# NEEDED order matches the vendor: libqte, libstdc++, libm, libgcc_s, libc.
libnm.so.1: $(OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) -Wl,-soname,libnm.so.1 \
		-Wl,-rpath,$(RPATH) -L$(QTDIR)/lib -lqte -lstdc++ -lm -lgcc_s -lc

check: libnm.so.1
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d libnm.so.1 | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs libnm.so.1 | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"
	@$(TC)readelf -DWs libnm.so.1 | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f $(OBJS) $(MOCS) libnm.so.1 dynamic.* needed.* exports.* imports.*

.PHONY: all check clean

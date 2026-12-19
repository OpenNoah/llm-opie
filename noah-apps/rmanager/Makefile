# rmanager (NP1501 file manager) reconstruction. An executable over the vendor libraries
# (libqpe, libopiecore2, libnmui, libfreetype, libqte), like the SciCal shim.
#
#   make            build rmanager (needs the MIPS toolchain on PATH, or TC=<prefix>)
#   make objs       compile the sources only
#   make partial    link librmanager-partial.so from the objects present (exports check)
#   make check      compare NEEDED and the dynamic exports with the vendor binary
#
# LIBDIR holds the vendor libraries (rmanager links them the way SciCal does).

TC       ?= mipsel-linux-
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
QTLIBDIR ?= ../../../qt-2.3.10/lib
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
MOC      ?= $(QTDIR)/bin/moc
OPIEINC  ?= ../../include
NMINC    ?= ../../library
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
INCPATH   = -I$(OPIEINC) -I$(NMINC) -I$(QTINC)
VENDOR   ?= rmanager.vendor

# Source groups (one .h/.cpp pair each).
GROUPS = nmfileitem nmfiletypeiconset nmshiftlabel nmfilerename nmdirectorycreate nmresultitem nmfilesearch nmsearchresult nmresultview nmfileview nmfilebrowser
SRCS   = $(addsuffix .cpp,$(GROUPS))

# Translation units as in the vendor build: two of them combine three groups
# each (see tu_filebrowser.cpp / tu_searchresult.cpp); the others are single
# groups. Listed in the vendor's link order.
TU_FB   = nmfileview nmfilebrowser nmfileitem
TU_SR   = nmsearchresult nmresultview nmresultitem
UNITS   = tu_filebrowser nmfilerename main nmdirectorycreate nmfilesearch tu_searchresult nmfiletypeiconset nmshiftlabel
OBJS    = $(addsuffix .o,$(UNITS))

# NEEDED order matches the vendor binary.
LIBS = -lqpe -lopiecore2 -lnmui -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc

all: rmanager

# Groups whose header has Q_OBJECT get a moc file (host moc from the Qt 2.3.10 tree).
MOCGROUPS = nmshiftlabel nmfilerename nmdirectorycreate nmfilesearch nmsearchresult nmresultview nmfileview nmfilebrowser
MOCS = $(addsuffix .moc,$(MOCGROUPS))

%.moc: %.h
	$(MOC) $< -o $@

%.o: %.cpp %.h
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

$(OBJS): $(MOCS)

tu_filebrowser.o: tu_filebrowser.cpp $(addsuffix .cpp,$(TU_FB)) $(addsuffix .h,$(TU_FB))
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

tu_searchresult.o: tu_searchresult.cpp $(addsuffix .cpp,$(TU_SR)) $(addsuffix .h,$(TU_SR))
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

main.o: main.cpp
	$(TC)g++ $(CXXFLAGS) $(INCPATH) -c $< -o $@

objs: $(OBJS)

# No -rdynamic: the vendor executable exports only what its GOT needs (no C2/D2
# constructor variants, no 2-argument tr(), no unreferenced vtables).
rmanager: $(OBJS)
	$(TC)g++ -nodefaultlibs -o $@ $(OBJS) -Wl,--no-as-needed -L$(LIBDIR) -L$(QTLIBDIR) $(LIBS) -Wl,--as-needed

partial: $(filter-out main.o,$(OBJS))
	$(TC)g++ -shared -nodefaultlibs -o librmanager-partial.so $(filter-out main.o,$(OBJS)) -L$(LIBDIR) -L$(QTLIBDIR) -lqpe -lopiecore2 -lnmui -lqte -lstdc++ -lm -lgcc_s -lc

check: rmanager
	@$(TC)readelf -d rmanager | grep NEEDED | sed 's/.*\[//' > needed.ours
	@$(TC)readelf -d $(VENDOR) | grep NEEDED | sed 's/.*\[//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical"
	@$(TC)readelf -DWs rmanager | awk 'NR>2 && $$8!="UND" && $$5!="LOCAL" {print $$NF}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" && $$5!="LOCAL" {print $$NF}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical"

clean:
	rm -f $(addsuffix .o,$(GROUPS)) $(OBJS) $(MOCS) rmanager librmanager-partial.so needed.* exports.* imports.*

.PHONY: all objs partial check clean

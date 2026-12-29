# libdms (数学画板, dynamic geometry, V1.00), reconstruction. The units are in units-a.mk and units-b.mk (np1501/notes/55-dms.md).
#
#   make            compile the objects and link them into dms-part.so for comparing
#   make libdms.so  the complete library: with the NK2 framework (NKPUBLIC, NK2OLD) and the vendor's NEEDED
#   make check      compare NEEDED, RPATH, exports and imports of libdms.so
#   make cmp        compare it with the vendor library function by function
#   make layoutcheck  check class sizes, member offsets and virtual tables against the
#                     vendor library (32-bit MIPS layout only)
#
# Flags: -O2 -fPIC; no .gcc_except_table and no typeinfo: -fno-exceptions -fno-rtti.

TC       ?= mipsel-linux-
QTDIR    ?= ../../../qt-2.3.10
QTINC    ?= $(QTDIR)/include
OPIEINC  ?= ../../include
LIBINC   ?= ../../library
NKPUBLIC ?= ../../noah-apps/nkpublic/src
MOC      ?= $(QTDIR)/bin/moc
CXXFLAGS ?= -O2 -fno-exceptions -fno-rtti -DQWS -w
# The sources are UTF-8, the strings in the binary GBK (see ../../noah-apps/HandBookcase).
CXXFLAGS += -fPIC -finput-charset=UTF-8 -fexec-charset=GBK
# Not on the device: the exceptions of Giac are caught in the wrappers around its calls.
ifeq ($(findstring mips,$(TC)),)
dmsgiacfunction.o: CXXFLAGS += -fexceptions
endif
export GCONV_PATH ?= $(abspath ../../../build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libdms.so
NCMP     ?= ../../../np1501/scripts/ncmp.py
INCPATH   = -I. -I$(NKPUBLIC) -I$(OPIEINC) -I$(LIBINC) -I$(QTINC)
DEPFLAGS  = -MMD -MP

# All in the vendor's link order. The desktop build reads these three lists too.
include units-a.mk
include units-b.mk
GROUPS    = $(UNITS_A) $(UNITS_B)
MOCGROUPS = dms mainwindow dmathview dmspoint dmssetratiodlg dmssetsegmentlengthdlg dmsfiveconic dmscartoondlg \
            dmsbaseattribute dmsfunctiondlg dmsdrawfunctiondlg dmsdrawfunchelpdlg dmspropertydlg dmspopupmenu \
            translatedlg nk2colordialog dmssetnpdlg dmsinput dmscanvas dmslink dmsmovedlg presslabel dmsconfigdlg \
            dmsdialog dmsmovenamedlg dmsparameterpoint dmssetrootndlg dmsguganfrm dmsgroup dmstangram dmstangramdlg \
            dmsconicbase dmssetmapdlg dmssimulatedlg dmshidenamedlg dmslinearplanning mylabel dmslineardialog \
            dmsimagedialog dmsnameposdlg dmsiteratenet dmsfunctionconic dmsfunctionconicdlg \
            dmsbinarysolvefunctiondlg dmsnewtonsolvefunctiondlg dmsintegraldlg dmspntitrdlg dmspntiterate \
            dmsstatsettingdlg dmsnumberlineedit dmspointlink dmsstattable dmsstatputinsettingdlg \
            dmsstatfinddatasettingdlg dmsgraphic dmsgraphicwizard dmsgraphicwidget dmsstattablesetdlg \
            dmsstatparametersetdlg dmsstatresultdlg dmsstatquestiondlg dmsstatplotdlg dmsstatspinbox \
            dmsstatpalettedlg dmsstatcalculatordlg dmsstathelpdlg dmswaitingdlg dmsmovecontroldlg dmsshowwidget \
            dmsthermometerdlg dmsmessagebox dmsrecord dmsaction dmseditttstextdlg dmsfuntabledlg dmsinequalarea \
            dmsinequaldialog dmsctrlbutton dmsstatemess dmsmuldocdialog dmsvariablecolordlg dmsmovebtndlg \
            cmathparser autoinfomationdlg mynumberlineedit nk2savefiledlg cdinputdialog dmsskinbutton \
            buffonthrowingpin myqtable myqheader mytoolbar
UNITOBJS  = $(addsuffix .o,$(GROUPS))
MOCOBJS   = $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))
OBJS      = $(UNITOBJS) $(MOCOBJS)

all: dms-part.so

%.o: %.cpp
	$(TC)g++ $(CXXFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

# The geometry units are C.
%.o: %.c
	$(TC)gcc -O2 -w -fPIC $(DEPFLAGS) -I. -c $< -o $@

moc_%.cpp: %.h
	$(MOC) $< -o $@

-include $(OBJS:.o=.d) layoutcheck.d

dms-part.so: $(OBJS)
	$(TC)g++ -shared -o $@ $(OBJS)

# The library as it is installed.
LIBDIR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= ../../../np1501/fullrootfs/lib
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
NK2OLD   ?= ../../noah-apps/nk2public/src
NK2GROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2config \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2loadpixmap nk2table nk2widget nk2pushbutton nk2tool mytoolbar
NK2MOC    = $(filter-out nk2config nk2loadpixmap nk2tool,$(NK2GROUPS))
NK2OBJS   = $(addprefix nk2/,$(addsuffix .o,$(NK2GROUPS)) $(addprefix moc_,$(addsuffix .o,$(NK2MOC))))
NK2INC    = -I$(NKPUBLIC) -I$(NK2OLD) $(INCPATH)

nk2/moc_%.cpp: $(NKPUBLIC)/%.h
	@mkdir -p nk2
	$(MOC) $< -o $@
nk2/moc_%.cpp: $(NK2OLD)/%.h
	@mkdir -p nk2
	$(MOC) $< -o $@
nk2/moc_%.o: nk2/moc_%.cpp
	$(TC)g++ $(CXXFLAGS) $(NK2INC) -c $< -o $@
nk2/%.o: $(NKPUBLIC)/%.cpp
	@mkdir -p nk2
	$(TC)g++ $(CXXFLAGS) $(NK2INC) -c $< -o $@
nk2/%.o: $(NK2OLD)/%.cpp
	@mkdir -p nk2
	$(TC)g++ $(CXXFLAGS) $(NK2INC) -c $< -o $@

libdms.so: $(OBJS) $(NK2OBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(UNITOBJS) $(addprefix nk2/,$(addsuffix .o,$(NK2GROUPS))) $(filter-out moc_mytoolbar.o,$(MOCOBJS)) $(addprefix nk2/moc_,$(addsuffix .o,$(NK2MOC))) -Wl,--no-as-needed -Wl,-rpath,$(RPATH) \
		-Wl,-rpath-link,$(LIBDIR):$(SYSLIB) -L$(QTDIR)/lib -L$(LIBDIR) -L$(SYSLIB) -lqpe -lnmui -lpthread -lqte -lstdc++ -lm -lgcc_s -lc

check: libdms.so
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@for f in $(VENDOR):vendor libdms.so:ours; do n=$${f#*:}; l=$${f%:*}; \
	  $(TC)readelf -d $$l | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.$$n; \
	  $(TC)nm -D --defined-only $$l | awk '{print $$2, $$3}' | sort -k2 > exports.$$n; \
	  $(TC)nm -D -u $$l | awk '{print $$NF}' | sort -u > imports.$$n; done
	@for w in needed exports imports; do diff $$w.vendor $$w.ours > $$w.diff && echo "$$w: identical" || { echo "$$w: different"; cat $$w.diff; }; done

cmp: dms-part.so
	-python3 $(NCMP) $(VENDOR) dms-part.so

# separate object: it defines one function of every class, to get the virtual tables
layoutcheck: layoutcheck.o
	python3 layoutcheck.py layoutcheck.o $(VENDOR)

clean:
	rm -f *.o *.d moc_*.cpp *.ours *.vendor *.diff dms-part.so libdms.so
	rm -rf nk2

.PRECIOUS: moc_%.cpp
.PHONY: all check cmp layoutcheck clean

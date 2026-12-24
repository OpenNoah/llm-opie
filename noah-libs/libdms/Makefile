# libdms (数学画板, dynamic geometry, V1.00) reconstruction, IN PROGRESS: only the objects
# listed here exist (np1501/notes/55-dms.md).
#
#   make            compile the objects and link them into dms-part.so for comparing
#   make part-a.so  only the units of units-a.mk (part-b.so: units-b.mk)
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

# The hand-written units, in the vendor's link order, are listed in two files so that two
# people can add units without touching the same lines (np1501/notes/55-dms.md, "Split").
include units-a.mk
include units-b.mk
GROUPS    = $(UNITS_A) $(UNITS_B)
MOCGROUPS = autoinfomationdlg buffonthrowingpin cdinputdialog cmathparser dmathview dms \
            dmsaction dmsbaseattribute dmsbinarysolvefunctiondlg dmscanvas dmscartoondlg \
            dmsconfigdlg dmsconicbase dmsctrlbutton dmsdialog dmsdrawfunchelpdlg \
            dmsdrawfunctiondlg dmseditttstextdlg dmsfiveconic dmsfunctionconic \
            dmsfunctionconicdlg dmsfunctiondlg dmsfuntabledlg dmsgiacfunction dmsgraphic \
            dmsgraphicwidget dmsgraphicwizard dmsgroup dmsguganfrm dmshidenamedlg \
            dmsimagedialog dmsinequalarea dmsinequaldialog dmsinput dmsintegraldlg \
            dmslineardialog dmslinearplanning dmslink dmsmessagebox dmsmovebtndlg \
            dmsmovecontroldlg dmsmovedlg dmsmovenamedlg dmsmuldocdialog dmsnameposdlg \
            dmsnewtonsolvefunctiondlg dmsnumberlineedit dmsparameterpoint dmspntiterate \
            dmspntitrdlg dmspoint dmspointlink dmspopupmenu dmspropertydlg dmsrecord \
            dmssetmapdlg dmssetnpdlg dmssetratiodlg dmssetrootndlg dmssetsegmentlengthdlg \
            dmsshowwidget dmssimulatedlg dmsskinbutton dmsstatcalculatordlg dmsstatemess \
            dmsstatfinddatasettingdlg dmsstathelpdlg dmsstatpalettedlg \
            dmsstatparametersetdlg dmsstatplotdlg dmsstatputinsettingdlg dmsstatquestiondlg \
            dmsstatresultdlg dmsstatsettingdlg dmsstatspinbox dmsstattable \
            dmsstattablesetdlg dmstangram dmstangramdlg dmsthermometerdlg \
            dmsvariablecolordlg dmswaitingdlg mainwindow mylabel mynumberlineedit myqheader \
            myqtable mytoolbar nk2colordialog nk2savefiledlg presslabel translatedlg
OBJS      = $(addsuffix .o,$(GROUPS)) $(addprefix moc_,$(addsuffix .o,$(MOCGROUPS)))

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

# only the units of one part: "make part-a.so"
part-a.so: $(addsuffix .o,$(UNITS_A))
	$(TC)g++ -shared -o $@ $^
part-b.so: $(addsuffix .o,$(UNITS_B))
	$(TC)g++ -shared -o $@ $^

cmp: dms-part.so
	-python3 $(NCMP) $(VENDOR) dms-part.so

# separate object: it defines one function of every class, to get the virtual tables
layoutcheck: layoutcheck.o
	python3 layoutcheck.py layoutcheck.o $(VENDOR)

clean:
	rm -f *.o *.d moc_*.cpp dms-part.so part-a.so part-b.so

.PRECIOUS: moc_%.cpp
.PHONY: all cmp layoutcheck clean

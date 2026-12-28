# cas (代数演算): calculations with the computer algebra system Giac; the results are shown as formulas
APP       = cas
# The NK2 classes, the table and its header are those of prg (../prg/Makefile) in an earlier state: NK2_CAS and
# CCQ_LINE_EDIT.
NK2SRC    = ../nk2public/src
NKPUBLIC  = ../nkpublic/src
BORROW    = ../prg
vpath nk2skinbutton.% $(NKPUBLIC)
GROUPS    = nk2window nk2dialog nk2skinbutton nk2lineedit nk2inputdialog nk2config nk2searchfiledialog nk2spinbox \
            nk2waitdialog mytoolbar main ccmainwindow cctableview ccqtable ccqheader casfunction casconfigdlg \
            casfunctiondlg dmsdrawfunchelpdlg casfunctionchn casfunctionchnchn primarycasfunction \
            primarycasfunctionchn primarycasfunctionchnchn juniorcasfunction juniorcasfunctionchn \
            juniorcasfunctionchnchn seniorcasfunction seniorcasfunctionchn seniorcasfunctionchnchn
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2lineedit nk2inputdialog nk2searchfiledialog nk2spinbox \
            nk2waitdialog mytoolbar ccmainwindow cctableview ccqtable ccqheader casfunction casconfigdlg \
            casfunctiondlg dmsdrawfunchelpdlg casfunctionchn casfunctionchnchn primarycasfunction \
            primarycasfunctionchn primarycasfunctionchnchn juniorcasfunction juniorcasfunctionchn \
            juniorcasfunctionchnchn seniorcasfunction seniorcasfunctionchn seniorcasfunctionchnchn
APPINC    = -DNK2_NO_SETICONSET -DNK2_CAS -DCCQ_LINE_EDIT -I. -iquote $(BORROW) -iquote $(NKPUBLIC) -I$(NK2SRC) \
            -I../../noah-libs/libnmui
LIBS      = -lqpe -lopiecore2 -lnmui -lqtaux2 -lpthread -lfreetype -lngiac -lxcas -lmpfr -lgmp -lmimetex -lqte \
            -lstdc++ -lm -lgcc_s -lc
include ../borrow.mk
vpath %.cpp $(NK2SRC)
vpath %.h   $(NK2SRC)
include ../app.mk

# prg's main.cpp with the main window of this program
main.o: OPT += -include ccmainwindow.h
# nothing needs it: the start-up function of the vendor's unit
moc_ccqtable.o: OPT += -include iostream

# This state of the table has not the slot; moc does not look at #ifndef
moc_ccqtable.cpp: ccqtable.h
	sed '/editorTextChanged/d' $< | $(MOC) -fccqtable.h -o $@

# The pictures of the NK2 classes, read from the vendor's program
nk2embed_p.h: $(BORROW)/nk2pics.py $(VENDOR)
	python3 -I $(BORROW)/nk2pics.py $(VENDOR) $@
nk2searchfiledialog.o nk2spinbox.o nk2waitdialog.o: nk2embed_p.h

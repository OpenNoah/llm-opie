# programSalon (编程天地): lessons, sample programs and the C compiler NOAH-IDE.
APP       = programSalon
# The NK2 widgets, the rich text and the text view that are the same in VLC come from there;
# the files here are those that differ.
VLC       = ../VLC
GROUPS    = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2config \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2pub nk2table nk2widget nk2multlineedit \
            nk2skinlabel nk2tabbar nk2tabbutton nk2tabitem mytoolbar ide psglobal main psloadpixmap psmainwnd \
            psstudymainwnd psreader pstselector pstbrowser pssourcemainwnd pscselector pscbrowser \
            pssourceinfo crichtext ctextedit macstylebutton
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2table nk2widget nk2multlineedit nk2skinlabel \
            nk2tabbar nk2tabitem mytoolbar psmainwnd psstudymainwnd pstselector pstbrowser pssourcemainwnd \
            pscselector pscbrowser pssourceinfo ctextedit macstylebutton
BORROW    = $(VLC)
include ../borrow.mk
OPT       = -O2 -fno-rtti
APPINC    = -I. -I../VLC -I../../noah-libs/libnmui
LIBS      = -lqpe -lnmui -lpthread -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc -ldl
include ../app.mk

# These come from VLC, but have to see the NK2SkinButton of this folder
nk2window.o nk2spinbox.o nk2widget.o mytoolbar.o: CXXFLAGS += -include nk2skinbutton.h
# Not needed; with it the compiler makes the same code as the vendor's
crichtext.o: CXXFLAGS += -include qtimer.h

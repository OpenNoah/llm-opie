# libide.so: Noah-IDE, the program editor for C and C++. np1501/notes/62-tools.md
APP       = libide.so
SHARED    = 1
GROUPS    = aboutdlg addtooldlg buildmgr classbrowser confmgr custtooldlg custtoolmgr editor editorsettingsdlg \
            finddlg globalsettingsdlg gotolinedlg hexview idedoc idemain ideproj mainwidget makemgr newprojdlg \
            projconfdlg removefiledlg srcgen main inputcompileoptdlg mkdesktop mkctrl syntaxmgr vconfig
MOCGROUPS = aboutdlg addtooldlg buildmgr custtooldlg editor editorsettingsdlg finddlg globalsettingsdlg \
            gotolinedlg hexview idemain mainwidget newprojdlg projconfdlg removefiledlg inputcompileoptdlg
OPT       = -O2 -fno-rtti
APPINC    = -I. -I../libnm
LIBS      = -lfreetype -lqpe -lopiecore2 -lnmui -lnm -lpthread -lutil -lqte -lstdc++ -lm -lgcc_s -lc
VENDORKEYS = 1
include ../../noah-apps/app.mk

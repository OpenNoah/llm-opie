# np1501 build of this program (artist), compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = artist
GROUPS = main nk2artist nk2artisttool nk2pushbutton nk2slider nk2renfiledlg nk2delfiledlg nk2savefiledlg mybutton mycombobox qembed nk2skinbutton drawpad drawpadcanvas ellipsetool erasetool filltool filledellipsetool filledrectangletool linetool newpagedialog page pageinformationdialog pointtool rectangletool shapetool texttool thumbnailview tool clearedrectangletool clearedellipsetool selectedrectangletool stamptool pastetool nk2colordialog stampselectdialog
MOCGROUPS = nk2artist nk2artisttool nk2pushbutton nk2slider nk2renfiledlg nk2delfiledlg nk2savefiledlg mycombobox nk2skinbutton drawpad drawpadcanvas newpagedialog pageinformationdialog texttool thumbnailview stamptool nk2colordialog stampselectdialog
APPINC = -I$(ROOT)/noah-libs/libnmui
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
LIBS   = -lqpe -lopiecore2 -lnmui -lqtaux2 -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk

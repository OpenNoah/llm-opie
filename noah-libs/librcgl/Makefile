# librcgl.so: the diary (schedule) windows. np1501/notes/60-system-programs.md
APP       = librcgl.so
SHARED    = 1
GROUPS    = mainwindow travelwindow mydate nlineedit timeedit timeinput setreminder textedit \
            recordlist findresult nspinbox spinboxedit embedimage
MOCGROUPS = mainwindow nlineedit timeedit timeinput setreminder recordlist findresult travelwindow \
            nspinbox
OPT       = -O2 -fPIC -fno-exceptions -fno-rtti
APPINC    = -I../libDateSetup -I../libNK2PimDo
LIBS      = -lqpe -lsqlite -lDateSetup -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk

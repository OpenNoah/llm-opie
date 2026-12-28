# libqview.so: the search for questions, their windows and the lists of wrong and favourite questions. np1501/notes/60-system-programs.md
APP       = libqview.so
SHARED    = 1
GROUPS    = vmqdialog vmqskinbutton vmqdate qvconfig crubricwindow ckinrubricwindow cresultwindow \
            coptionwindow csearchthread ccuewindow csolutionwindow cparsewindow cdetailwindow ctrunkwindow \
            crubriclistwindow canswerwindow ctable cshowfilewindow clistview crichtext ctextedit cmoviescreen \
            cbtsearchthread cthreadmutex csearchresult cmsgwindow creviewrubricwindow cplayerwindow qview \
            qvwaitdialog
MOCGROUPS = vmqdialog vmqskinbutton crubricwindow ckinrubricwindow coptionwindow csearchthread ccuewindow \
            csolutionwindow cparsewindow cdetailwindow ctrunkwindow crubriclistwindow canswerwindow ctable \
            cresultwindow cshowfilewindow clistview ctextedit cmoviescreen cbtsearchthread cmsgwindow \
            creviewrubricwindow cplayerwindow qvwaitdialog
# without -fPIC, as the vendor's
OPT       = -O2 -fno-exceptions -fno-rtti
APPINC    = -I../libNMGui -I../libAskEdit
LIBS      = -lqpe -lprecise -lsqlite -lAskEdit -lnoone -leaskimg -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk

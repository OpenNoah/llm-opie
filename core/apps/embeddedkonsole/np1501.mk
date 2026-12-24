# np1501 build of this program, compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = embeddedkonsole
GROUPS = TEScreen TEWidget TEHistory TEmulation TEmuVt102 session keytrans konsole \
         commandeditdialogbase commandeditdialog commandeditwidget playlistselection \
         smallcommandeditdialogbase MyPty main
MOCGROUPS = TEWidget TEmulation TEmuVt102 session konsole commandeditdialogbase commandeditdialog \
         commandeditwidget playlistselection smallcommandeditdialogbase MyPty
OPT    = -O2 -fno-exceptions -fno-rtti -DQT_QWS_OPIE -DHAVE_OPENPTY
LIBS   = -lqpe -lopiecore2 -lqtaux2 -lutil -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk

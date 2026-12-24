# np1501 build of this program (email), compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = email
GROUPS = main opiemail mainwindow accountview accountitem composemail addresspicker editaccounts viewmail viewmailbase mailistviewitem settingsdialog newmaildir selectstore selectsmtp nntpgroups nntpgroupsdlg $(FORMS)
FORMS  = smtpconfigui imapconfigui pop3configui composemailui nmdiskbrowser nmfiletypeiconset nmshiftlabel vicon2button $(UIGROUPS)
UIGROUPS = editaccountsui selectmailtypeui nntpconfigui addresspickerui settingsdialogui newmaildirui selectstoreui nntpgroupsui
MOCGROUPS = editaccounts composemail accountview mainwindow viewmail viewmailbase opiemail settingsdialog newmaildir selectstore selectsmtp nntpgroups nntpgroupsdlg $(filter-out nmfiletypeiconset,$(FORMS))
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
# headers of libEtPan 0.52
ETPANINC ?= /usr/include
APPINC = -I$(ETPANINC) -I$(ROOT)/noah-libs/libnmui
LIBS   = -lqpe -lopieui2 -lopiecore2 -lopiepim2 -lmailwrapper -lopiemm2 -lfreetype -lsasl2 -letpan -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk

# np1501 build of this library, compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../../..
TOP    = ../../../../..
APP    = libmailwrapper.so.1.0.0
SONAME = libmailwrapper.so.1
GROUPS = imapwrapper mailwrapper mailtypes pop3wrapper abstractmail smtpwrapper genericwrapper mboxwrapper settings logindialog sendmailprogress statusmail mhwrapper nntpwrapper generatemail storemail mailstatics $(UIGROUPS)
UIGROUPS = logindialogui sendmailprogressui
MOCGROUPS = imapwrapper pop3wrapper abstractmail smtpwrapper genericwrapper mboxwrapper settings logindialog sendmailprogress mhwrapper nntpwrapper generatemail storemail $(UIGROUPS)
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib:/home/1500/source/np1500_sdk/opie-1.2.0/lib
OPT    = -O2 -fPIC -fno-exceptions -fno-rtti
# headers of libEtPan 0.52
ETPANINC ?= /usr/include
APPINC = -I$(ETPANINC)
LIBS   = -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk

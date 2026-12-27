# libnoone.so: activation of the question packs. np1501/notes/60-system-programs.md
APP     = libnoone.so
SHARED  = 1
GROUPS  = noone reginputedit regeditvalidator regmsgwindow reghelpwindow regwindow
MOCGROUPS = reginputedit regmsgwindow reghelpwindow regwindow
PRECISE = ../libprecise
APPINC  = -I$(PRECISE) -I../../noah-apps/nk2public/src
OPT     = -O2 -fPIC -fno-exceptions -fno-rtti
LIBS    = -lqpe -L$(PRECISE) -lprecise -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk

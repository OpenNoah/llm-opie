# libVectorWidget.so: the widgets of pocketeng. np1501/notes/60-system-programs.md
APP     = libVectorWidget.so
SHARED  = 1
GROUPS  = VLuxuryList VIcon2Button VBarList VRoundcornerLabel VFaceIcon VProcessButton VTestButton VWiggleButton VMoveButton parse_lion
MOCGROUPS = VLuxuryList VIcon2Button VBarList VRoundcornerLabel VFaceIcon VMoveButton VTestButton VProcessButton VWiggleButton
APPINC  = -Iagg24
OPT     = -O2 -fPIC -fno-exceptions -fno-rtti
LIBAGG  ?= -L$(FIRMWARE)/mnt/ProgFS/QtPalmtop/lib -lagg
LIBS    = -lqpe $(LIBAGG) -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk

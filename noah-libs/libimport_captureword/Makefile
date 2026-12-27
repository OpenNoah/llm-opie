# libimport_captureword.so: libCaptureWord's window for dlopen(). np1501/notes/60-system-programs.md
APP     = libimport_captureword.so
SHARED  = 1
GROUPS  = import_captureword
APPINC  = -I../libCaptureWord
OPT     = -O2 -fPIC -fno-exceptions -fno-rtti
# The NEEDED entries of the vendor end in .so.1, the names of the links: ld takes the name it is given.
LINKS   = $(foreach l,CaptureWord dictDataParser DictQueryClient NMGui NMCommonWidget,lib$(l).so.1)
LIBS    = $(LINKS) -lSysThread -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk
$(APP): | $(LINKS)
$(LINKS):
	ln -sf $(LIBDIR)/$@ $@

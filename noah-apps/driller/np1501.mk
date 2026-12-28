# driller, compared with the vendor's: see ../app.mk
# SDLINC: a directory with SDL.h and SDL_mixer.h (see README)
APP       = driller
SDLINC   ?= sdl
RPATH     = /root/opie/np1500_sdk/qt-2.3.10/lib:/home/1500/source/np1500_sdk/opie-1.2.0/lib
VENDORQT  =
SDLQT     = ../../noah-libs/libSDL-qtopia/src/main/qtopia
GROUPS    = drill CBmps Cffont CTime CInput frame_skip mikmod SDL_qtopia_main
LIBS      = -lSDL -lqpe -lqte -lpthread -lfreetype -lpassword -lSDL_mixer -lstdc++ -lm -lgcc_s -lc
OPT       = -O2 -funroll-loops -fno-rtti
APPINC    = -I$(SDLINC)

include ../app.mk

CXXFLAGS += -D_GNU_SOURCE=1 -D_REENTRANT

# SDL's own main(), with the vendor's changes
SDL_qtopia_main.o: $(SDLQT)/SDL_qtopia_main.cc
	$(TC)g++ -O2 -fvisibility=hidden -fno-rtti -fno-exceptions -w -DQWS $(DEPFLAGS) -I$(ROOT)/noah-libs/libpassword $(INCPATH) -c $< -o $@

# bomberclone, compared with the vendor's: see ../app.mk
# BOMBER: the unpacked public release bomberclone-0.11.8, SDLINC: a directory with SDL.h, SDL_image.h and SDL_mixer.h
# (see README)
APP       = bomberclone
BOMBER   ?= bomberclone-0.11.8
SDLINC   ?= sdl
RPATH     = /home/1500/source/np1500_sdk/opie-1.2.0/lib
SDLQT     = ../../noah-libs/libSDL-qtopia/src/main/qtopia
CORE      = main bomb debug packets font gfx gfxengine gfxpixelimage player game netmenu network netsrvlist udp menu \
	    menubools menubuttons menuentrys menulabels menulists menuimages map mapmenu tileset field sysfunc \
	    configuration pkgcache chat multiwait keybinput single special sound ogcache-client flyingitems help \
	    playerinput keyb playermenu broadcast
GROUPS    = $(addprefix src/,$(CORE)) SDL_qtopia_main
LIBS      = -lfreetype -lnoah_net_manager -lSDL_image -lSDL -lqpe -lqte -lpthread -lpassword \
	    -lSDL_mixer -lc -lm -lstdc++

include ../app.mk

CFLAGS    = -O0 -w -DQWS -D_GNU_SOURCE=1 -D_REENTRANT -DHAVE_CONFIG_H -DPACKAGE_DATA_DIR='"/usr/local/share/games/bomberclone"' \
	    -DPACKAGE_LOCALE_DIR='"/usr/local/share/locale"' -Isrc/include -Isrc -I$(SDLINC) \
	    -I$(ROOT)/noah-libs/libnoah_net_manager

# SDL's own main(), with the vendor's changes
SDL_qtopia_main.o: $(SDLQT)/SDL_qtopia_main.cc
	$(TC)g++ -O2 -fvisibility=hidden -fno-rtti -fno-exceptions -w -DQWS $(DEPFLAGS) -I$(SDLINC) -I$(ROOT)/noah-libs/libpassword $(INCPATH) -c $< -o $@

# The public files with ours over them; as an included file, so that make starts again and finds them
ifneq ($(MAKECMDGOALS),clean)
include src/done.mk
endif
src/done.mk: $(shell find overlay -type f) adhockey.py
	rm -rf src; mkdir src; cp $(BOMBER)/src/*.[ch] src/; cp -r $(BOMBER)/include src/
	cp overlay/config.h overlay/src/* src/; cp overlay/include/* src/include/
	python3 adhockey.py $(VENDOR) src/adhockey.h
	touch $@

clean: clean-src
clean-src:
	rm -rf src
.PHONY: clean-src

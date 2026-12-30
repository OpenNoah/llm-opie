# gbcplayer, compared with the vendor's: see ../app.mk
# GNUBOY: the unpacked public release gnuboy-1.0.3 (see README)
APP       = gbcplayer
GNUBOY   ?= gnuboy-1.0.3
RPATH     = /home/work/extdisk/my_np1500_game/np1500_sdk/qt-2.3.10/lib
CORE      = events main rccmds rckeys split fbdev nix oss emu cpu exports lcdc loader mem rcfile rcvars rtc sound debug \
	    hw keytable lcd palette refresh save inflate path
GROUPS    = qtmain gamewnd moc_gamewnd $(CORE)
APPINC    = -Isrc
LIBS      = -lqte -lqpe -ljpeg -lz -lfreetype -lstdc++ -lm -lgcc_s -lc
vpath %.c src src/sys/linux src/sys/nix src/sys/oss

include ../app.mk

# The options of gnuboy's own configure on a PC: ALLOW_UNALIGNED_IO is meant for the i386 only
CFLAGS    = -ansi -pedantic -O3 -fstrength-reduce -fthread-jumps -fcse-follow-jumps -fcse-skip-blocks \
	    -frerun-cse-after-loop -fexpensive-optimizations -fforce-mem -fforce-addr -fomit-frame-pointer \
	    -w -DHAVE_CONFIG_H -DIS_LITTLE_ENDIAN -DIS_LINUX -DALLOW_UNALIGNED_IO -Isrc/sys/nix

# The public files with ours over them; as an included file, so that make starts again and finds them
ifneq ($(MAKECMDGOALS),clean)
include src/done.mk
endif
src/done.mk: $(shell find gnuboy -type f)
	@test -n "$(GNUBOY)" -a -f "$(GNUBOY)/main.c" || { echo "GNUBOY: no public sources there, see README"; exit 1; }
	rm -rf src; mkdir src; cp -r $(GNUBOY)/. src/; cp -r gnuboy/. src/; touch $@

clean: clean-src
clean-src:
	rm -rf src
.PHONY: clean-src

# nesplayer, compared with the vendor's: see ../app.mk
# FCEU: the directory src of the unpacked public release fceu-0.98.13-pre (see README)
APP       = nesplayer
FCEU     ?= fceu/src
RPATH     = /home/work/extdisk/my_np1500_game/np1500_sdk/qt-2.3.10/lib
CORE      = \
	    src/x6502 src/fceu src/fds src/file src/general src/ines src/input src/md5 src/memory src/nsf \
	    src/palette src/ppu src/sound src/state src/unif src/video src/vsuni src/unzip src/boards/8237 \
	    src/boards/h2288 src/boards/malee src/boards/novel src/boards/sachen src/boards/simple src/boards/super24 \
	    src/boards/supervision src/input/zapper src/input/powerpad src/input/arkanoid src/input/shadow \
	    src/input/fkb src/input/hypershot src/input/mahjong src/input/oekakids src/input/ftrainer src/input/quiz \
	    src/input/toprider src/input/bworld src/mappers/mmc2and4 src/mappers/simple src/mappers/112 \
	    src/mappers/117 src/mappers/15 src/mappers/151 src/mappers/16 src/mappers/17 src/mappers/18 \
	    src/mappers/180 src/mappers/184 src/mappers/21 src/mappers/22 src/mappers/225 src/mappers/226 \
	    src/mappers/228 src/mappers/229 src/mappers/23 src/mappers/24and26 src/mappers/240 src/mappers/246 \
	    src/mappers/25 src/mappers/32 src/mappers/33 src/mappers/40 src/mappers/41 src/mappers/6 src/mappers/65 \
	    src/mappers/67 src/mappers/68 src/mappers/69 src/mappers/71 src/mappers/73 src/mappers/75 src/mappers/76 \
	    src/mappers/79 src/mappers/8 src/mappers/80 src/mappers/85 src/mappers/95 src/mappers/97 src/mappers/99 \
	    src/mappers/182 src/mappers/46 src/mappers/43 src/mappers/42 src/mappers/113 src/mappers/86 src/mappers/89 \
	    src/mappers/83 src/mappers/77 src/mappers/92 src/mappers/88 src/mappers/248 src/mappers/emu2413 \
	    src/mappers/242 src/mappers/232 src/mappers/72 src/mappers/234 src/mappers/227 src/mappers/82 \
	    src/mappers/189 src/mappers/51 src/mappers/91 src/mappers/114 src/mappers/241 src/mappers/235 \
	    src/mappers/57 src/mappers/255 src/mappers/61 src/mappers/59 src/mappers/193 src/mappers/50 \
	    src/mappers/60 src/mappers/62 src/mappers/244 src/mappers/230 src/mappers/200 src/mappers/201 \
	    src/mappers/202 src/mappers/203 src/mappers/231 src/mappers/208 src/mappers/58 src/mappers/187 \
	    src/mbshare/mmc5 src/mbshare/mmc3 src/mbshare/mmc1 src/mbshare/tengen src/mbshare/90 src/mbshare/deirom \
	    src/mbshare/n106 src/mbshare/164 src/mbshare/karaoke src/drivers/common/vidblit src/drivers/common/hq2x \
	    src/drivers/common/hq3x src/drivers/common/scalebit src/drivers/sexyal/convert src/cart src/cheat \
	    src/crc32 src/endian src/filter src/input/cursor src/drivers/common/scale2x src/drivers/common/scale3x
DRIVER    = main input sound throttle video
GROUPS    = qtmain gamewnd moc_gamewnd $(addprefix src/drivers/pc/,$(DRIVER)) src/drivers/sexyal/drivers/oss $(CORE)
LIBS      = -lqte -lqpe -ljpeg -lz -lfreetype -lstdc++ -lm -lgcc_s -lc

include ../app.mk

CFLAGS    = -O2 -fomit-frame-pointer -w -include vendornames.h -D_GNU_SOURCE=1 -DUNIX=1 -DPSS_STYLE=1 -DLSB_FIRST=1 \
	    -DZLIB -DFCEU_VERSION_NUMERIC=8 -DFRAMESKIP

# The public files with ours over them; as an included file, so that make starts again and finds them.
# The asserts of three files have the vendor's file names and line numbers.
SCALE     = src/drivers/common/
ifneq ($(MAKECMDGOALS),clean)
include src/done.mk
endif
src/done.mk: $(shell find overlay -type f)
	@test -n "$(FCEU)" -a -f "$(FCEU)/fceu.c" || { echo "FCEU: no public sources there, see README"; exit 1; }
	rm -rf src; mkdir src; cp -r $(FCEU)/. src/; cp -r overlay/. src/
	sed -i '40i #line 7 "core/mips/drivers/common/scale2x.c"' $(SCALE)scale2x.c
	sed -i '40i #line 7 "core/mips/drivers/common/scale3x.c"' $(SCALE)scale3x.c
	sed -i '50i #line 30 "core/mips/drivers/common/scalebit.c"' $(SCALE)scalebit.c
	touch $@

clean: clean-src
clean-src:
	rm -rf src
.PHONY: clean-src

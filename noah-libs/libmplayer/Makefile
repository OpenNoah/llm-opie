# libmplayer.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2): upstream MPlayer 1.0rc1
# built the way the vendor built it, see ../../../np1501/notes/25-libmplayer.md.
#
#   make                 build libmplayer.so (needs the MIPS toolchain on PATH, or TC=<prefix>,
#                        and a host gcc for the codec-cfg tool)
#   make check           compare NEEDED, SONAME, RPATH, exports and imports with the vendor
#                        library (VENDOR=<path>)
#   make fd F=sym        strict per-function diff of one function against the vendor
#   make sweep           strict diff of every exported function defined in both libraries
#                        (writes sweep.txt: <differing lines> <function>)
#   make sweep-static    place and compare every static function (tools/staticcmp.py,
#                        writes sweep-static.txt; about 2 min with P=16)
#   make sweep-data      compare exported and static data objects (tools/datacmp.py,
#                        writes sweep-data.txt)
#   make harness         build the qemu-user playback harness (tools/harness/README.md)
#   make harness-run CLIP=<clip.avi> [SCEN="plain seek ..."]
#                        play scenarios with the vendor library and ours under qemu-user
#                        and compare picture, sound and log (ROOTFS=<device root fs>,
#                        QEMU=<qemu-mipsel>; results in objs/harness/r)
#
# Upstream part: exactly the 1.0rc1 files the vendor build compiles or includes. Vendor edits
# inside them are marked RE: (grep -rn 'RE:' to list them; notes 25, steps 2 and 3).
# Generated or vendor files:
#   config.h             configure output for the vendor configuration (notes 25)
#   mem_np.c             the vendor memory helpers (their own object, linked first)
#   mplayer_np.c         the vendor layer (API, helpers cut from main), included by mplayer.c
#   stream/stream.c      RE: the vendor's removal of the VCD stream from the stream list
#   version.h            the vendor's stale version string
#   help_mp.h            generated here from help/help_mp-en.h, as rc1's Makefile does
#   codecs.conf.h        generated here from etc/codecs.conf by the host tool codec-cfg
# libmad 0.15.1b is linked statically; its sources are shared with ../libmadplayer (MAD=).
#
# Three groups of compile flags (all gcc 4.1.2):
#   subdirectory libraries  rc1's per-directory flags with OPTFLAGS = -mips32 -O4 -pipe
#                           -ffast-math -fomit-frame-pointer, no -fPIC
#   top-level files         -O4 -fPIC ..., no -mips32 (MIPS I load-delay nops); evidently
#                           the vendor's own makefile for the .so
#   libmad                  libmad's configure flags for gcc on mips, FPM_MIPS, without
#                           -DNDEBUG (the vendor library has the asserts of layer3.c and
#                           timer.c)
# Each source is compiled from its own directory with the include paths of rc1's makefiles,
# so __FILE__ strings and include lookup are as in the upstream build. The libraries are
# linked as archives in rc1's link order (normal archive semantics: only referenced members
# are linked, e.g. no libavcodec/imgresample.o). Archive members are the referenced ones.

TC       ?= mipsel-linux-
CC       := $(TC)gcc
AR       := $(TC)ar
RANLIB   := $(TC)ranlib
HOST_CC  ?= gcc
MAD      ?= ../libmadplayer/mad
VENDOR   ?= ../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libmplayer.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
ROOTFS   ?= ../../../np1501/fullrootfs
QEMU     ?= qemu-mipsel
LIB      := libmplayer.so
O        := objs
TOP      := $(CURDIR)

# generated headers and mad.h
GEN      := $(TOP)/$(O)/inc

OPT      := -Wdeclaration-after-statement -mips32 -O4 -pipe -ffast-math -fomit-frame-pointer \
            -D_REENTRANT -I$(GEN)
TOP_OPT  := -Wdeclaration-after-statement -O4 -fPIC -pipe -ffast-math -fomit-frame-pointer \
            -D_REENTRANT -I$(GEN)
LAVF     := -DHAVE_AV_CONFIG_H -D_FILE_OFFSET_BITS=64 -D_LARGEFILE_SOURCE -D_ISOC9X_SOURCE \
            -I.. -I.. -I../libavutil $(OPT)

F_top         := $(TOP_OPT) -I. -I./libavutil -I./libavcodec
F_input       := -I. -I.. $(OPT)
F_libaf       := -I. -I.. -I../libavutil -I../libavcodec $(OPT) -D_GNU_SOURCE
F_libao2      := -I. -I.. $(OPT)
F_libavcodec  := $(LAVF)
F_libavformat := -I../libavcodec $(LAVF)
F_libavutil   := -DBUILD_AVUTIL $(LAVF)
F_libmpcodecs := -I. -I.. -Inative -I../libmpdemux -I../stream -I../loader -I../libavutil \
                 -I../libavcodec $(OPT) -D_GNU_SOURCE
F_libmpdemux  := -I.. -I../stream -I../loader -I../libavutil -I../libavcodec -I../libavformat \
                 $(OPT)
F_libpostproc := $(LAVF)
F_libswscale  := $(LAVF)
F_libvo       := -I. -I.. -I../osdep -I../libavutil $(OPT) -DMPG12PLAY
F_osdep       := -I. -I.. $(OPT)
F_stream      := -I.. -I../loader $(OPT)

MAD_CFLAGS := -O -fforce-addr -fthread-jumps -fcse-follow-jumps -fcse-skip-blocks \
              -fexpensive-optimizations -fregmove -fschedule-insns2 -fstrength-reduce \
              -finline-functions -DHAVE_CONFIG_H -DFPM_MIPS -DASO_INTERLEAVE2 \
              -DASO_ZEROCHECK -I.

TOP_OBJS = \
  mem_np mplayer m_property mp_msg asxparser codec-cfg cpudetect edl find_sub m_config m_option \
  m_struct parser-cfg playtree playtreeparser spudec sub_cc subreader vobsub unrarlib \
  mixer parser-mpcmd subopt-helper

# RE: in libmad's own source order (libmad_la_SOURCES), which gives the vendor's member order:
# the archive scan pulls stream frame synth layer12 layer3 huffman, then bit timer
MAD_OBJS = bit timer stream frame synth layer12 layer3 huffman

INPUT_OBJS = \
  input

LIBAF_OBJS = \
  af af_center af_channels af_comp af_delay af_dummy af_equalizer af_export \
  af_extrastereo af_format af_gate af_hrtf af_karaoke af_pan af_resample af_sinesuppress \
  af_sub af_surround af_sweep af_tools af_volnorm af_volume filter format window \
  af_lavcresample

LIBAO2_OBJS = \
  audio_out ao_mpegpes ao_null ao_pcm ao_oss

LIBAVCODEC_OBJS = \
  bitstream utils allcodecs mpegvideo jrevdct jfdctfst jfdctint mjpeg resample2 dsputil \
  motion_est imgconvert mpeg12 mpegaudiodec simple_idct ratecontrol eval \
  error_resilience fft mdct raw golomb cabac faandct parser vp3dsp h264idct rangecoder \
  pnm h263 msmpeg4 h263dec opt bitstream_filter aasc alac asv1 avs bmp cavs cavsdsp \
  cinepak cljr cook cscd lzo cyuv dsicinav dvbsubdec dvdsub dv 8bps ffv1 huffyuv flac \
  flashsv flicvideo 4xm fraps gifdec h261 h264 idcinvideo indeo2 indeo3 interplayvideo \
  dpcm kmvc loco mace mmvideo msrle msvideo1 lcl nuv rtjpeg png qdm2 qdrw qpeg qtrle \
  ra144 ra288 roqvideo rpza rv10 shorten smacker smc snow sonic svq1 targa vp3 tiff \
  truemotion1 truemotion2 truespeech tscc tta ulti vc1 vc1dsp vcr1 vmdav vmnc \
  tiertexseqv vorbis vorbis_data vp5 vp56 vp56data vp6 vqavideo wavpack wmadec wnv1 \
  ws-snd1 xan xl zmbv pcm adpcm adx g726 pthread

LIBAVFORMAT_OBJS = \
  utils cutils allformats gifdec avio aviobuf 4xm aiff riff amr asf au avidec avs daud \
  dsicin dv electronicarts ffm flic flvdec gxf idcin idroq img2 img ipmovie matroska mm \
  mmf mov isom mtv mp3 mpeg mpegts mxf nsvdec nut nuv ogg2 oggparsevorbis oggparsetheora \
  oggparseflac oggparseogm psxstr raw rm segafilm sierravmd smacker sol swf tta voc wav \
  wc3movie westwood wv yuv4mpeg tiertexseq

LIBAVUTIL_OBJS = \
  mathematics rational intfloat_readwrite crc adler32 log mem

LIBMPCODECS_OBJS = \
  dec_audio ad ad_hwmpa ad_alaw ad_dk3adpcm ad_dvdpcm ad_imaadpcm ad_msadpcm ad_msgsm \
  ad_pcm ad_ffmpeg ad_libmad dec_video vd vd_hmblck vd_mpegpes vd_mtga vd_null vd_raw \
  vd_sgi vd_lzo vd_nuv vd_ffmpeg vd_mpng vd_ijpg vf pullup vf_1bpp vf_2xsai \
  vf_blackframe vf_bmovl vf_boxblur vf_crop vf_cropdetect vf_decimate vf_delogo \
  vf_denoise3d vf_detc vf_dint vf_divtc vf_down3dright vf_dsize vf_dvbscale vf_eq2 vf_eq \
  vf_expand vf_field vf_fil vf_filmdint vf_flip vf_format vf_framestep vf_halfpack \
  vf_harddup vf_hqdn3d vf_hue vf_il vf_ilpack vf_ivtc vf_kerndeint vf_mirror vf_noformat \
  vf_noise vf_palette vf_perspective vf_phase vf_pp7 vf_pullup vf_rectangle \
  vf_remove_logo vf_rgb2bgr vf_rgbtest vf_rotate vf_sab vf_scale vf_smartblur \
  vf_softpulldown vf_softskip vf_swapuv vf_telecine vf_test vf_tfields vf_tile \
  vf_tinterlace vf_unsharp vf_vo vf_yuvcsp vf_yuy2 vf_yvu9 vf_yadif vf_pp vf_lavc \
  vf_lavcdeint vf_uspp vf_fspp vf_qp vf_geq vf_spp vf_mcdeint vf_screenshot minilzo \
  nuppelvideo RTjpegN xa_gsm img_format

LIBMPDEMUX_OBJS = \
  mp3_hdr mpeg_hdr asfheader aviheader aviprint extension video parse_es parse_mp4 \
  mpeg_packetizer yuv4mpeg yuv4mpeg_ratio mf demuxer demux_aac demux_asf demux_audio \
  demux_avi demux_demuxers demux_film demux_fli demux_lmlm4 demux_mf demux_mov demux_mpc \
  demux_mpg demux_nsv demux_nuv demux_pva demux_rawaudio demux_rawvideo demux_realaud \
  demux_real demux_roq demux_smjpeg demux_ts demux_ty demux_ty_osd demux_viv demux_vqf \
  demux_y4m demux_mkv ebml demux_lavf

LIBPOSTPROC_OBJS = \
  postprocess

LIBSWSCALE_OBJS = \
  swscale rgb2rgb yuv2rgb

LIBVO_OBJS = \
  aspect geometry osd sub video_out vo_mpegpes vo_null vo_yuv4mpeg vo_fbdev vo_fbdev2 \
  vo_png vo_jpeg

OSDEP_OBJS = \
  shmem strl timer-lx getch2

STREAM_OBJS = \
  open url cache2 stream stream_cue stream_file stream_mf stream_null stream_dvb \
  dvb_tune

# directory:archive, in rc1's link order, except RE: libao2 before input (the vendor's
# .text/.data order)
LIBS = libvo:libvo libao2:libao2 input:libinput libmpcodecs:libmpcodecs libaf:libaf \
       libmpdemux:libmpdemux stream:stream libswscale:libswscale osdep:libosdep \
       libavformat:libavformat libavcodec:libavcodec libavutil:libavutil \
       libpostproc:libpostproc

ldir = $(word 1,$(subst :, ,$(1)))
lar  = $(O)/$(call ldir,$(1))/$(word 2,$(subst :, ,$(1))).a
ARCHIVES = $(foreach l,$(LIBS),$(call lar,$(l))) $(O)/libmad.a
GENHDR   = $(GEN)/help_mp.h $(GEN)/codecs.conf.h $(GEN)/mad.h

all: $(LIB)

define lib_rule
$(call ldir,$(1))_O := $$(addprefix $(O)/$(call ldir,$(1))/,$$(addsuffix .o,$$($(shell echo $(call ldir,$(1)) | tr a-z A-Z)_OBJS)))
$(call lar,$(1)): $$($(call ldir,$(1))_O)
	rm -f $$@
	$(AR) rc $$@ $$^
	$(RANLIB) $$@
$(O)/$(call ldir,$(1))/%.o: $(call ldir,$(1))/%.c config.h version.h $(GENHDR)
	@mkdir -p $$(@D)
	cd $(call ldir,$(1)) && $(CC) $$(F_$(call ldir,$(1))) -c $$*.c -o $(TOP)/$$@
endef
$(foreach l,$(LIBS),$(eval $(call lib_rule,$(l))))

# libmpcodecs/native/*.c are compiled from libmpcodecs/ as native/<name>.c
$(O)/libmpcodecs/%.o: libmpcodecs/native/%.c config.h $(GENHDR)
	@mkdir -p $(@D)
	cd libmpcodecs && $(CC) $(F_libmpcodecs) -c native/$*.c -o $(TOP)/$@

$(O)/top/%.o: %.c config.h version.h $(GENHDR)
	@mkdir -p $(@D)
	$(CC) $(F_top) -c $*.c -o $@

# mplayer.c includes the vendor layer
$(O)/top/mplayer.o: mplayer_np.c

# compiled from libmad's directory: the assert messages carry the bare file name
$(O)/mad/%.o: $(MAD)/%.c
	@mkdir -p $(@D)
	cd $(MAD) && $(CC) $(MAD_CFLAGS) -c $*.c -o $(TOP)/$@

$(O)/libmad.a: $(addprefix $(O)/mad/,$(addsuffix .o,$(MAD_OBJS)))
	rm -f $@
	$(AR) rc $@ $^
	$(RANLIB) $@

$(GEN)/mad.h: $(MAD)/mad.h
	@mkdir -p $(@D)
	cp $< $@

# as rc1's Makefile with CHARSET = UTF-8 (help_mp-en.h is US-ASCII, so iconv copies it)
$(GEN)/help_mp.h: help/help_mp-en.h
	@mkdir -p $(@D)
	echo '// WARNING! This is a generated file. Do NOT edit.' > $@
	echo '// See the help/ subdir for the editable files.' >> $@
	iconv -f US-ASCII -t UTF-8 help/help_mp-en.h >> $@

# Host tool. The extra defines are a build-host workaround (a current glibc declares
# strlcpy/strlcat, which conflicts with codec-cfg.c's own declarations), not vendor settings.
$(O)/codec-cfg: codec-cfg.c codec-cfg.h config.h $(GEN)/help_mp.h
	$(HOST_CC) -D_POSIX_C_SOURCE=200112L -D_XOPEN_SOURCE=600 -include strings.h \
	  -I. -I$(GEN) -DCODECS2HTML codec-cfg.c -o $@

$(GEN)/codecs.conf.h: $(O)/codec-cfg etc/codecs.conf
	$(O)/codec-cfg ./etc/codecs.conf > $@

TOP_O = $(addprefix $(O)/top/,$(addsuffix .o,$(TOP_OBJS)))

# RE: -z noexecstack: the vendor library has a PT_GNU_STACK header (RW) although none of
# the objects has a .note.GNU-stack section
$(LIB): $(TOP_O) $(ARCHIVES)
	$(CC) -shared -o $@ -Wl,-z,noexecstack -Wl,-Map,$(O)/$(LIB).map $(TOP_O) $(ARCHIVES) -lpthread -ldl -lm

check: $(LIB)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d $(LIB) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.ours
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH|RUNPATH' | sed 's/.*(\(.*\)).*\[/\1 [/' > dynamic.vendor
	@-diff dynamic.vendor dynamic.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)readelf -DWs $(LIB) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8!="UND" {print $$9}' | sort > exports.vendor
	@-diff exports.vendor exports.ours >/dev/null && echo "exports: identical" || echo "exports: $$(comm -23 exports.vendor exports.ours | wc -l) vendor-only, $$(comm -13 exports.vendor exports.ours | wc -l) ours-only"
	@$(TC)readelf -DWs $(LIB) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(TC)readelf -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.vendor
	@-diff imports.vendor imports.ours >/dev/null && echo "imports: identical" || echo "imports: $$(comm -23 imports.vendor imports.ours | wc -l) vendor-only, $$(comm -13 imports.vendor imports.ours | wc -l) ours-only"

fd: $(LIB)
	@FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(LIB) '$(F)'

# text symbols (T/W) defined in both libraries, without _init/_fini/_ftext
sweep: $(LIB)
	@$(TC)nm -D --defined-only $(LIB) | awk '$$2~/^[TW]$$/{print $$3}' | sort -u > funcs.ours
	@$(TC)nm -D --defined-only $(VENDOR) | awk '$$2~/^[TW]$$/{print $$3}' | sort -u > funcs.vendor
	@comm -12 funcs.vendor funcs.ours | grep -v '^_init$$\|^_fini$$\|^_ftext$$' | xargs -P$(or $(P),8) -I{} sh -c 'echo "$$(FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(LIB) {} 2>&1 | grep -c "^[<>]") {}"' | sort -k2 > sweep.txt
	@echo "identical: $$(grep -c '^0 ' sweep.txt) / $$(wc -l < sweep.txt)"

sweep-static: $(LIB)
	@P=$(or $(P),8) MAP=$(O)/$(LIB).map python3 tools/staticcmp.py $(VENDOR) $(LIB) $(FDIFF) sweep-static.txt

sweep-data: $(LIB)
	@python3 tools/datacmp.py $(VENDOR) $(LIB) sweep-data.txt

HB := $(O)/harness

$(HB)/shim.so: tools/harness/shim.c
	@mkdir -p $(HB)
	$(CC) -O2 -fPIC -shared -o $@ $< -ldl -lpthread

$(HB)/drv: tools/harness/drv.c
	@mkdir -p $(HB)
	$(CC) -O2 -o $@ $< -ldl

harness: $(HB)/shim.so $(HB)/drv

harness-run: harness $(LIB)
	@test -n "$(CLIP)" || { echo "usage: make harness-run CLIP=<clip.avi> (tools/harness/README.md)"; exit 1; }
	@CLIP='$(CLIP)' VENDOR='$(VENDOR)' OURS='$(LIB)' OUT='$(HB)/r' ROOTFS='$(ROOTFS)' HBIN='$(HB)' \
	  QEMU='$(QEMU)' bash tools/harness/all.sh $(SCEN)

clean:
	rm -rf $(O) $(LIB) dynamic.* exports.* imports.* funcs.* sweep*.txt

.PHONY: all check fd sweep sweep-static sweep-data harness harness-run clean

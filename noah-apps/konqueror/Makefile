# konqueror and libkonqe (Konqueror/Embedded with the vendor's changes): see README
#   KDENOX    the export of KDE's trunk/kdenox, revision 643500
#   KDELIBS   the unpacked release kdelibs-3.5.1
#   KJS       the directory kdelibs/kjs of the release 3.5.8
# Targets: make, make check, make fd F=symbol [B=libkonqe.so.0.0.0], make clean
TC       ?= mipsel-linux-
TOP      ?= ../../..
ROOT     ?= ../..
FIRMWARE ?= $(TOP)/np1501/fullrootfs
PALMTOP   = $(FIRMWARE)/mnt/ProgFS/QtPalmtop
QTDIR    ?= $(TOP)/qt-2.3.10
MOC      ?= $(QTDIR)/bin/moc
KDENOX   ?=
KDELIBS  ?=
KJS      ?=
# the public sources with overlay/ over them, and the object files
SRC      ?= src
OBJ      ?= obj
SCRIPTS   = $(TOP)/np1501/scripts
LIB       = libkonqe.so.0.0.0

MOCABS    = $(abspath $(MOC))
QTINCS    = -I$(abspath $(ROOT))/include -I$(abspath $(ROOT))/library -I$(abspath $(QTDIR))/include
KFLAGS    = -DHAVE_CONFIG_H -DQWS -D_QT_QPE_ -DQ_OS_UNIX -DQT_NO_DOM -DQT_NO_COMPAT -O2 $(PIC) -fno-common -w -Ddynamic_cast=static_cast
# libtool: position independent for everything but the program's own files.
PIC        = -fPIC
$(OBJ)/konqueror__%.o: PIC =
# The vendor's Chinese strings are GBK, the files here UTF-8. The compiler is an i386 program: gconv modules of its sysroot.
export GCONV_PATH ?= $(abspath $(TOP)/build/host-i386/sysroot/usr/lib/i386-linux-gnu/gconv)
KCFLAGS   = $(KFLAGS) $(EXTRA)
KCXXFLAGS = $(KFLAGS) -fexec-charset=GBK -fpermissive -fno-rtti -fno-exceptions -fno-check-new $(EXTRA)
QTLIB     = $(FIRMWARE)/mnt/ProgFS/qt-2.3.10/lib
LIBPATH   = -L$(PALMTOP)/lib -L$(QTLIB) -L$(FIRMWARE)/lib -L$(FIRMWARE)/usr/lib \
	    -Wl,-rpath-link,$(PALMTOP)/lib:$(QTLIB):$(FIRMWARE)/lib:$(FIRMWARE)/usr/lib

all: konqueror

ifneq ($(MAKECMDGOALS),clean)
ifeq ($(wildcard $(SRC)/rules.mk),)
ifneq ($(and $(wildcard $(KDENOX)/konq-embed/prepare_kde_src),$(wildcard $(KDELIBS)/kdecore/kdeversion.h),$(wildcard $(KJS)/keywords.table)),)
else
$(info The public sources are missing (README says where to get them):)
$(if $(wildcard $(KDENOX)/konq-embed/prepare_kde_src),,$(info - KDENOX=<directory of KDE's trunk/kdenox, revision 643500> (now "$(KDENOX)")))
$(if $(wildcard $(KDELIBS)/kdecore/kdeversion.h),,$(info - KDELIBS=<directory of the release kdelibs-3.5.1> (now "$(KDELIBS)")))
$(if $(wildcard $(KJS)/keywords.table),,$(info - KJS=<directory kjs of kdelibs 3.5.8> (now "$(KJS)")))
$(error nothing built)
endif
endif
# An included file, so that make starts again and finds the sources. Changed files of overlay/ are copied before that.
ifneq ($(wildcard $(SRC)/rules.mk),)
$(shell cp -ru overlay/. $(SRC)/)
endif
include $(SRC)/rules.mk
endif

$(SRC)/rules.mk: prepare.sh gen.py dcopidl.py
	bash prepare.sh $(SRC) $(KDENOX) $(KDELIBS) $(KJS) $(QTDIR)
$(OBJ):
	mkdir -p $@

# The archives are linked in the order of KDE's Makefiles; the program takes what libkonqe has not from them.
LIBPARTS  = libkdecore_la libdropin_la libkdecorenetwork_la libkio_la libkio_ftp_la libkiohttp_la libkcookiejar_la \
	    libkssl_la libkparts_la libkssldropin_la libkpartsdropin_la libkiodropin_la
PROGPARTS = libksimplesound_e_la libkplaintext_e_la libkflash_e_la libflash_la libkiodropin_la libkjs_html_i_la libkjs_la
PROGPARTS2 = libkparts_la libdropin_la libkpartsdropin_la libkhtml_i_la libkcookiejar_la libkhtmldropin_la libkhtmlxml_la \
	    libkhtmlhtml_la libkhtmlrender_la libkhtmlmisc_la libkhtmldom_la libkhtmlcss_la libkparts_la libkpartsdropin_la \
	    libkdeddropin_la libkiohttp_la libkssl_la libkssldropin_la libkdecore_la
VLIBS     = -lNMCommonWidget -lpthread -lNMGui -lqpe -lqte -lmadplayer -lplayer
LIBOBJS   = $(foreach p,$(LIBPARTS),$($(p)))
define archive
$(OBJ)/$(1).a: $$($(1))
	rm -f $$@; $$(TC)ar cr $$@ $$^
endef
$(foreach p,$(sort $(LIBPARTS) $(PROGPARTS) $(PROGPARTS2)),$(eval $(call archive,$(p))))

$(LIB): $(LIBOBJS)
	$(TC)g++ -shared -nodefaultlibs -o $@ -Wl,-soname,libkonqe.so.0 $(LIBOBJS) $(LIBPATH) -Wl,--no-as-needed \
		-ldl -lfreetype $(VLIBS) -lstdc++ -lm -lc -lgcc_s
	ln -sf $@ libkonqe.so.0

konqueror: $(konqueror) $(LIB) $(addprefix $(OBJ)/,$(addsuffix .a,$(sort $(PROGPARTS) $(PROGPARTS2))))
	$(TC)g++ -nodefaultlibs -o $@ -Wl,--export-dynamic $(konqueror) $(PROGPARTS:%=$(OBJ)/%.a) $(LIB) $(PROGPARTS2:%=$(OBJ)/%.a) \
		$(LIBPATH) -Wl,--no-as-needed -lz -ldl -ljpeg -lfreetype $(VLIBS) -lstdc++ -lgcc_s -lm -lc

# lists of one kind of names, vendor's against ours: silent means equal
check: konqueror
	@for b in bin/konqueror lib/$(LIB); do f=$$(basename $$b); echo "== $$f"; for w in ours:$$f vendor:$(PALMTOP)/$$b; do n=$${w%%:*}; x=$${w#*:}; \
		readelf -dW $$x | grep -E 'NEEDED|SONAME' | sed 's/.*\[//' > needed.$$n; \
		readelf -W --dyn-syms $$x | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.$$n; \
		readelf -W --dyn-syms $$x | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$4, $$5, $$8}' | sort -u > exports.$$n; done; \
	for k in needed imports exports; do diff $$k.vendor $$k.ours > $$f.$$k.diff && echo "$$k: identical" || { echo "$$k: DIFFERENT"; cat $$f.$$k.diff; }; done; \
	python3 $(SCRIPTS)/ncmp.py $(PALMTOP)/$$b $$f > $$f.ncmp 2>/dev/null; head -1 $$f.ncmp; done

B ?= konqueror
fd:
	@FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(PALMTOP)/$(if $(filter konqueror,$(B)),bin,lib)/$(B) $(B) '$(F)'

clean:
	rm -rf $(SRC) $(OBJ)
	rm -f konqueror $(LIB) libkonqe.so.0 needed.* imports.* exports.* konqueror.* $(LIB).*

.PHONY: all check fd clean

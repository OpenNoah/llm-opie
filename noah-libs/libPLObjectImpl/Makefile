# libPLObjectImpl.so: packages of words, the learner's records and their database, for pocketeng.
# np1501/notes/60-system-programs.md. The protection of the lessons is neplayer's source.
APP       = libPLObjectImpl.so
SHARED    = 1
PLAYER    = ../../noah-apps/neplayer
BORROW    = ../libNeplayerEngine
GROUPS    = AccountImpl CategoryImpl CategoryTransient DivisionImpl DivisionTransient ExerciseRecordImpl ExerciseStatusImpl \
            GroupExerciseImpl GroupImpl GroupTransient NFlashFile NFlashFileTransient NFlashFileList NFlashFileListTransient \
            NFlashFileListItem NFlashWord NFlashWordTransient NFlashWordDivision NFlashWordDivisionTransient NFlashWordGroup \
            NFlashWordGroupTransient PackageImpl PackageManagerImpl PackageTransient ReceptionistImpl SqliteAccountDAO \
            SqliteDAOFactory SqliteDBManager SqliteExerciseDAO SqliteGenericFactory SqliteResourceDAO SqliteStampDAO \
            SqliteWelcomeDAO SqliteTestDAO StampHistoryImpl TestRecordImpl GroupTestLevelImpl WelcomeWordImpl WordImpl \
            WordTransient SqliteTransactionalDAO md5
MOCGROUPS = SqliteDBManager
OPT       = -O2 -fPIC -fno-exceptions -fno-rtti
APPINC    = -I. -I../../noah-apps/pocketeng -I$(PLAYER) -I$(BORROW)
# the interfaces as they were when the vendor built the library, see PLObject.h
APPINC   += -DNOAH_PL_FIRST
LIBS      = -lqpe -lsqlite -lPLEngine -lDictEngine -lqte -lstdc++ -lm -lgcc_s -lc

include ../../noah-apps/borrow.mk
vpath %.c $(PLAYER)

include ../../noah-apps/app.mk

# C objects, built by gcc 3.3.1 when it is there: see neplayer/Makefile. This library has an earlier
# revision of the player's source (NOAH_PLAY_FIRST), in which two functions have other names.
OLDNAMES  = -DNOAH_PLAY_FIRST -DsetIntValueToStr=SetValueToStr -Dnoah_decrypt_prog_mips=noah_decryptProgMips
OLDCC    ?= $(wildcard $(TOP)/build/gcc331/mipsel-linux-gcc331)
COBJS     = nwe.o noahplay.o noahplaymips.o noahplayprog.o d3des.o
$(COBJS): %.o: %.c
	$(if $(OLDCC),$(abspath $(OLDCC)) -O2,$(TC)gcc $(CFLAGS)) $(OLDNAMES) -c $< -o $@
ifneq ($(VENDORPATHS)/$(VENDORNS),1/)
$(APP): $(COBJS)
endif
MOCOBJS  += $(COBJS)

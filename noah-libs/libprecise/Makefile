# libprecise.so: search of single questions in the question packs. np1501/notes/60-system-programs.md
APP     = libprecise.so
SHARED  = 1
GROUPS  = eask readzip tqcrypt tqkey
CIPHER  = ../../noah-apps/nk2public/src
APPINC  = -I$(CIPHER)
OPT     = -O2 -fPIC -fno-exceptions -fno-rtti
LIBS    = -lqpe -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk

# The cipher library of the search programs: two C objects the vendor built with gcc 3.3.1. Without it (or with OLDCC=)
# gcc 4.1.2 compiles them: same behaviour, other code.
vpath %.c $(CIPHER)
OLDCC  ?= $(wildcard $(TOP)/build/gcc331/mipsel-linux-gcc331)
tqcrypt.o tqkey.o: %.o: %.c $(CIPHER)/tqcrypt.h $(CIPHER)/tqtables.h
	$(or $(abspath $(OLDCC)),$(TC)gcc) -O2 -fPIC -c $< -o $@

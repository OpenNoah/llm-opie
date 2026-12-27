# libnp1000_test_lib.so.1.0.0: hardware values for bin/test. np1501/notes/60-system-programs.md
#   make                the library of QtPalmtop/lib
#   make -f rootfs.mk   the older one of /lib, in rootfs/
VARIANT ?= qtpalmtop
SONAME  = libnp1000_test_lib.so.1
APP     = $(VARIANT)/libnp1000_test_lib.so.1.0.0
GROUPS  = $(addprefix $(VARIANT)/,np1x00_test_export crc32 jz4740_read_raw_nand nandflash_4740)
OPT     = -O0 -fPIC $(OPTVAR)
RPATH   = /lib
VENDORQT =
LIBS    = -lstdc++ -lm -lgcc_s -lc
VENDOR ?= $(FIRMWARE)/mnt/ProgFS/QtPalmtop/lib/libnp1000_test_lib.so.1.0.0
include ../../noah-apps/app.mk

$(VARIANT)/%.o: %.c
	@mkdir -p $(VARIANT)
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@

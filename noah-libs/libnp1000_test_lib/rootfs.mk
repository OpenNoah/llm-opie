# libnp1000_test_lib.so of /lib in the root file system, the older one: without jz4740_read_raw_nand_fornandboot()
VARIANT = rootfs
OPTVAR  = -DTEST_LIB_ROOTFS
VENDOR ?= $(FIRMWARE)/lib/libnp1000_test_lib.so.1.0.0
include Makefile

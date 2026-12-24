# np1501 build of this program, compared with the vendor's: see noah-apps/app.mk
ROOT   = ../..
TOP    = ../../..
APP    = opiealarm
GROUPS = np1501
OPT    = -O2
RPATH  =
LIBS   = -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk

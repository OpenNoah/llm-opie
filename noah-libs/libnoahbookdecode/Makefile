# libnoahbookdecode.so: the cipher of the study books. np1501/notes/60-system-programs.md
APP     = libnoahbookdecode.so.1.0.0
SONAME  = libnoahbookdecode.so.1
GROUPS  = decrypt encode
OPT     = -O2 -fPIC
RPATH   = /opt/np4000_sdk/qt-2.3.10/lib:/mnt/hgfs/np5000/noahbookdecode/obj/mips
LIBS    = -lqte -lstdc++ -lm -lgcc_s -lc
# The vendor's Qt was in /opt here, where a user cannot make the directory; no path of it is in the library.
override VENDORPATHS =
include ../../noah-apps/app.mk

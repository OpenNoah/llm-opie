# emap, compared with the vendor's: see ../app.mk
APP    = emap
APPINC = -I. -I../nk2public/src
GROUPS = main oimagezoomer nk2imageview elecmap nk2messagebox mylabel mytoolbar
MOCGROUPS = oimagezoomer nk2imageview elecmap nk2messagebox mytoolbar mylabel
LIBS   = -lqpe -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

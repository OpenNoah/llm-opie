# recorder, compared with the vendor's: see ../app.mk
APP    = recorder
GROUPS = main nk2recorder nk2recoderdialog nk2recordthread nk2playthread nkbbutton nk2slider nk2renfiledlg
MOCGROUPS = nk2recorder nk2recoderdialog nkbbutton nk2slider nk2renfiledlg
APPINC = -I../../noah-libs/librecorder
LIBS   = -lrecorder -lpthread -lqpe -lnmui -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

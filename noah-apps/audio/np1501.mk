# audio, compared with the vendor's: see ../app.mk
APP    = audio
GROUPS = button3state button4state hintwnd main mainwnd playerprogress searchwnd mplayer searchresult
MOCGROUPS = button3state button4state hintwnd mainwnd playerprogress searchwnd searchresult
APPINC = -I../../noah-libs/libnmui -I../../noah-libs/librecorder
LIBS   = -lpthread -lnmui -lqpe -lrecorder -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc -ldl
include ../app.mk

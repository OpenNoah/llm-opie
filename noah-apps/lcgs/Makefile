# lcgs (理财高手): income and expenses, with the sum of a period.
APP       = lcgs
BWJ       = ../bwj
GROUPS    = main mydate pelineeditdate pelineedit pewidget pecombobox petextedit petextview \
            NK2Fina NK2FinaListView NK2FinaEditor NK2ScanRec NK2FinaCount
MOCGROUPS = pelineeditdate pelineedit pewidget pecombobox petextedit petextview \
            NK2Fina NK2FinaListView NK2FinaEditor NK2ScanRec NK2FinaCount
BORROW    = $(BWJ)
include ../borrow.mk
APPINC    = -I. -I../bwj -I../../noah-libs/libnm -I../../noah-libs/libDateSetup -I../../noah-libs/libpassword -I../../noah-libs/libNK2PimDo
LIBS      = -lqpe -lsqlite -lDateSetup -lfreetype -lpassword -lNK2PimDo -lnm -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

# mpdh (名片电话): business cards with picture, kept in a sqlite database.
APP       = mpdh
BWJ       = ../bwj
vpath mydate.% $(BWJ)
vpath pewidget.% $(BWJ)
vpath pecombobox.% ../lcgs
GROUPS    = main mydate pelineeditdate pelineeditpic pewidget petextedit pecombobox pelineedit pescrollview petextview \
            NK2BKViewPic mylistview NK2Card NK2CardListView NK2CardEditor NK2CardScanRec NK2CardSetup NK2CardFind \
            NK2PimSelectPic picpanelcell NK2CardFResult
MOCGROUPS = pelineeditdate pelineeditpic pewidget petextedit pecombobox pelineedit pescrollview petextview \
            NK2BKViewPic NK2Card NK2CardListView NK2CardEditor NK2CardScanRec NK2CardSetup NK2CardFind \
            NK2PimSelectPic picpanelcell NK2CardFResult
APPINC    = -I. -I../bwj -I../lcgs -I../../noah-libs/libnm -I../../noah-libs/libnmui -I../../noah-libs/libDateSetup -I../../noah-libs/libpassword -I../../noah-libs/libNK2PimDo
LIBS      = -lqpe -lsqlite -lDateSetup -lopiecore2 -lnmui -lpassword -lNK2PimDo -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

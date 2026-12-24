# network, compared with the vendor's: see ../app.mk
APP    = network
GROUPS = main networkwidget wirelesswidget ad_hocmode attributewidget keyinputdialog ad_hoclist newssid
MOCGROUPS = networkwidget wirelesswidget ad_hocmode attributewidget keyinputdialog ad_hoclist newssid
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
OPT    = -fno-exceptions -fno-rtti
APPINC = -I../../noah-libs/libnm
LIBS   = -lqpe -lopiecore2 -lnmui -lpthread -lfreetype -lnoah_net_manager -lnm -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

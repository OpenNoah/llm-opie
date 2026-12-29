# NoahRTX (诺亚即时通): messages and files between the devices of a wireless network (libipmsg).
APP       = NoahRTX
# The NK2 widgets and the rich text come from the programs that have the same version; only the
# messenger itself is here.
SALON     = ../programSalon
VLC       = ../VLC
VLE       = ../VLE
GROUPS    = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2config \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2pub nk2table nk2widget nk2multlineedit \
            nk2skinlabel nk2tabbar nk2tabbutton nk2tabitem mytoolbar rtxuserinfo rtxmanager nk2dateedit \
            nk2mp3 filetransferdlg main rtxglobal rtxloadpixmap rtxmainwnd rtxfacepanel rtxfriendpanel \
            macstylebutton rtxpaneltop rtxinformationwnd rtxgrouppanel rtxinputpanel rtxtoolpanel \
            rtxiconview rtxheadselector rtxsoundwnd nk2stylebutton rtxfaceselector rtxfriendinfownd \
            rtxaboutwnd rtxloginset rtxfontselector rtxcolorpanel rtxwelcome rtxgroupwnd rtxflickerlabel \
            ctextedit crichtext rtxsystemhint rtxgroupinfownd
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2table nk2widget nk2multlineedit nk2skinlabel \
            nk2tabbar nk2tabitem mytoolbar rtxmanager nk2dateedit nk2mp3 filetransferdlg rtxmainwnd \
            rtxfacepanel rtxfriendpanel macstylebutton rtxpaneltop rtxinformationwnd rtxgrouppanel \
            rtxinputpanel rtxtoolpanel rtxiconview rtxheadselector rtxsoundwnd nk2stylebutton \
            rtxfaceselector rtxfriendinfownd rtxaboutwnd rtxloginset rtxfontselector rtxcolorpanel \
            rtxwelcome rtxgroupwnd rtxflickerlabel ctextedit rtxsystemhint rtxgroupinfownd
BORROW    = $(SALON) $(VLC) $(VLE)
include ../borrow.mk
OPT       = -O2 -fno-rtti
# MACSTYLE_OWN_BACKGROUND: the button of this program does not draw the background of its parent.
# NK2_GRAY_TEXT: the skin button of this program has a colour for the disabled text and sets its
# size at once
# NK2_RTX: this program has other versions of the edit fields (some keys are ignored), of the rich text
# (line breaks, append()) and of the tab item
APPINC    = -DNK2_RTX -DMACSTYLE_OWN_BACKGROUND -DNK2_GRAY_TEXT -I. -I$(SALON) -I$(VLC) -I$(VLE) -I../../noah-libs/libnmui -I../../noah-libs/libnm \
            -I../../noah-libs/libDateSetup
LIBS      = -lqpe -lnmui -lnm -lpthread -lfreetype -lipmsg -lnoah_net_manager -lDateSetup -lmadplayer \
            -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

# These come from VLC, but have to see the NK2SkinButton of programSalon
nk2window.o nk2spinbox.o nk2widget.o mytoolbar.o: CXXFLAGS += -include nk2skinbutton.h
# Not needed; with it the compiler makes the same code as the vendor's
crichtext.o: CXXFLAGS += -include qtimer.h

# libtutorship.so: the knowledge points of a pack, their exercises and the search in them. np1501/notes/60-system-programs.md
APP       = libtutorship.so
SHARED    = 1
GROUPS    = stqdialog stqskinbutton stqdate stconfig ciconview crichtext ctextedit cmoviescreen ctable \
            cstlistview nk2qtextbrowser nk2qtextview qrichtext wstextbrowser sttools cstkplistwindow \
            cstkpviewwindow cstpractisesetwindow cttsearchthread cstmsgwindow cstrubric \
            cstviewwindow cstshowfilewindow cstsingleanswerwindow cstselectgroup cstjudgegroup \
            cstmultianswer cstlineedit cststrivewindow tutorship stcplayerwindow cstkpsearchwindow \
            stkpseniorsearch stkpsearchresult stwaitdialog stsampleviewwnd
MOCGROUPS = stqdialog stqskinbutton ciconview ctextedit cmoviescreen ctable cstlistview nk2qtextbrowser \
            nk2qtextview wstextbrowser cstkplistwindow cstkpviewwindow cstpractisesetwindow \
            cttsearchthread cstmsgwindow cstviewwindow cstshowfilewindow cstsingleanswerwindow \
            cstselectgroup cstjudgegroup cstmultianswer cstlineedit cststrivewindow stcplayerwindow \
            stkpseniorsearch stkpsearchresult cstkpsearchwindow stwaitdialog stsampleviewwnd
# not here: sources of libqview, desktopsearch, nk2public
BORROW    = ../libqview ../../noah-apps/desktopsearch ../../noah-apps/nk2public/src
# without -fPIC, as the vendor's
OPT       = -O2 -fno-exceptions -fno-rtti
APPINC    = -I../libNMGui -I../libAskEdit -I../libqview -I../../noah-apps/desktopsearch -I../../noah-apps/nk2public/src
LIBS      = -lqpe -lprecise -lsqlite -lAskEdit -lnoone -leaskimg -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/borrow.mk
include ../../noah-apps/app.mk

# These sources have other names in this library, as crichtext.cpp has the same ones; ../../noah-apps/desktopsearch does the same.
NK2 = nk2qtextbrowser nk2qtextview qrichtext wstextbrowser
$(NK2:%=%.o) $(NK2:%=moc_%.o): APPINC += -DQRichTextFormatter=NK2_QRichTextFormatter -DisBreakable=nk2_isBreakable -DhtmlMap=nk2_htmlMap -DNK2_LINK_LINE_DOWN=1

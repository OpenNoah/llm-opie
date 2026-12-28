# AVTeach (视频学习): the packages of video lessons. The links AVTeach{chinese,math,english,physics,chymistry} start it with a subject.
APP       = AVTeach
# The NK2 widgets come from VLP; the tab bar here is an own version. The player's classes are those of AVTeachplayer.
GROUPS    = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2config \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2pub nk2table nk2widget nk2multlineedit \
            nk2skinlabel nk2tabbar nk2tabbutton nk2tabitem vtabbar mytoolbar avt huffman myqtextview myqrichtext avtnote \
            avtnotewidget myqstylesheet msgcluedlg vplayer vtitlebar qbtnbar vplaylist playerprogress vteacherintro \
            petextview nhpackparsebase vinformleader vlesson vpackageparse main mainwnd subjectbar avtglobal avtloadpixmap \
            pkgselector pkgreader coursebrowser xplist studywnd answersheet viewsheet viewtabbar imagemsgwindow \
            answerpanel answertab
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2searchfiledialog nk2spinbox nk2waitdialog nk2table nk2widget nk2multlineedit nk2skinlabel \
            nk2tabbar nk2tabitem vtabbar mytoolbar myqtextview avtnotewidget myqstylesheet msgcluedlg vplayer vtitlebar \
            qbtnbar vplaylist playerprogress vteacherintro petextview vinformleader vlesson mainwnd subjectbar pkgselector \
            coursebrowser xplist studywnd answersheet viewsheet viewtabbar imagemsgwindow answerpanel answertab
BORROW    = ../AVTeachplayer ../cinema ../VLP
include ../borrow.mk
OPT       = -O2 -fno-rtti
APPINC    = -I. -I../AVTeachplayer -I../cinema -I../VLP -I../../noah-libs/libnmui -I../../noah-libs/libCaptureWord \
            -I../../noah-libs/libDictQueryClient -I../../noah-libs/libdictDataParser -I../../noah-libs/libDictEngine \
            -I../../noah-libs/libvideostudy -I../../noah-libs/libvideodecryptkey
LIBS      = -lqpe -lnmui -lpthread -lfreetype -lDictEngine -lCaptureWord -lpcre -lNMGui -lDictQueryClient -lNMCommonWidget \
            -ldictDataParser -lspeakword -lmadplayer -lSysThread -lvideodecryptkey -lvideostudy -lOSAL -lqte -lstdc++ -lm \
            -lgcc_s -lc
include ../app.mk
# The vendor's has <iostream> in this file only, not where the header is included
moc_avtnotewidget.o: OPT += -include iostream

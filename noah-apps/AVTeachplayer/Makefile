# AVTeachplayer (视频讲堂): the player of the video lessons. Its classes are also in AVTeach.
APP       = AVTeachplayer
GROUPS    = myqtextview myqrichtext avtnote avtnotewidget myqstylesheet msgcluedlg vplayer vtitlebar qbtnbar vplaylist \
            playerprogress vteacherintro petextview nhpackparsebase vinformleader vlesson vpackageparse main
MOCGROUPS = myqtextview avtnotewidget myqstylesheet msgcluedlg vplayer vtitlebar qbtnbar vplaylist playerprogress \
            vteacherintro petextview vinformleader vlesson
BORROW    = ../cinema
include ../borrow.mk
APPINC    = -I. -I../cinema -I../../noah-libs/libCaptureWord -I../../noah-libs/libDictQueryClient \
            -I../../noah-libs/libdictDataParser -I../../noah-libs/libDictEngine -I../../noah-libs/libvideostudy \
            -I../../noah-libs/libvideodecryptkey
LIBS      = -lqpe -lpthread -lfreetype -lDictEngine -lCaptureWord -lpcre -lNMGui -lDictQueryClient -lNMCommonWidget \
            -ldictDataParser -lspeakword -lmadplayer -lSysThread -lvideodecryptkey -lvideostudy -lOSAL -lqte -lstdc++ -lm \
            -lgcc_s -lc
include ../app.mk
# The vendor's has <iostream> in this file only, not where the header is included
moc_avtnotewidget.o: OPT += -include iostream

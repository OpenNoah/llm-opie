# nss: exercises, films and texts that go with the school books (*.nssx packages)
APP       = nss
CTRL      = NSSPushButton NSSExerciseBase NSSImgsDlg NSSImgLabel NSSWordSorting NSSStateWidget NSSDelLineEdit NSSWordLabel NSSJudgeWidget \
            NSSSentenceSorting NSSSentenceParts NSSClozeTest NSSEXOutline NSSLineLabel NSSLineWidget NSSLineBase \
            NSSRadioButton NSSSingleSubject NSSLabel NSSScoreWidget \
            NSSBaseLineEdit NSSFillLineEdit NSSFillTest MyCheckBox NSSMutiSubject NSSSubjectiveButton NSSSubjectiveTest \
            NSSVerticalLabel NSSCorrectionTest \
            NSSReadingComprehension NSSLinkLabel NSSListeningWidget NSSChapterBtn NSSLabelButton NSSOverlapButton \
            NSSZhihongCtrl NSSCollectionListCtrl \
            mycdqscrollbar mynmqtextview mynmqrichtext mycdqstylesheet mycdqsimplerichtext mycdqlabel
WIGDET    = NSSLearningLabel NSSLearningWidget NSSMyTabWidget NSSQDialog NSSManuscriptDlg NSSManageDlg NSSItemWidget NSSTagsWidget NSSTester NSSLibDlg NSSMultiListDlg NSSMainWindow NSSSelectBook NSSBookTags \
            NSSDateTabWidget NSSDateWidget NSSCalendarDlg NSSZhihongTextWindow NSSZhihongItem NSSErrorBookWindget NSSCollectionWindget \
            NSSYuanwenDlg
PUBLIC    = NSSPublic NSSSubject NSSErrorFile ../wigdet/NSSSearchFileDialog NSSAnswerDom NSSCalendarDom NSSMedalDom NSSDriver NSSCatalog NSSThemeHandle NSSLoadMadExport
GROUPS    = main $(addprefix ctrl/,$(CTRL)) $(patsubst public/../%,%,$(addprefix public/,$(PUBLIC))) $(addprefix wigdet/,$(WIGDET))
MOCGROUPS = NSSPushButton NSSExerciseBase NSSImgsDlg NSSWordSorting NSSStateWidget NSSDelLineEdit NSSWordLabel NSSJudgeWidget \
            NSSSentenceSorting NSSSentenceParts NSSClozeTest NSSEXOutline NSSLineLabel NSSLineWidget NSSLineBase NSSRadioButton \
            NSSSingleSubject NSSLabel NSSBaseLineEdit NSSFillLineEdit NSSFillTest MyCheckBox NSSMutiSubject NSSSubjectiveButton \
            NSSSubjectiveTest NSSVerticalLabel NSSCorrectionTest NSSListeningWidget NSSChapterBtn NSSLabelButton NSSOverlapButton \
            NSSZhihongCtrl NSSCollectionListCtrl mycdqscrollbar mynmqtextview mycdqstylesheet mynmqstylesheet mycdqlabel \
            NSSSearchFileDialog NSSLoadMadExport NSSLearningLabel NSSLearningWidget NSSMyTabWidget NSSQDialog NSSManuscriptDlg NSSManageDlg \
            NSSItemWidget NSSTagsWidget NSSTester NSSLibDlg NSSMultiListDlg NSSMainWindow NSSSelectBook NSSBookTags \
            NSSDateTabWidget NSSDateWidget NSSCalendarDlg NSSZhihongTextWindow NSSZhihongItem NSSErrorBookWindget \
            NSSCollectionWindget NSSYuanwenDlg
APPINC    = -Ictrl -Ipublic -Iwigdet -I../../noah-libs/libnoahbookdecode
LIBS      = -lqpe -lnoahbookdecode -lnm -lvideodecryptkey -lfreetype -lDictEngine -lCaptureWord -lpcre -lNMGui -lDictQueryClient -lNMCommonWidget \
            -ldictDataParser -lspeakword -lmadplayer -lSysThread -lqte -lstdc++ -lm -lgcc_s -lpthread -lc -ldl
vpath %.h ctrl public wigdet
include ../app.mk

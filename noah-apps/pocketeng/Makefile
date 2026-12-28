# pocketeng (口袋英语): word training with packages of words from libPLObjectImpl / libPLEngine
APP       = pocketeng
GROUPS    = PrepareUI ClearHistoryUI ClearHistoryControl NMFullscreenDialog MainEntryControl MainEntryUI ViewHistoryUI \
            ViewHistoryControl GuideUI WelcomeControl WelcomeUI SelectPackageControl SelectPackageUI SelectCategoryControl \
            SelectCategoryUI SelectGroupControl SelectGroupUI SelectFunctionControl SelectFunctionUI TestControl \
            TestWordSelector TestUI TestEntryUI TestResultUI SetDifficultyUI StudyControl StudyUI StudyUICheck \
            ExerciseControl ExerciseUI ExerciseUICheck ExerciseUIResult SoundEffecter NMMessageBoxUI main
MOCGROUPS = PrepareUI ClearHistoryUI NMFullscreenDialog MainEntryUI ViewHistoryUI GuideUI WelcomeUI SelectPackageUI \
            SelectCategoryUI SelectFunctionUI SelectGroupUI SoundEffecter TestUI TestEntryUI TestResultUI SetDifficultyUI \
            StudyUI StudyUICheck ExerciseControl ExerciseUICheck ExerciseUIResult ExerciseUI NMMessageBoxUI
APPINC    = -I. -I../../noah-libs/libVectorWidget -I../../noah-libs/libHWRPanel -I../../noah-libs/libspeakword \
            -I../../noah-libs/librecorder -I../../noah-libs/nminputmethod/libtouch-handpanal
LIBS      = -lqpe -lpthread -lfreetype -lVectorWidget -lagg -lPLObjectImpl -lPLEngine -lsqlite -lrecorder -lHWRPanel \
            -lmadplayer -lDictEngine -lpcre -lspeakword -lchshw -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

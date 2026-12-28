// Sizes, paths and names of messages of the formula editor (libAskEdit.so).
#include "askeditconst.h"

#include <qtextcodec.h>
#include <stdlib.h>

extern const int BOX_MIN_WIDTH = 13;
extern const int BOX_MIN_HEIGHT = 23;
extern const int SMALL_BOX_MIN_WIDTH = 13;
extern const int SMALL_BOX_MIN_HEIGHT = 15;
extern const int MATHML_SCALE = 1;
extern const int CANVAS_SCALE = 2;
extern const int CANVAS_MINI_WIDTH = 100;
extern const int CANVAS_MINI_HEIGHT = 20;
extern const int CANVAS_MARGIN_SIZE = 10;
extern const int MAX_PATH_LEN = 256;
extern const char CONFIGUE_FILENAME[] = "AskEditor.conf";

char ASKCOPCHANNELSTR[] = "QPE/IMEStatus";
char ASKIMESHOWMSG[] = "imeShow(int)";
char ASKIMEHIDEMSG[] = "imeHide()";

const QString SYMBOL_SYS_PATH = "symbol/";
const QString PICS_SYS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/noahask/";
const QString I18N_PATH = QString(getenv("OPIEDIR")) + "/i18n/";
const QString I18N_PRE_NAME = "libAskEdit_";
const QString CONFIG_PATH = "/mnt/Settings/";
const QString CONFIGUE_FILE_SCRIPT = QTextCodec::codecForName("gb2312")->toUnicode(
    "# 说明：本文件为公式编辑器的配置文件，UTF8格式\n"
    "# TAB_BAR_SHOW 为显示的工具条序号\n"
    "# MathML 为MathML表达式\n");

/*
 * formtextdefin.cpp: formTextDefin (see formtextdefin.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextcodec.h>
#include "formtextdefin.h"

/* see MyQfileDialog::checkForTran() */
#ifdef NOAH_HOST_PORT
#define MAX_FILE "200"
#else
#define MAX_FILE "5"
#endif

formTextDefin::formTextDefin(int language)
{
    codec = QTextCodec::codecForName("GBK");
    if (language == 0) {
        e2c = codec->toUnicode(QString("E→C").latin1());
        c2e = codec->toUnicode(QString("C→E").latin1());
        title = "bi-directional translation";
        quit += QString("Quit");
        readResult = "Read Translation";
        cancel = "Cancel";
        wait = "Please wait…";
        cannotRead = "The text can not be read, quit!";
        tooBig = "File size is greater than " MAX_FILE " K, unable to complete translation!";
        resultTitle = "Translation Text";
        save = "Save";
        exists = "The file already existed, do you want to cover it?";
        cannotWrite = "The file can not be input, please check the list and the disk's capacity!";
        saved = "The translation has been saved!";
        noSpace = "No space, text can not be saved!";
        original = "original";
        translation = "translate";
    } else {
        e2c = codec->toUnicode(QString("英译中").latin1());
        c2e = codec->toUnicode(QString("中译英").latin1());
        title = codec->toUnicode(QString("双向翻译").latin1());
        quit = codec->toUnicode(QString("退出").latin1());
        readResult = codec->toUnicode(QString("看译文").latin1());
        cancel = codec->toUnicode(QString("取消").latin1());
        wait = codec->toUnicode(QString("请等待.....").latin1());
        cannotRead = codec->toUnicode(QString("选择文件无法读入，退出翻译！").latin1());
        tooBig = codec->toUnicode(QString("选择文件大小大于" MAX_FILE "K，无法完成翻译！").latin1());
        resultTitle = codec->toUnicode(QString("文章翻译结果").latin1());
        save = codec->toUnicode(QString("保存").latin1());
        exists = codec->toUnicode(QString("文件已经存在,是否要覆盖?").latin1());
        cannotWrite = codec->toUnicode(QString("文件无法写入，请确定目录存在或磁盘空间足够可写?").latin1());
        saved = codec->toUnicode(QString("翻译结果文件已经保存!").latin1());
        noSpace = codec->toUnicode(QString("磁盘空间已满，翻译结果无法保存!").latin1());
        original = codec->toUnicode(QString("原文").latin1());
        translation = codec->toUnicode(QString("译文").latin1());
    }
}

formTextDefin::~formTextDefin()
{
}

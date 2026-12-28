// YccFileBrowse (see yccfilebrowse.h).

#include <iostream>
#include "yccfilebrowse.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <captureword.h>
#include <dictquery.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccanswermainform.h"
#include "yccovermassagebox.h"
#include "yccchoiceexe.h"
#include "yccexamplebrowse.h"
#include "mytts.h"
#include <qpe/noahpage.h>

YccFileBrowse::YccFileBrowse(unsigned int index, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QString caption;
    QFont font("times", 12);
    QPixmap pix1, pix2, pix3;
#ifdef NOAH_HOST_PORT
    resize(320, 214);               // the vendor's goes on below the screen
#else
    setFixedSize(320, 240);
#endif
    SetCustomButtons(4);
    zsdName = title;
    if (title.length() > 7)
        caption = title.left(7) + "..";
    else
        caption = title;
    setCaption(caption);
    m_view = new NMQTextView(this);
    connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(selectTextToTranslate(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
    m_tts = new nkMyTTS();
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    m_view->setGeometry(0, 0, 320, 214);
    m_view->setBackgroundMode(NoBackground);
    if (!readAndShow(index))
        return;
    changeFontSize();
#ifdef NOAH_HOST_PORT
    setGeometry(noahPopupRect(parent, QRect(0, 26, 320, 214)));
#else
    move(-1, -1);
#endif
    show();
}

YccFileBrowse::~YccFileBrowse()
{
    m_tts->soundStop();
    if (m_tts) {
        delete m_tts;
        m_tts = NULL;
    }
}

QImage YccFileBrowse::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    bool down = state & QWSButton::MouseOver && state & QWSButton::Clicked;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (fontSize != 24)
            name += down ? "ZOOMIN_CLK.png" : "ZOOMIN_NOR.png";
        else
            name += down ? "ZOOMOUT_CLK.png" : "ZOOMOUT_NOR.png";
        break;
    case WindowDecorationInterface::ExtraB:
        name += down ? "PRACTISE_CLK.png" : "PRACTISE_NOR.png";
        break;
    case WindowDecorationInterface::ExtraC:
        name += down ? "SAMPLE_CLK.png" : "SAMPLE_NOR.png";
        break;
    case WindowDecorationInterface::ExtraD:
        name += down ? "tts_clk.png" : "tts.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccFileBrowse::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        m_tts->soundStop();
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    case WindowDecorationInterface::ExtraB:
        m_tts->soundStop();
        clickToExe();
        break;
    case WindowDecorationInterface::ExtraC:
        m_tts->soundStop();
        clickToExplain();
        break;
    case WindowDecorationInterface::ExtraD:
        checkToTTS();
        break;
    default:
        break;
    }
}

int YccFileBrowse::GetButtonWidth(WindowDecorationInterface::Button b)
{
    int width = NMTitleButtonsInterface::GetButtonWidth(b);
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        width = 38;
        break;
    case WindowDecorationInterface::ExtraC:
        width = 61;
        break;
    default:
        break;
    }
    return width;
}

int YccFileBrowse::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void YccFileBrowse::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK((char *)yfi.text));
    YCC_REPAINT_TITLE();
}

void YccFileBrowse::checkToTTS()
{
    if (m_tts->TTSIsPlaying()) {
        m_tts->soundStop();
        return;
    }
    // can the engine speak?
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    if (!param)
        return;
    memset(param, 0, sizeof(TTSParam));
#ifdef NOAH_HOST_PORT           // sounds are mixed
    int ret = 0;
    free(param);
#else
    int ret = TTS_PlaySound(param, "...");
    free(param);
    TTS_PlayStop();
#endif
    if (ret == 3) {
        YccOverMassageBox box(this);
        box.autoTiShi("声音设备被占用!", 3000);
        box.exec();
    } else {
        m_tts->sendToAutoScreen(m_view);
    }
}

void YccFileBrowse::selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos,
                                              NMQTextView::TextSelectionMethod method)
{
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        DictQueryClient::Query(text, (E_NM_DICTNAME)59);
    }
}

void YccFileBrowse::closeEvent(QCloseEvent *e)
{
    m_tts->soundStop();
    QDialog::closeEvent(e);
}

void YccFileBrowse::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        if (m_tts->TTSIsPlaying())
            m_tts->soundStop();
        else
            close();
    } else {
        QDialog::keyPressEvent(e);
    }
}

int YccFileBrowse::readAndShow(int file)
{
    if (!yccFR.readOneFileData(file))
        return 0;
    int examples = yccFR.getTestId(file, YCC_LT);
    int exercises = yccFR.getTestId(file, YCC_XT);
    if (!yccFR.readQuestion(examples, YCC_LT))
        return 0;
    if (!yccFR.readQuestion(exercises, YCC_XT))
        return 0;
    return 1;
}

void YccFileBrowse::clickToExplain()
{
#ifndef __mips__
    if (yfi.lt.num == 0) {          // vendor: shows what is left of the question before
        YccOverMassageBox box(this);
        box.autoTiShi("没有典型例题!", 2000);
        box.exec();
        return;
    }
#endif
    YccExampleBrowse dlg(this, "典型例题", FALSE, 1, FALSE);
    dlg.setName("exampleMain");
    dlg.exec(FALSE);
    changeFontSize();
}

void YccFileBrowse::clickToExe()
{
#ifndef __mips__
    if (yfi.xt.num == 0) {          // vendor: divides by zero
        YccOverMassageBox box(this);
        box.autoTiShi("没有练习题!", 2000);
        box.exec();
        return;
    }
#endif
#ifdef NOAH_HOST_PORT
    YccChoiceExe choice(this, QString::null, FALSE, 1, FALSE);
#else
    YccChoiceExe choice(0, QString::null, FALSE, 1, FALSE);
#endif
    choice.setName("testChoice");
    choice.exec(FALSE);
    if (choice.getReturn() == 1) {
        if (!choiceQuestion(yfi.xt.num, yfi.xt.total, yfi.xt.choice, 128))
            return;
        yfi.xt.theNum = 0;
        YccAnswerMainForm dlg(this, QString::null, FALSE, 1, FALSE);
        dlg.setName("testMain");
        dlg.exec(FALSE);
    }
    changeFontSize();
}

int YccFileBrowse::choiceQuestion(unsigned int max, unsigned int num, unsigned int *list, unsigned int size)
{
    srand(time(NULL));
    memset(list, 0, size * 4);
#ifndef __mips__
    if (num > max)                  // vendor: no check, the loop would never end (or divide by zero)
        num = max;
#endif
    unsigned int i = 0;
    while (i < num) {
        unsigned int n = rand() % max;
        unsigned int j;
        for (j = 0; j < i; j++) {
            if (n == list[j])
                break;
        }
        if (j == i)
            list[i++] = n;
    }
    return 1;
}

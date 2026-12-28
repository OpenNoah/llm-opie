// YccFileBrowse (see yccfilebrowse.h).

#include "yccfilebrowse.h"
#include <stdlib.h>
#include <string.h>
#include <qlayout.h>
#include <qlabel.h>
#include <qcombobox.h>
#include <captureword.h>
#include <dictquery.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "yccanswermainform.h"
#include "ycctishimassagebox.h"
#include "mytts.h"

YccFileBrowse::YccFileBrowse(unsigned int index, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QFont font("times", 12);
    QPixmap barPix, normal, pressed;
    m_unused = 0;
    switch (defaultType) {
    case YCC_JTJQ:
        SetCustomButtons(2);
        break;
    case YCC_ZHXL:
        SetCustomButtons(3);
        break;
    }
    setCaption(title);
    m_view = new NMQTextView(this);
    m_view->setFocusPolicy(NoFocus);
    connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(selectTextToTranslate(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
    m_tts = new nkMyTTS();
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    m_bar = new QLabel(this);
    m_bar->setFocusPolicy(NoFocus);
    YCC_LOAD(barPix, "task_bg.png");
    m_bar->setBackgroundPixmap(barPix);
    m_number = new QLabel(m_bar);
    m_number->setFocusPolicy(NoFocus);
    m_number->setBackgroundPixmap(barPix);
    m_total = new QLabel(m_bar);
    m_total->setFocusPolicy(NoFocus);
    m_total->setBackgroundPixmap(barPix);
    m_bar->setFont(font);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "task_bg.png"));     // not there: the path is missing
    YCC_LOAD(pressed, "button_clk.png");
    m_last = new yccButton(normal, pressed, "[上一篇]", m_bar);
    m_last->setFocusPolicy(NoFocus);
    m_last->setEnabled(FALSE);
    m_last->setMaximumWidth(65);
    m_last->setMaximumHeight(19);
    connect(m_last, SIGNAL(pressed ()), this, SLOT(lastButClk()));
    m_next = new yccButton(normal, pressed, "[下一篇]", m_bar);
    m_next->setFocusPolicy(NoFocus);
    m_next->setMaximumWidth(65);
    m_next->setMaximumHeight(19);
    connect(m_next, SIGNAL(pressed ()), this, SLOT(nextButClk()));
    m_jump = new QLabel(m_bar);
    m_jump->setFocusPolicy(NoFocus);
    m_jump->setBackgroundPixmap(barPix);
    m_jump->setText(YCC_GBK("跳到第"));
    m_combo = new QComboBox(m_bar);
    m_combo->setFocusPolicy(NoFocus);
    m_combo->setMaximumSize(40, 20);
    connect(m_combo, SIGNAL(activated (int)), this, SLOT(comboxClk(int)));
    m_pian = new QLabel(m_bar);
    m_pian->setFocusPolicy(NoFocus);
    m_pian->setBackgroundPixmap(barPix);
    m_pian->setText(YCC_GBK("篇"));
    m_barLayout = new QHBoxLayout(m_bar);
    m_barLayout->addWidget(m_number);
    m_barLayout->addWidget(m_total);
    m_barLayout->addWidget(m_last);
    m_barLayout->addWidget(m_next);
    m_barLayout->addWidget(m_jump);
    m_barLayout->addWidget(m_combo);
    m_barLayout->addWidget(m_pian);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    tId.index = index;
    if (!yccFR.createTestIndex())
        return;
    for (unsigned int i = 0; i < tId.num; i++)
        m_combo->insertItem(QString::number(i + 1));
    m_total->setText(YCC_GBK("共" + QString::number(tId.num) + "篇"));
    if (!readAndShow(tId.theFileNum))
        return;
    changeFontSize();
    showMaximized();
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
    switch (defaultType) {
    case YCC_JTJQ:
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (fontSize != 24)
                name += down ? "ZOOMIN_CLK.png" : "ZOOMIN_NOR.png";
            else
                name += down ? "ZOOMOUT_CLK.png" : "ZOOMOUT_NOR.png";
            break;
        case WindowDecorationInterface::ExtraB:
            name += down ? "tts_clk.png" : "tts.png";
            break;
        default:
            break;
        }
        break;
    case YCC_ZHXL:
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (fontSize != 24)
                name += down ? "ZOOMIN_CLK.png" : "ZOOMIN_NOR.png";
            else
                name += down ? "ZOOMOUT_CLK.png" : "ZOOMOUT_NOR.png";
            break;
        case WindowDecorationInterface::ExtraB:
            name += down ? "ANSWER_CLK.png" : "ANSWER_NOR.png";
            break;
        case WindowDecorationInterface::ExtraC:
            name += down ? "tts_clk.png" : "tts.png";
            break;
        default:
            break;
        }
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccFileBrowse::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (defaultType) {
    case YCC_JTJQ:
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            m_tts->soundStop();
            fontSize = setFontSize(fontSize);
            changeFontSize();
            break;
        case WindowDecorationInterface::ExtraB:
            checkToTTS();
            break;
        default:
            break;
        }
        break;
    case YCC_ZHXL:
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            m_tts->soundStop();
            fontSize = setFontSize(fontSize);
            changeFontSize();
            break;
        case WindowDecorationInterface::ExtraB:
            m_tts->soundStop();
            clickToQnswer();
            break;
        case WindowDecorationInterface::ExtraC:
            checkToTTS();
            break;
        default:
            break;
        }
        break;
    }
}

int YccFileBrowse::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (defaultType == YCC_ZHXL && b == WindowDecorationInterface::ExtraB)
        return 38;
    return 20;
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
    m_view->setText(YCC_GBK((char *)tId.text));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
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
#ifdef NOAH_HOST_PORT
    int ret = 0;                        // sounds are mixed
    free(param);
#else
    int ret = TTS_PlaySound(param, "...");
    free(param);
    TTS_PlayStop();
#endif
    if (ret == 3) {
        YccTishiMassageBox box(this);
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
    switch (e->key()) {
    case Key_Up:
        if (m_tts->TTSIsPlaying())
            m_tts->soundStop();
        m_view->scrollBy(0, -10);
        break;
    case Key_Down:
        if (m_tts->TTSIsPlaying())
            m_tts->soundStop();
        m_view->scrollBy(0, 10);
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

void YccFileBrowse::lastButClk()
{
    m_tts->soundStop();
    if (tId.theFileNum > 0) {
        tId.theFileNum--;
        if (readAndShow(tId.theFileNum))
            showTau();
    }
}

void YccFileBrowse::nextButClk()
{
    m_tts->soundStop();
    if (tId.theFileNum < tId.num - 1) {
        tId.theFileNum++;
        if (readAndShow(tId.theFileNum))
            showTau();
    }
}

void YccFileBrowse::comboxClk(int index)
{
    m_tts->soundStop();
    if (tId.theFileNum != (unsigned int)index) {
        tId.theFileNum = index;
        if (readAndShow(tId.theFileNum))
            showTau();
    }
}

int YccFileBrowse::readAndShow(int file)
{
    if (!yccFR.readOneFileData(file))
        return 0;
    m_number->setText(YCC_GBK("第" + QString::number(tId.theFileNum + 1) + "篇"));
    m_view->setText(YCC_GBK((char *)tId.text));
    m_combo->setCurrentItem(tId.theFileNum);
    return 1;
}

void YccFileBrowse::clickToQnswer()
{
    m_tts->soundStop();
    YccAnswerMainForm dlg(this, FALSE, QString::null, FALSE, 1, FALSE);
    dlg.setName("answerMain");
    dlg.exec(FALSE);
    changeFontSize();
}

void YccFileBrowse::showTau()
{
    if (tId.theFileNum == tId.num - 1)
        m_next->setEnabled(FALSE);
    else
        m_next->setEnabled(TRUE);
    if (tId.theFileNum == 0)
        m_last->setEnabled(FALSE);
    else
        m_last->setEnabled(TRUE);
}

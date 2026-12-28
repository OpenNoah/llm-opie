// YccJtjqFileBrowse (see yccjtjqfilebrowse.h).

#include "yccjtjqfilebrowse.h"
#include <stdlib.h>
#include <string.h>
#include <qlayout.h>
#include <captureword.h>
#include <dictquery.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "ycctishimassagebox.h"
#include "mytts.h"

YccJtjqFileBrowse::YccJtjqFileBrowse(unsigned int index, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QPixmap pix1, pix2, pix3;           // not used
    SetCustomButtons(2);
    int len = title.length();
    if (len > 24) {
        unsigned char src[256];
        unsigned char dst[256];
        memset(src, 0, sizeof(src));
        memset(dst, 0, sizeof(dst));
        strcpy((char *)src, title.latin1());
        int i = 0;
        do {
            if (src[i] > 0x80)
                i++;
            i++;
        } while (len - i > 22);
        strcpy((char *)dst, "..");
        for (int j = 2; src[i] != 0; i++, j++)
            dst[j] = src[i];
        setCaption(YCC_GBK((char *)dst));
    } else {
        setCaption(YCC_GBK(title));
    }
    m_tts = new nkMyTTS();
    m_view = new NMQTextView(this);
    m_view->setFocusPolicy(NoFocus);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(selectTextToTranslate(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    if (!yccFR.readOneFileData(index))
        return;
    changeFontSize();
    showMaximized();
}

YccJtjqFileBrowse::~YccJtjqFileBrowse()
{
    m_tts->soundStop();
    if (m_tts) {
        delete m_tts;
        m_tts = NULL;
    }
}

QImage YccJtjqFileBrowse::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    bool down = state & QWSButton::MouseOver && state & QWSButton::Clicked;
    if (b == WindowDecorationInterface::ExtraA) {
        if (fontSize != 24)
            name += down ? "ZOOMIN_CLK.png" : "ZOOMIN_NOR.png";
        else
            name += down ? "ZOOMOUT_CLK.png" : "ZOOMOUT_NOR.png";
    } else if (b == WindowDecorationInterface::ExtraB) {
        name += down ? "tts_clk.png" : "tts.png";
    }
    return QImage(YCC_PIC(name));
}

void YccJtjqFileBrowse::ButtonClicked(WindowDecorationInterface::Button b)
{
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
}

int YccJtjqFileBrowse::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void YccJtjqFileBrowse::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK((char *)tId.text));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void YccJtjqFileBrowse::checkToTTS()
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

void YccJtjqFileBrowse::selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos,
                                              NMQTextView::TextSelectionMethod method)
{
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(text, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        DictQueryClient::Query(text, (E_NM_DICTNAME)59);
    }
}

void YccJtjqFileBrowse::closeEvent(QCloseEvent *e)
{
    m_tts->soundStop();
    QDialog::closeEvent(e);
}

void YccJtjqFileBrowse::keyPressEvent(QKeyEvent *e)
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

void YccJtjqFileBrowse::lastButClk()
{
    m_tts->soundStop();
}

void YccJtjqFileBrowse::nextButClk()
{
    m_tts->soundStop();
}

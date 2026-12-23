/*
 * udadd.cpp: UDAdd (see udadd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qdir.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qscrollview.h>
#include <qmultilineedit.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "udadd.h"
#include "udglobal.h"
#include "usrengine.h"
#include "nmphoneticedit.h"
#include "nmcommonwidget.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_PORT
#define UD_COPY(to, text)   udCopy(to, text, sizeof(to))
#define UD_MODIFY(index)    modify(index)
#else
#define UD_COPY(to, text)   strcpy(to, (text).data())
#define UD_MODIFY(index)    Usr_ModifyWord(g_UD_dwWordIndex, m_pUsrWord, index)
#endif

UDAdd::UDAdd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pWordLabel(0), m_pPhoneticLabel(0), m_pTextLabel(0),
      m_pWord(0), m_pPhonetic(0), m_pKeyboard(0), m_pText(0), m_pScroll(0), m_pBox(0)
{
    m_pUnused[0] = 0;
    m_pUnused[1] = 0;
    m_pUnused[2] = 0;
    m_pLayout = 0;
    m_pUsrWord = 0;
    setFixedSize(320, 240);
    m_bReady = FALSE;
    m_pScroll = new QScrollView(this, 0, 0);
    m_pScroll->setGeometry(0, 0, 320, 214);
    m_pScroll->setFrameStyle(QFrame::NoFrame);
    m_pScroll->setVScrollBarMode(QScrollView::AlwaysOn);
    m_pScroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pBox = new QWidget(m_pScroll->viewport(), 0, 0);
    m_pBox->setGeometry(0, 0, 320, 214);
    m_pBox->setFixedWidth(m_pScroll->width() - 15);
    m_pScroll->addChild(m_pBox, 0, 0);
    m_pWordLabel = new QLabel(tr("Word:"), m_pBox, 0, 0);
    m_pWordLabel->setGeometry(5, 5, 40, 25);
    m_pWord = new QLineEdit(m_pBox, 0);
    m_pWord->setMaxLength(20);
    m_pWord->setGeometry(45, 5, 255, 25);
    m_pWord->setFixedWidth(255);
    m_pPhoneticLabel = new QLabel(tr("Phonetic:"), m_pBox, 0, 0);
    m_pPhoneticLabel->setGeometry(5, 30, 40, 25);
    m_pPhonetic = new NMPhoneticInput(m_pBox, 0);
    m_pPhonetic->setMaxLength(18);
    m_pPhonetic->setGeometry(45, 30, 255, 25);
    m_pPhonetic->setFixedWidth(255);
    m_pPhonetic->setInputMethodEnable(FALSE);
    m_pKeyboard = new NMPhoneDsp(this, 0);
    m_pKeyboard->hide();
    connect(m_pKeyboard, SIGNAL(sendMessage(int)), m_pPhonetic, SLOT(receiveMessage(int)));
    connect(m_pPhonetic, SIGNAL(getFocus()), m_pKeyboard, SLOT(show()));
    connect(m_pPhonetic, SIGNAL(loseFocus()), m_pKeyboard, SLOT(hide()));
    m_pTextLabel = new QLabel(tr("Explain:"), m_pBox, 0, 0);
    m_pTextLabel->setGeometry(5, 55, 320, 25);
    m_pText = new QMultiLineEdit(m_pBox, 0);
    m_pText->setGeometry(5, 80, 300, 284);
    m_pText->setMaxLength(128);
    m_pText->setFixedWidth(300);
    m_pText->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_pText->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_pLayout = new QVBoxLayout(this);
    m_pLayout->addWidget(m_pScroll);
    m_pUsrWord = (UsrWord *)malloc(sizeof(UsrWord));
    memset(m_pUsrWord, 0, sizeof(UsrWord));
    m_bSaving = FALSE;
    setCaption(tr("User dictionary"));
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(1);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
#ifdef NOAH_HOST_PORT
    m_edit = 0;
    m_oldWord[0] = 0;
#endif
#ifdef NOAH_HOST_RESIZE
    m_pPage = new NoahPage(this);
    m_pPage->add(m_pKeyboard, NoahPage::Mid - 158, NoahPage::End - 80, NoahPage::Mid + 158,
                 NoahPage::End + 2);
#endif
    showMaximized();
    m_bReady = TRUE;
}

QImage UDAdd::GetButtonImage(WindowDecorationInterface::Button, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    if ((state & 1) && (state & 2))
        path += QString("save_clk.png");
    else
        path += QString("save.png");
    return QImage(Dict_qembed_findData(path.ascii()));
}

void UDAdd::showEvent(QShowEvent *)
{
#ifdef NOAH_HOST_RESIZE
    if (m_bReady)
        m_pPage->openFrom(noahPageOf(0));
#endif
    if (m_bReady) {
        if (m_edit) {
            proClearAllText();
            QString s;
            if (Usr_GetContent(g_UD_dwWordIndex, m_pUsrWord) == 0) {
#ifdef NOAH_HOST_PORT
                strcpy(m_oldWord, m_pUsrWord->word);
#endif
                m_pWord->setText(QTextCodec::codecForName("gbk")->toUnicode(m_pUsrWord->word));
                m_pPhonetic->setText(proChangePhonetic(m_pUsrWord->phonetics));
                m_pPhonetic->initContent(m_pUsrWord->phonetics);
                m_pText->setText(QTextCodec::codecForName("gbk")->toUnicode(m_pUsrWord->text));
            } else {
                printf("======Usr_GetContent failed=\n");
            }
        } else {
            proClearAllText();
            m_pPhonetic->initContent("");
        }
    }
    m_pWord->setFocus();
}

/* Asks and saves if a field has text. The word and the explanation are copied
   without a check of their length: 128 double-byte characters of explanation
   (the most the field takes) are 256 bytes, the terminating NUL goes past the
   end of the record (vendor). */
void UDAdd::closeEvent(QCloseEvent *e)
{
    if (!m_bSaving) {
        memset(m_pUsrWord, 0, sizeof(UsrWord));
        if (m_pWord->text().length() || m_pPhonetic->text().length() || m_pText->text().length()) {
            QMessageBox *box = new QMessageBox(tr("information"), tr("are you sure to save the word?"),
                                               QMessageBox::Warning,
                                               QMessageBox::Yes | QMessageBox::Default,
                                               QMessageBox::No | QMessageBox::Escape,
                                               QMessageBox::Cancel, 0, 0, TRUE);
            box->setButtonText(QMessageBox::Cancel, tr("Cancel"));
            switch (box->exec()) {
            case QMessageBox::Cancel:
                delete box;
                return;
            case QMessageBox::Yes:
                if (m_pWord->text().length()) {
                    UD_COPY(m_pUsrWord->word, QTextCodec::codecForName("gbk")->fromUnicode(m_pWord->text()));
                    UD_COPY(m_pUsrWord->phonetics,
                           QTextCodec::codecForName("gbk")->fromUnicode(m_pPhonetic->getText()));
#ifdef __mips__
                    UD_COPY(m_pUsrWord->text, QTextCodec::codecForName("gbk")->fromUnicode(m_pText->text()));
#else
                    QCString text = QTextCodec::codecForName("gbk")->fromUnicode(m_pText->text());
                    if (text.length() >= sizeof(m_pUsrWord->text))
                        text = QTextCodec::codecForName("gbk")->fromUnicode(m_pText->text().left(127));
                    strcpy(m_pUsrWord->text, text.data());
#endif
                    unsigned short index;
#ifdef NOAH_HOST_PORT
                    bool saved = FALSE;
#endif
                    if (m_edit == 0) {
                        switch (Usr_AddWord(m_pUsrWord, &index)) {
                        case 0:
                            g_UD_DICT_WORD_NUM = Usr_GetWordCount();
                            emit setRefershMsg();
#ifdef NOAH_HOST_PORT
                            saved = TRUE;
#endif
                            break;
                        case 2:
                            QMessageBox::information(this, tr("information"), tr("the word Existed"));
                            break;
                        case 7:
                            QMessageBox::information(this, tr("information"), tr("dictionary full"));
                            break;
                        default:
                            QMessageBox::information(this, tr("information"), tr("add word failed"));
                            break;
                        }
                    } else {
                        switch (UD_MODIFY(&index)) {
                        case 0:
                            emit setRefershMsg();
#ifdef NOAH_HOST_PORT
                            saved = TRUE;
#endif
                            break;
                        case 2:
                            QMessageBox::information(this, tr("information"), tr("the word Existed"));
                            break;
                        default:
                            QMessageBox::information(this, tr("information"), tr("modify word failed"));
                            break;
                        }
                    }
#ifdef NOAH_HOST_PORT
                    if (!saved) {           /* the input stays */
                        delete box;
                        return;
                    }
#endif
                } else {
                    QMessageBox::information(this, tr("information"), tr("please input word"));
                    delete box;
                    return;
                }
                break;
            }
            delete box;
        }
    }
    QWidget::closeEvent(e);
}

/* The Save button. A word that is refused (it exists, the dictionary is full)
   closes the window as well: the input is lost (vendor).
   Usr_ModifyWord removes the old entry before it adds the new one: if the word
   was changed to one that exists, the entry is lost, and the list and the
   number of words are not updated (vendor; also in closeEvent). */
void UDAdd::proSave()
{
    unsigned short index;
#ifdef NOAH_HOST_PORT
    bool saved = FALSE;
#endif
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_bSaving = TRUE;
    memset(m_pUsrWord, 0, sizeof(UsrWord));
    if (m_pWord->text().length()) {
        QMessageBox *box = new QMessageBox(tr("information"), tr("are you sure to save the word?"),
                                           QMessageBox::Warning,
                                           QMessageBox::Yes | QMessageBox::Default,
                                           QMessageBox::No | QMessageBox::Escape,
                                           QMessageBox::Cancel, 0, 0, TRUE);
        box->setButtonText(QMessageBox::Cancel, tr("Cancel"));
        switch (box->exec()) {
        case QMessageBox::Yes:
            UD_COPY(m_pUsrWord->word, QTextCodec::codecForName("gbk")->fromUnicode(m_pWord->text()));
            UD_COPY(m_pUsrWord->phonetics,
                   QTextCodec::codecForName("gbk")->fromUnicode(m_pPhonetic->getText()));
            UD_COPY(m_pUsrWord->text, QTextCodec::codecForName("gbk")->fromUnicode(m_pText->text()));
            if (m_edit == 0) {
                switch (Usr_AddWord(m_pUsrWord, &index)) {
                case 0:
                    g_UD_DICT_WORD_NUM = Usr_GetWordCount();
                    emit setRefershMsg();
#ifdef NOAH_HOST_PORT
                    saved = TRUE;
#endif
                    break;
                case 2:
                    QMessageBox::information(this, tr("information"), tr("the word Existed"));
                    break;
                case 7:
                    QMessageBox::information(this, tr("information"), tr("dictionary full"));
                    break;
                default:
                    QMessageBox::information(this, tr("information"), tr("add word failed"));
                    break;
                }
            } else {
                switch (UD_MODIFY(&index)) {
                case 0:
                    emit setRefershMsg();
#ifdef NOAH_HOST_PORT
                    saved = TRUE;
#endif
                    break;
                case 2:
                    QMessageBox::information(this, tr("information"), tr("the word Existed"));
                    break;
                default:
                    QMessageBox::information(this, tr("information"), tr("modify word failed"));
                    break;
                }
            }
#ifdef NOAH_HOST_PORT
            if (!saved)             /* the input stays */
                break;
#endif
            /* fall through */
        case QMessageBox::No:
            close(FALSE);
            break;
        }
        delete box;
    } else {
        QMessageBox::information(this, tr("information"), tr("please input word"));
    }
    m_bSaving = FALSE;
}

void UDAdd::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA)
        proSave();
}

/* The stored phonetics as text; empty if one of the bytes is not a sign. */
QString UDAdd::proChangePhonetic(const char *phonetics)
{
    QString r;
    int len = strlen(phonetics);
    for (int i = 0; i < len; i++) {
        if (phonetics[i] < 33 || phonetics[i] > 78)
            return QString::null;
        r += QTextCodec::codecForName("gbk")->toUnicode(s_phonetics[phonetics[i] - 33][1]);
    }
    return r;
}

bool UDAdd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Prior:
            proPageUp();
            break;
        case Key_Next:
            proPageDown();
            break;
        }
    }
    return NMQWidget::event(e);
}

#define UD_DELETE(p) if (p) { delete p; p = 0; }

UDAdd::~UDAdd()
{
    UD_DELETE(m_pWordLabel);
    UD_DELETE(m_pPhoneticLabel);
    UD_DELETE(m_pTextLabel);
    UD_DELETE(m_pWord);
    UD_DELETE(m_pPhonetic);
    UD_DELETE(m_pKeyboard);
    UD_DELETE(m_pText);
#ifdef NOAH_HOST_PORT
    UD_DELETE(m_pBox);              /* the scroll view deletes it as well */
#endif
    UD_DELETE(m_pScroll);
    UD_DELETE(m_pBox);
    UD_DELETE(m_pUnused[0]);
    UD_DELETE(m_pUnused[1]);
    UD_DELETE(m_pUnused[2]);
    UD_DELETE(m_pLayout);
    if (m_pUsrWord) {
        free(m_pUsrWord);
        m_pUsrWord = 0;
    }
}

QString UDAdd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("save word");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

int UDAdd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

int UDAdd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void UDAdd::setDefInputMethods(unsigned short methods, unsigned short current)
{
    m_pWord->setDefInputMethods(methods, current);
    m_pText->setDefInputMethods(methods, current);
}

/* The field before. */
void UDAdd::proPageUp()
{
    if (m_pText->hasFocus()) {
        Global::hideInputMethod();
        m_pPhonetic->setFocus();
    } else if (m_pPhonetic->hasFocus()) {
        Global::showInputMethod();
        m_pWord->setFocus();
    } else if (m_pWord->hasFocus()) {
        Global::showInputMethod();
        m_pText->setFocus();
    }
}

/* The next field. */
void UDAdd::proPageDown()
{
    if (m_pWord->hasFocus()) {
        Global::hideInputMethod();
        m_pPhonetic->setFocus();
    } else if (m_pPhonetic->hasFocus()) {
        Global::showInputMethod();
        m_pText->setFocus();
    } else if (m_pText->hasFocus()) {
        Global::showInputMethod();
        m_pWord->setFocus();
    }
}

void UDAdd::proClearAllText()
{
    m_pWord->clear();
    m_pPhonetic->clear();
    m_pText->clear();
}

#ifdef NOAH_HOST_PORT
/* Saves the changed word. The main window can be used while this one is open,
   so g_UD_dwWordIndex may be another word's by now. */
int UDAdd::modify(unsigned short *index)
{
    int pos = -1;
    if (Usr_GetIndexByHeadword(m_oldWord, &pos) == 3)
        return Usr_ModifyWord(pos, m_pUsrWord, index);
    const int ret = Usr_AddWord(m_pUsrWord, index);     /* deleted meanwhile */
    g_UD_DICT_WORD_NUM = Usr_GetWordCount();
    return ret;
}
#endif

#ifdef NOAH_HOST_RESIZE
static void udPlace(QWidget *w, int x, int y, int width, int height)
{
    w->setMinimumSize(0, 0);        /* the vendor's setFixedWidth */
    w->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    w->setGeometry(x, y, width, height);
}

/* The fields follow the window's size. */
void UDAdd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pText)
        return;
    const bool device = width() <= 324 && height() >= 205 && height() <= 245;
    const int w = device ? 320 : width(), h = device ? 214 : height();
    udPlace(m_pBox, m_pBox->x(), m_pBox->y(), w - 15, h);
    udPlace(m_pWord, 45, 5, w - 65, 25);
    udPlace(m_pPhonetic, 45, 30, w - 65, 25);
    udPlace(m_pText, 5, 80, w - 20, device ? 284 : QMAX(h - 85, 60));
    m_pBox->update();               /* where the keyboard was */
}
#endif

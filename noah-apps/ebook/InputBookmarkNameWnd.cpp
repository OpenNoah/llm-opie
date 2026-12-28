/*
 * InputBookmarkNameWnd.cpp: InputBookmarkNameWnd (see InputBookmarkNameWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "InputBookmarkNameWnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#include "ebback.h"
#endif
#include "BookmarkManageWnd.h"
#include "WndController.h"
/* At most 60 characters; vendor: in GBK these can be 120 bytes, the name holds 60 */
void InputBookmarkNameWnd::SlotsTextChanged(const QString &text)
{
    if (!text.isNull() && !text.isEmpty()) {
        if (text.length() > 60) {
            m_edit->backspace();
            m_state = 2;
        } else
            m_state = 2;
    } else {
        m_state = 1;
    }
}

void InputBookmarkNameWnd::procOk()
{
    BookmarkManageWnd *w = (BookmarkManageWnd *)WndController::Instance()->GetWnd(WND_BOOKMARK);
    if (!w)
        return;
    QString text = m_edit->text();
    if (!text.isNull() && !text.isEmpty()) {
#ifdef __mips__
        qstrcpy(m_bookmark->name, QTextCodec::codecForName("gbk")->fromUnicode(text));
#else
        qstrncpy(m_bookmark->name, QTextCodec::codecForName("gbk")->fromUnicode(text), sizeof(m_bookmark->name));
#endif
        w->SetOK(TRUE);
        m_edit->setText(QString::null);
        m_state = 1;
        procBack();
    }
}

E_WndFlag InputBookmarkNameWnd::Flag()
{
    return WND_BOOKMARKNAME;
}

int InputBookmarkNameWnd::Activate()
{
    InitActivateData();
    showMaximized();
    m_edit->show();
    return 0;
}

InputBookmarkNameWnd::~InputBookmarkNameWnd()
{
    removeEventFilter(this);
}

void InputBookmarkNameWnd::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    QPixmap back;
#ifdef NOAH_HOST_RESIZE
    back.convertFromImage(ebBack(QString(EB_PICTURES) + "rename.png", width(), height()));
#else
    back.convertFromImage(QImage(QString(EB_PICTURES) + "rename.png"));
#endif
    p.drawPixmap(0, 0, back);
    p.drawText(15, 34, QObject::tr("Input bookmark name"));
}


InputBookmarkNameWnd::InputBookmarkNameWnd(QWidget *parent, bool hasTaskBar) : AbstractWnd(parent, 0, 0, hasTaskBar)
{
    m_edit = 0;
    m_bookmark = 0;
    m_button = 0;
    setCaption(QObject::tr("bookmark Rename"));
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    clearWFlags(WStyle_Minimize);
    setName("InputBookmarkNameWnd");
    setGeometry(0, 0, 320, 240);
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#endif
    QFont font;
    font.setPointSize(16);
    setFont(font);
    if (!m_edit) {
        m_edit = new NMLineEdit(this);
        m_edit->setGeometry(15, 41, 223, 30);
        connect(m_edit, SIGNAL(textChanged( const QString &)), this, SLOT(SlotsTextChanged(const QString &)));
    }
    if (!m_button) {
        QPixmap down;
        down.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_clk.png"));
        QPixmap gray;
        gray.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_gry.png"));
        m_button = new NMQPushButton(this);
        m_button->SetPixmap(down, gray);
        m_button->setText(QObject::tr("Comfirm"));
        m_button->setGeometry(245, 41, 55, 30);
        connect(m_button, SIGNAL(clicked()), this, SLOT(procOk()));
    }
    installEventFilter(this);
    QPEApplication::setInputMethodHint(this, (QPEApplication::InputMethodHint)2);
}

int InputBookmarkNameWnd::Unactivate()
{
    hide();
    return 0;
}

bool InputBookmarkNameWnd::eventFilter(QObject *, QEvent *)
{
    return FALSE;
}

void InputBookmarkNameWnd::SetBookmark(T_Bookmark *bookmark, char *name)
{
    m_bookmark = bookmark;
    if (!name) {
        m_edit->setText(QString::fromLocal8Bit(bookmark->name));
        return;
    }
    m_edit->setText(QString::fromLocal8Bit(name));
}

void InputBookmarkNameWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        procOk();
        break;
    case Key_F6: {
#ifdef NOAH_HOST_PORT
        qApp->quit();
#else
        WndController *controller = WndController::Instance();
        if (controller)
            delete controller;
#endif
        break;
    }
    }
}

void InputBookmarkNameWnd::procBack()
{
    if (m_state == 2) {
        m_edit->backspace();
        m_deleted = TRUE;
    } else if (m_state == 1) {
        m_deleted = FALSE;
        WndController::Instance()->returnWnd();
    }
}

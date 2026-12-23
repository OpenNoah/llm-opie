// HBAdvanced (see hbadvanced.h).

#include "hbadvanced.h"
#include <qframe.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <string.h>
#include "nk2messagebox.h"
#include "nk2noh.h"
#include "hbpublic.h"
#include "hbresult.h"
#include "hbmainwindow.h"

// The fields' places on the background picture.
static QRect s_nameRect(96, 20, 163, 18);
static QRect s_isbnRect(96, 49, 163, 18);
static QRect s_textRect(96, 78, 163, 18);
static QPoint s_btnSearchPos(269, 76);

HBAdvanced::~HBAdvanced()
{
    HBResult::freeWindow();
    if (m_name) {
        delete m_name;
        m_name = 0;
    }
    if (m_isbn) {
        delete m_isbn;
        m_isbn = 0;
    }
    if (m_text) {
        delete m_text;
        m_text = 0;
    }
    if (m_btnSearch) {
        delete m_btnSearch;
        m_btnSearch = 0;
    }
    if (m_frame) {
        delete m_frame;
        m_frame = 0;
    }
}

void HBAdvanced::initUI()
{
    setCaption(tr("Advanced Books Search"));
    m_frame = new QFrame(this, 0, 0, true);
    m_frame->setBackgroundPixmap(hbLoadPixmap(QString("bg_advanced")));
    QFrame *frame = m_frame;
    setCentralWidget(frame);
    m_name = new QLineEdit(frame, 0);
    m_name->setFrame(false);
    m_name->setGeometry(s_nameRect);
    m_name->setMaxLength(128);
    QFont font(m_name->font());
    font.setPointSize(16);
    m_name->setFont(font);
    m_name->setDefInputMethods(0x1b, 8);
    m_isbn = new QLineEdit(frame, 0);
    m_isbn->setFrame(false);
    m_isbn->setGeometry(s_isbnRect);
    m_isbn->setMaxLength(128);
    m_isbn->setFont(font);
    m_isbn->setDefInputMethods(0x1b, 8);
    m_text = new QLineEdit(frame, 0);
    m_text->setFrame(false);
    m_text->setGeometry(s_textRect);
    m_text->setMaxLength(128);
    m_text->setFont(font);
    m_text->setDefInputMethods(0x1b, 8);
    m_btnSearch = new QPushButton(tr("Start Search"), frame, 0);
    m_btnSearch->setBackgroundOrigin(ParentOrigin);
    m_btnSearch->setBackgroundPixmap(hbLoadPixmap(QString("bg_advanced")));
    m_btnSearch->setFixedSize(40, 22);
    m_btnSearch->setDefault(true);
    m_btnSearch->move(s_btnSearchPos);
    connect(m_btnSearch, SIGNAL(clicked()), this, SLOT(procSearch()));
    showMaximized();
}

HBAdvanced::HBAdvanced(QWidget *parent, const char *name)
    : NK2Window(parent, "advanced", 0, 0)
{
    initUI();
}

void HBAdvanced::showWindow(QWidget *parent)
{
    HBAdvanced *w = new HBAdvanced(parent, 0);
    w->exec(true);
    delete w;
}

bool HBAdvanced::checkInput()
{
    QString name = m_name->text();
    QString isbn = m_isbn->text();
    QString text = m_text->text();
    text.replace(QRegExp(QString("[!-/:-@\\[-`{-\x80]"), true, false), QString(""));
    name = name.stripWhiteSpace();
    isbn = isbn.stripWhiteSpace();
    text = text.stripWhiteSpace();
    m_name->setText(name);
    m_isbn->setText(isbn);
    m_text->setText(text);
    if (name.isEmpty() && isbn.isEmpty() && text.isEmpty()) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr(PLEASE_INPUT_KEYWORD.latin1()));
        return false;
    }
    return true;
}

void HBAdvanced::procSearch()
{
    // RE: same behaviour, not instruction-identical: registers only.
    if (checkInput()) {
        tagBookInfoStruct info;
        strcpy((char *)info.name, QTextCodec::codecForName("GBK")->fromUnicode(m_name->text()));
        strcpy((char *)info.isbn, QTextCodec::codecForName("GBK")->fromUnicode(m_isbn->text()));
        strcpy((char *)info.text, QTextCodec::codecForName("GBK")->fromUnicode(m_text->text()));
        HBResult::showWindow(info, this, 0);
    }
}

void HBAdvanced::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Up:
        if (m_text->hasFocus())
            m_isbn->setFocus();
        else if (!m_isbn->hasFocus())
            m_text->setFocus();
        else
            m_name->setFocus();
        break;
    case Key_Down:
        if (m_name->hasFocus())
            m_isbn->setFocus();
        else if (m_isbn->hasFocus())
            m_text->setFocus();
        else
            m_name->setFocus();
        break;
    case Key_Enter:
        procSearch();
        break;
    }
    NK2Window::keyPressEvent(e);
}

#ifdef NOAH_HOST_RESIZE
void HBAdvanced::resizeEvent(QResizeEvent *e)
{
    const QPoint d((width() - 320) / 2, 0);
    const QPixmap bg = hbBackground(QString("bg_advanced"), width(), height());
    m_frame->setBackgroundPixmap(bg);
    m_btnSearch->setBackgroundPixmap(bg);
    m_name->move(s_nameRect.topLeft() + d);
    m_isbn->move(s_isbnRect.topLeft() + d);
    m_text->move(s_textRect.topLeft() + d);
    m_btnSearch->move(s_btnSearchPos + d);
    NK2Window::resizeEvent(e);
}
#endif

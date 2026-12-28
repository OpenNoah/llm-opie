/*
 * SearchFileNameByKeyWnd.cpp: SearchFileNameByKeyWnd (see SearchFileNameByKeyWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/qpeapplication.h>
#include "SearchFileNameByKeyWnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#include "ebback.h"
#endif
#include "commonfuncs.h"
SearchFileNameByKeyWnd::~SearchFileNameByKeyWnd()
{
}

void SearchFileNameByKeyWnd::procConfirmSelect()
{
    QString text = m_edit->text();
    if (text.isNull() || text.isEmpty())
        return;
    m_edit->setText(QString::null);
    emit SearchKeyWords(text);
    close();
}

void SearchFileNameByKeyWnd::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return)
        close();
    else if (e->key() == Key_Enter)
        procConfirmSelect();
    else if (e->key() == Key_Escape)
        close();
}

void SearchFileNameByKeyWnd::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    QPixmap back;
#ifdef NOAH_HOST_RESIZE
    back.convertFromImage(ebBack(QString(EB_PICTURES) + "search.png", width(), height()));
#else
    back.convertFromImage(QImage(QString(EB_PICTURES) + "search.png"));
#endif
    p.drawPixmap(0, 0, back);
    p.drawText(15, 34, QObject::tr("Input Key Words"));
}


SearchFileNameByKeyWnd::SearchFileNameByKeyWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_edit = 0;
    m_button = 0;
    setName("SearchFileNameByKeyWnd");
    setCaption(QObject::tr("Search File Name"));
    clearWFlags(WStyle_Minimize);
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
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
        /* vendor: there is no such slot here */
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
        connect(m_button, SIGNAL(clicked()), this, SLOT(procConfirmSelect()));
    }
    QPEApplication::setInputMethodHint(this, (QPEApplication::InputMethodHint)2);
}

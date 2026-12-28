/*
 * CSettingWnd.cpp: CSettingWnd (see CSettingWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qbuttongroup.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include "CSettingWnd.h"
#include "CImageButton.h"
#include "CSettingWnd_Font.h"
#include "CSettingWnd_Read.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

CSettingWnd::CSettingWnd(T_TextRead *read) : NMQWidget(0, 0, 0, FALSE), m_cfg(&read->cfg), m_ok(FALSE)
{
    m_readPage = 0;
    m_fontPage = 0;
    m_group = new QButtonGroup(this);
    m_group->setGeometry(0, 20, 320, 162);
    m_group->show();
    m_btnOK = new QPushButton(QObject::tr("Comfirm"), this);
    m_btnOK->setGeometry(150, 187, 60, 25);
    connect(m_btnOK, SIGNAL(clicked()), this, SLOT(btnOKClicked()));
    m_btnCancel = new QPushButton(QObject::tr("Concel"), this);
    m_btnCancel->setGeometry(250, 187, 60, 25);
    connect(m_btnCancel, SIGNAL(clicked()), this, SLOT(close()));
    m_normal = QString(EB_PICTURES) + QString("normal.png");
    m_down = QString(EB_PICTURES) + QString("down.png");
    m_readPage = (T_SettingPage *)malloc(sizeof(T_SettingPage));
    m_readPage->index = 0;
    m_readPage->button = 0;
    m_readPage->wnd = 0;
    m_fontPage = (T_SettingPage *)malloc(sizeof(T_SettingPage));
    m_fontPage->wnd = 0;
    m_fontPage->button = 0;
    m_fontPage->index = 1;
    InitReadSetting();
    InitFontSetting();
    QFont font("times", 16);
    setFont(font);
    clearWFlags(WStyle_Minimize);
    setName("CSettingWnd");
    setCaption(QObject::tr("Setting"));
#ifdef NOAH_HOST_RESIZE
    setWFlags(WDestructiveClose);
    noahOwnLayout(this);
#else
    setWFlags(WDestructiveClose | WResizeNoErase | WRepaintNoErase);
#endif
    setWFlags(getWFlags() | WStyle_ContextHelp);
    showMaximized();
    setFocus();
}

#ifdef NOAH_HOST_RESIZE
void CSettingWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    const QPoint by = QPoint(QMAX(width() - 320, 0) / 2, QMAX(height() - 214, 0) / 2) - (m_group->pos() - QPoint(0, 20));
    QWidget *const all[] = { m_group, m_btnOK, m_btnCancel, m_readPage->button, m_fontPage->button };
    for (int i = 0; i < 5; i++)
        all[i]->move(all[i]->pos() + by);
    if (!by.isNull())
        QTimer::singleShot(0, m_readPage->wnd, SLOT(repaint()));        // the pages move with their old pixels
}
#endif

void CSettingWnd::InitReadSetting()
{
    m_read = new CSettingWnd_Read(m_group, *m_cfg);
    m_readPage->wnd = m_read;
    m_read->setGeometry(0, 4, 320, 196);
    m_readPage->wnd->hide();
    m_readPage->button = new CImageButton(this, QObject::tr("ReadSetting"), m_normal, m_down, TRUE);
    m_readPage->button->setGeometry(5, 2, 85, 20);
    connect(m_readPage->button, SIGNAL(clicked()), this, SLOT(ReadClicked()));
    m_readPage->wnd->show();
    m_readPage->button->PopDown();
}

void CSettingWnd::btnOKClicked()
{
    m_ok = TRUE;
    close();
}

void CSettingWnd::ReadClicked()
{
    m_fontPage->button->PopUp();
    m_readPage->button->PopDown();
    m_fontPage->wnd->hide();
    m_readPage->wnd->show();
}

void CSettingWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        btnOKClicked();
        break;
    case Key_Escape:
    case Key_F6:
        close();
        break;
    case Key_Left:
    case Key_Right:
        if (m_fontPage->wnd->isVisible())
            ReadClicked();
        else
            FontClicked();
        break;
    }
}

void CSettingWnd::tbwMainCurrentChanged(QWidget *)
{
}

void CSettingWnd::paintEvent(QPaintEvent *)
{
}

void CSettingWnd::InitFontSetting()
{
    m_font = new CSettingWnd_Font(m_group, *m_cfg);
    m_fontPage->wnd = m_font;
    m_font->setGeometry(0, 0, 320, 190);
    m_fontPage->wnd->hide();
    m_fontPage->button = new CImageButton(this, QObject::tr("FontSetting"), m_normal, m_down, TRUE);
    m_fontPage->button->setGeometry(93, 2, 85, 20);
    connect(m_fontPage->button, SIGNAL(clicked()), this, SLOT(FontClicked()));
}

void CSettingWnd::FontClicked()
{
    m_readPage->button->PopUp();
    m_fontPage->button->PopDown();
    m_readPage->wnd->hide();
    m_fontPage->wnd->show();
}

void CSettingWnd::focusOutEvent(QFocusEvent *)
{
    setFocus();
}

CSettingWnd::~CSettingWnd()
{
    if (m_ok) {
        m_cfg->speed = m_read->m_speed;
        m_cfg->mode = m_read->m_mode;
        m_cfg->words = m_read->m_words;
        m_cfg->fontSize = m_font->m_fontSize;
        m_cfg->color = m_font->m_color;
        m_cfg->background = m_font->m_background;
        m_ok = FALSE;
        emit SettingChanged(0);
    }
    if (m_readPage->button)
        delete m_readPage->button;
    m_readPage->button = 0;
    free(m_readPage);
    m_readPage = 0;
    if (m_fontPage->button)
        delete m_fontPage->button;
    m_fontPage->button = 0;
    free(m_fontPage);
    m_fontPage = 0;
}

/* Not called */
int CSettingWnd::Unactivate()
{
    hide();
    return 0;
}

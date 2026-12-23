/*
 * mainwindow.cpp: MainWindow (see mainwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qlabel.h>
#include <qimage.h>
#include <qpe/qpeapplication.h>
#include "mainwindow.h"
#include "formtextdefin.h"
#include "myskinbutton.h"
#include "translatemainwindow.h"
#include "myqfiledialog.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

static QString s_ec1("ec_1.png");
static QString s_ce1("ce_1.png");
static QString s_file1("file_1.png");
static QString s_ecSel("e2c_fx.png");
static QString s_ceSel("c2e_fx.png");
static QString s_fileSel("file_fx.png");
static QString s_form("Form1.png");

#define PICS "pics/np1000/translate/"

MainWindow::MainWindow(int w, int h, QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_pmBack.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + s_form));
    m_pmE2C.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + s_ec1));
    m_pmE2CSel.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + s_ecSel));
    m_pmC2E.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + s_ce1));
    m_pmC2ESel.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + s_ceSel));
    m_pmFile.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + s_file1));
    m_pmFileSel.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + s_fileSel));

    formTextDefin text(1);
    setCaption(text.title);
    m_w = w;
    m_h = h;
    m_back = new QLabel(this);
    m_back->setGeometry(0, 0, m_pmBack.width(), m_pmBack.height());
    m_back->setPixmap(m_pmBack);

    m_btnE2C = 0;
    m_btnC2E = 0;
    m_btnFile = 0;
    m_btnE2C = new MySkinButton("E2C", m_back, m_pmE2C, m_pmE2CSel, m_pmDisabled);
    m_btnC2E = new MySkinButton("C2E", m_back, m_pmC2E, m_pmC2ESel, m_pmDisabled);
    m_btnFile = new MySkinButton("f2f", m_back, m_pmFile, m_pmFileSel, m_pmDisabled);

    m_btnE2C->setFocusPolicy(NoFocus);
    m_btnE2C->setGeometry((m_pmBack.width() - m_pmE2C.width() * 2) / 3,
                          (m_pmBack.height() - m_pmE2C.height() * 2) / 3,
                          m_pmE2C.width(), m_pmE2C.height());
    connect(m_btnE2C, SIGNAL(pressed ()), this, SLOT(TranslateBeginE2C()));
    m_btnC2E->setFocusPolicy(NoFocus);
    m_btnC2E->setGeometry((m_pmBack.width() - m_pmE2C.width() * 2) / 3 * 2 + m_pmE2C.width(),
                          (m_pmBack.height() - m_pmE2C.height() * 2) / 3,
                          m_pmC2E.width(), m_pmC2E.height());
    connect(m_btnC2E, SIGNAL(pressed ()), this, SLOT(TranslateBeginC2E()));
    m_btnFile->setFocusPolicy(NoFocus);
    m_btnFile->setGeometry((m_pmBack.width() - m_pmE2C.width() * 2) / 3,
                           (m_pmBack.height() - m_pmE2C.height() * 2) / 3 * 2 + m_pmE2C.height(),
                           m_pmFile.width(), m_pmFile.height());
    connect(m_btnFile, SIGNAL(pressed ()), this, SLOT(TranslateBeginF2F()));

    toDrawXiahHua(E2C, FALSE);
    toDrawXiahHua(C2E, TRUE);
    toDrawXiahHua(F2F, TRUE);
    m_current = E2C;
    m_translate = 0;
    m_fileDialog = 0;
    setFixedSize(320, 240);
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this, QSize(320, 214));        /* laid out in resizeEvent */
#endif
}

#ifdef NOAH_HOST_RESIZE
/* The (white) background grows; the buttons share the room as the vendor
   shares the background's. */
void MainWindow::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    const bool large = width() > 324 || height() > 245;
    const int w = large ? width() : m_pmBack.width();
    const int h = large ? height() : m_pmBack.height();
    if (m_back->width() == w && m_back->height() == h)
        return;
    QPixmap back = m_pmBack;
    if (large)
        back.convertFromImage(m_pmBack.convertToImage().smoothScale(w, h));
    m_back->setGeometry(0, 0, w, h);
    m_back->setPixmap(back);
    const int bw = m_pmE2C.width(), bh = m_pmE2C.height();
    const int dx = (w - bw * 2) / 3, dy = (h - bh * 2) / 3;
    m_btnE2C->move(dx, dy);
    m_btnC2E->move(dx * 2 + bw, dy);
    m_btnFile->move(dx, dy * 2 + bh);
}
#endif

MainWindow::~MainWindow()
{
    if (m_btnC2E)
        delete m_btnC2E;
    if (m_btnE2C)
        delete m_btnE2C;
    if (m_btnFile)
        delete m_btnFile;
    m_btnE2C = 0;
    m_btnC2E = 0;
    m_btnFile = 0;
}

/* Draws one button in its normal or its selected picture and makes it the
   current one. */
void MainWindow::toDrawXiahHua(int button, bool normal)
{
    switch (button) {
    case E2C:
        if (normal)
            m_btnE2C->m_normal = m_pmE2C;
        else
            m_btnE2C->m_normal = m_pmE2CSel;
        m_btnE2C->repaint();
        m_current = E2C;
        break;
    case C2E:
        if (normal)
            m_btnC2E->m_normal = m_pmC2E;
        else
            m_btnC2E->m_normal = m_pmC2ESel;
        m_btnC2E->repaint();
        m_current = C2E;
        break;
    case F2F:
        if (normal)
            m_btnFile->m_normal = m_pmFile;
        else
            m_btnFile->m_normal = m_pmFileSel;
        m_btnFile->repaint();
        m_current = F2F;
        break;
    }
}

void MainWindow::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Left:
    case Key_Up:
        toDrawXiahHua(m_current, TRUE);
        m_current--;
        if (m_current == 0)
            m_current = F2F;
        toDrawXiahHua(m_current, FALSE);
        break;
    case Key_Right:
    case Key_Down:
        toDrawXiahHua(m_current, TRUE);
        m_current++;
        if (m_current > F2F)
            m_current = E2C;
        toDrawXiahHua(m_current, FALSE);
        break;
    case Key_Enter:
        switch (m_current) {
        case E2C:
            TranslateBeginE2C();
            return;
        case C2E:
            TranslateBeginC2E();
            return;
        case F2F:
            TranslateBeginF2F();
            return;
        }
    default:
        QWidget::keyPressEvent(e);
    }
}

void MainWindow::TranslateBeginE2C()
{
    if (m_current != E2C) {
        toDrawXiahHua(m_current, TRUE);
        m_current = E2C;
        toDrawXiahHua(m_current, FALSE);
    }
#ifdef NOAH_HOST_PORT
    /* Host windows lie side by side: this one can be clicked while the other
       is open (and in its loop of reading aloud). */
    if (m_translate && m_translate->isVisible()) {
        m_translate->setDirection(0);
        m_translate->raise();
        m_translate->setActiveWindow();
        return;
    }
#endif
    if (m_translate) {
        delete m_translate;
        m_translate = 0;
    }
    m_translate = new TranslateMainWindow(1, this, "Translate", FALSE, WType_TopLevel, TRUE);
    m_translate->showMaximized();
}

void MainWindow::TranslateBeginC2E()
{
    if (m_current != C2E) {
        toDrawXiahHua(m_current, TRUE);
        m_current = C2E;
        toDrawXiahHua(m_current, FALSE);
    }
#ifdef NOAH_HOST_PORT
    /* Host windows lie side by side: this one can be clicked while the other
       is open (and in its loop of reading aloud). */
    if (m_translate && m_translate->isVisible()) {
        m_translate->setDirection(1);
        m_translate->raise();
        m_translate->setActiveWindow();
        return;
    }
#endif
    if (m_translate) {
        delete m_translate;
        m_translate = 0;
    }
    m_translate = new TranslateMainWindow(2, this, "Translate", FALSE, WType_TopLevel, TRUE);
    m_translate->showMaximized();
}

/* Vendor: the dialog is not kept in m_fileDialog, so each call leaves the last
   one behind as a hidden child. */
void MainWindow::TranslateBeginF2F()
{
    if (m_current != F2F) {
        toDrawXiahHua(m_current, TRUE);
        m_current = F2F;
        toDrawXiahHua(m_current, FALSE);
    }
    if (m_fileDialog) {
        delete m_fileDialog;
        m_fileDialog = 0;
    }
    MyQfileDialog *dlg = new MyQfileDialog(this, "SelectType", FALSE,
                                           WType_TopLevel | WStyle_NoBorderEx, TRUE);
    dlg->show();
}

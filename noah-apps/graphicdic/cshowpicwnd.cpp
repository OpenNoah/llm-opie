/*
 * cshowpicwnd.cpp: CShowPicWnd (see cshowpicwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include "cshowpicwnd.h"
#include "cshowsubpicwnd.h"
#include "gdglobal.h"
#include "madplayer.h"
#include "madplayerbuf.h"
#include "nmcommondefs.h"
#include "tjengine.h"
#include "tts.h"

#ifdef NOAH_HOST_RESIZE
extern bool noah_qws_rootless();     /* libqte */
#include <qpe/noahpage.h>
#else
#define PicX(x) (x)
#define PicY(y) (y)
#define BoxBottom() m_bottom
#endif

#define PIC_DATA_SIZE 0x34800       /* room for a picture's record */

void CShowPicWnd::paintEvent(QPaintEvent *)
{
}

CShowPicWnd::CShowPicWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
#ifndef __mips__
    m_bTTS = FALSE;
#endif
    m_bottom = 240;
#ifdef NOAH_HOST_RESIZE
    m_picRect = QRect(0, 0, 320, 240);
    m_pLabel = 0;
    m_pPixmap = 0;
    m_pParam = 0;
    m_curObject = 0;
    m_bSelected = FALSE;
    m_bTTS = FALSE;
    if (!noah_qws_rootless())       /* a host window keeps its title */
#endif
    SetTitleVisible(FALSE);
    setBackgroundColor(QColor(Qt::white));
    m_picDir = QString(GetPicDir());
    setFixedSize(320, 240);

    m_pLabel = new QLabel(this);
    m_pLabel->setGeometry(0, 0, 320, 240);
    m_pLabel->setBackgroundColor(QColor(Qt::blue));
    m_pLabel->installEventFilter(this);

    QPixmap sound(Dict_qembed_findData("/pics/np1000/dict/dup_truevoice.png"));
    m_pBtnSound = new QPushButton(this);
    m_pBtnSound->hide();
    m_pBtnSound->setGeometry(160, 200, sound.width(), sound.height());
    m_pBtnSound->setPixmap(sound);
    connect(m_pBtnSound, SIGNAL(clicked()), this, SLOT(OnBtnSoundClick()));

    QPixmap gotoSub(Dict_qembed_findData("/pics/np1000/dict/dui_gotosub.png"));
    m_pBtnSwitch = new QPushButton(this);
    m_pBtnSwitch->hide();
    m_pBtnSwitch->setGeometry(160, 219, gotoSub.width(), gotoSub.height());
    m_pBtnSwitch->setPixmap(gotoSub);
    connect(m_pBtnSwitch, SIGNAL(clicked()), this, SLOT(OnBtnSwitchClick()));

    m_pParam = (PicParam *)malloc(sizeof(PicParam));
    memset(m_pParam, 0, sizeof(PicParam));
    memset(m_pParam->map, 0, sizeof(m_pParam->map));
    m_pParam->pixmap = 0;
    connect(&m_soundTimer, SIGNAL(timeout()), this, SLOT(PlaySoundByTimer()));
    clearWFlags(WStyle_Minimize);
    m_pSubPicWnd = 0;
    move(-1, -1);
    setCaption(tr("DiagramWord"));
#ifdef NOAH_HOST_RESIZE
    m_pPage = new NoahPage(this);
    m_pPage->add(m_pLabel, 0, 0, NoahPage::End, NoahPage::End);
    new QObject(this, "noah-qws-whole");    /* with a title it is taller than the screen */
    qt_vendor_reserved = TRUE;      /* the title's button goes back */
#endif
}

CShowPicWnd::~CShowPicWnd()
{
    if (m_pParam) {
        if (m_pParam->pixmap) {
            delete m_pParam->pixmap;
            m_pParam->pixmap = 0;
        }
        if (m_pParam) {
            free(m_pParam);
            m_pParam = 0;
        }
    }
#ifdef NOAH_HOST_RESIZE
    delete m_pPixmap;
    m_pPixmap = 0;
#endif
    if (m_pBtnSound) {
        delete m_pBtnSound;
        m_pBtnSound = 0;
    }
    if (m_pBtnSwitch) {
        delete m_pBtnSwitch;
        m_pBtnSwitch = 0;
    }
    if (m_pSubPicWnd) {
        delete m_pSubPicWnd;
        m_pSubPicWnd = 0;
    }
}

/* Vendor bugs: the engine's result is not checked (without a record the picture
   is empty), and m_pPixmap is never freed: each picture leaks one. */
void CShowPicWnd::show(INT32 classId, INT32 id)
{
    printf("===========CShowPicWnd::show==============\n");
    int len = PIC_DATA_SIZE;
    m_bottom = 240;
    m_bSelected = FALSE;
    unsigned char *data = (unsigned char *)malloc(len + 1);
    memset(data, 0, len + 1);
    printf("=====nType====nPicID======%d===%d========\n", classId, id);
    TJ_GetPicData(classId, id, (char *)data, &len);
    SetParam(data, len);
    free(data);
    m_pBtnSound->hide();
    m_pBtnSwitch->hide();
#ifdef NOAH_HOST_RESIZE
    ShowPic();
#else
    DrawSignArea();
    m_pPixmap = new QPixmap(*m_pParam->pixmap);
    m_pLabel->setPixmap(*m_pPixmap);
    showMaximized();
#endif
}

#ifndef NOAH_HOST_RESIZE            /* host builds: at the end */
/* Draws the objects' numbers into the picture. */
void CShowPicWnd::DrawSignArea()
{
    printf("===========CShowPicWnd::DrawSignArea==========\n");
    QPainter p(m_pParam->pixmap);
    QString text;
    p.setFont(QFont("Helvetica", 10));
    p.setPen(Qt::white);
    int num = m_pParam->num;
    m_objectNum = num;
    m_curObject = 0;
    for (int i = 0; i < num; i++) {
        int x = m_pParam->object[i].x;
        int y = m_pParam->object[i].y;
        if (x * y < PIC_COLS * PIC_ROWS) {
            text.sprintf("%x", i + 1);
            p.fillRect(x * 8, y * 8, 8, 10, QBrush(QColor(0, 128, 255)));
            p.drawText(x * 8, y * 8, 8, 10, AlignCenter, text);
        }
    }
    bitBlt(m_pLabel, 0, 0, m_pParam->pixmap);
}
#endif

/* A tap on an object shows it, a tap beside them removes the box. */
bool CShowPicWnd::eventFilter(QObject *, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease) {
        QMouseEvent *me = (QMouseEvent *)e;
#ifdef NOAH_HOST_RESIZE
        if (!m_picRect.contains(me->pos()))
            return FALSE;
        unsigned int col = (me->x() - m_picRect.x()) * 320 / m_picRect.width() / 8;
        unsigned int y = (me->y() - m_picRect.y()) * 240 / m_picRect.height();
#else
        unsigned int col = me->x() / 8;
        unsigned int y = me->y();
#endif
        unsigned int row = y / 8;
        if (col <= PIC_COLS && row <= PIC_ROWS) {
#ifdef NOAH_HOST_RESIZE
            if (me->y() > PicY(240) - 40)
#else
            if (y > 200)
#endif
                m_bottom = 40;
            else
                m_bottom = 240;
            unsigned int index = m_pParam->map[row][col];
            if (index != 0) {
                m_curObject = index;
                ShowExplainInfo();
            } else {
                m_pBtnSound->hide();
                m_pBtnSwitch->hide();
                m_bSelected = FALSE;
                qApp->processEvents();
                DrawSignArea();
            }
        }
    }
    return FALSE;
}

void CShowPicWnd::ShowExplainInfo()
{
    m_link = m_pParam->object[m_curObject - 1].link;
    if (m_link)
        m_pBtnSwitch->show();
    else
        m_pBtnSwitch->hide();
    m_pBtnSound->show();
    qApp->processEvents();
    m_bSelected = TRUE;
    ShowExplain(m_curObject);
}

/* Shows object index: its number in black and the box with both names; half a
   second later its sound. */
void CShowPicWnd::ShowExplain(int index)
{
    QPixmap pixmap(*m_pPixmap);
    QPainter p(&pixmap);
    QString text;
    QString unused;                 /* never used (vendor) */
    p.setFont(QFont("Helvetica", 10));
    p.setPen(Qt::white);
    int x = m_pParam->object[index - 1].x;
    int y = m_pParam->object[index - 1].y;
    text.sprintf("%x", index);
    p.fillRect(PicX(x * 8), PicY(y * 8), 8, 10, QBrush(QColor(0, 0, 0)));
    p.drawText(PicX(x * 8), PicY(y * 8), 8, 10, AlignCenter, text);
    p.setPen(QPen(Qt::blue, 2));
    p.setBrush(QBrush(Qt::white));
    p.drawRect(PicX(0), BoxBottom() - 40, 180, 38);
    p.setFont(QFont("Helvetica", 16));
    p.setPen(Qt::black);
    p.drawText(PicX(0), BoxBottom() - 40, 200, 20, AlignLeft, " " + QTextCodec::codecForName("gbk")->toUnicode(m_pParam->object[index - 1].name));
    p.drawText(PicX(0), BoxBottom() - 21, 200, 20, AlignLeft, " " + QTextCodec::codecForName("gbk")->toUnicode(m_pParam->object[index - 1].name2));
    moveButton();
    memset(m_name, 0, sizeof(m_name));
    strcpy(m_name, m_pParam->object[index - 1].name);
#ifdef NOAH_HOST_RESIZE
    p.end();
    m_pLabel->setPixmap(pixmap);    /* it stays when the window is redrawn */
#else
    bitBlt(m_pLabel, 0, 0, &pixmap);
#endif
    m_soundTimer.start(500, TRUE);
}

bool CShowPicWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
#ifndef NOAH_HOST_RESIZE            /* host windows: each click on one */
        m_pBtnSound->hide();
        m_pBtnSwitch->hide();
#endif
    } else if (e->type() == QEvent::WindowDeactivate) {
    } else if (e->type() == QEvent::ShowMaximized) {
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Left:
        case Key_Up:
            if (m_curObject > 1) {
                m_curObject--;
                ShowExplainInfo();
            }
            break;
        case Key_Right:
        case Key_Down:
            if (m_curObject < m_objectNum) {
                m_curObject++;
                ShowExplainInfo();
            }
            break;
        case Key_Enter:
        case Key_F5:
            if (m_bSelected)
                OnBtnSoundClick();
            break;
        }
    }
    return NMQWidget::event(e);
}

void CShowPicWnd::keyReleaseEvent(QKeyEvent *e)
{
    printf("=========%d==========\n", e->key());
    switch (e->key()) {
    case Key_Return:
        printf("=================Key_Return=================\n");
        break;
    case Key_Down:
        printf("=================Key_Down=================\n");
        break;
    case Key_Right:
        printf("=================Key_Right=================\n");
        break;
    case Key_Up:
        printf("=================Key_Up=================\n");
        break;
    case Key_Left:
        printf("=================Key_Left=================\n");
        break;
    case Key_Enter:
        printf("================Key_Enter=================\n");
        break;
    }
}

void CShowPicWnd::PlaySoundByTimer()
{
    m_soundLen = 0;
    m_soundOff = 0;
#ifdef NOAH_HOST_PORT
    if (m_curObject == 0)           /* another picture since */
        return;
#endif
    memcpy(&m_soundOff, &m_pParam->object[m_curObject - 1].soundOff, 4);
    memcpy(&m_soundLen, &m_pParam->object[m_curObject - 1].soundLen, 2);
    unsigned char *data = (unsigned char *)malloc(m_soundLen);
    memset(data, 0, m_soundLen);
    TJ_GetSoundData(m_soundOff, m_soundLen, (char *)data);
    if (!IsMp3OnIdle())
        StopMp3();
    PlayMP3_Buf(data, m_soundLen, 0, 9999, 0);
    free(data);
}

/* Reads a picture's record: 600 bytes with the map (two squares in a byte),
   the number of objects (1 byte), the objects (74 bytes each), the size of the
   picture (int) and the picture (PNG). Vendor bugs: with more than 15 objects
   the picture stays the one before (a null pointer the first time); the length
   is not used, so a damaged record is read beyond its end. */
#ifdef __mips__
void CShowPicWnd::SetParam(unsigned char *data, unsigned int)
#else
void CShowPicWnd::SetParam(unsigned char *data, unsigned int length)
#endif
{
    int num = 0;
    int size = 0;
    int pos = 0;
    unsigned char b;
    QPixmap pixmap;
    memset(m_pParam->map, 0, sizeof(m_pParam->map));
    for (int i = 0; i < PIC_ROWS; i++) {
        for (int j = 0; j != PIC_COLS; j++) {
            memcpy(&b, data + pos, 1);
            pos++;
            m_pParam->map[i][j] = (b & 0xf0) >> 4;
            j++;
            if (j > PIC_COLS)       /* never (vendor) */
                break;
            m_pParam->map[i][j] = b & 0x0f;
        }
    }
    unsigned char *p = data + 600;
    memcpy(&num, p, 1);
    m_pParam->num = num;
    if (num > PIC_OBJECTS) {
        printf("图片中物体数量不能大于15个！");
#ifndef __mips__
        m_pParam->num = 0;
        if (!m_pParam->pixmap)
            m_pParam->pixmap = new QPixmap;
#endif
        return;
    }
    p++;
    for (int i = 0; i < num; i++) {
        memcpy(&m_pParam->object[i].x, p, 1);
        memcpy(&m_pParam->object[i].y, p + 1, 1);
        memcpy(&m_pParam->object[i].link, p + 2, 4);
        memset(m_pParam->object[i].name, 0, 32);
        memcpy(m_pParam->object[i].name, p + 6, 31);
        memset(m_pParam->object[i].name2, 0, 32);
        memcpy(m_pParam->object[i].name2, p + 37, 31);
        memcpy(&m_pParam->object[i].soundOff, p + 68, 4);
        memcpy(&m_pParam->object[i].soundLen, p + 72, 2);
        p += 74;
    }
    memcpy(&size, data + 601 + num * 74, 4);
#ifndef __mips__
    if (605 + num * 74 > (int)length || size < 0 || size > (int)length - 605 - num * 74)
        size = 0;
#endif
    unsigned char *buf = (unsigned char *)malloc(size + 1);
    memset(buf, 0, size + 1);
    memcpy(buf, data + 605 + num * 74, size);
    pixmap.loadFromData(buf, size, 0, 0);
    if (m_pParam->pixmap) {
        delete m_pParam->pixmap;
        m_pParam->pixmap = 0;
    }
    m_pParam->pixmap = new QPixmap(pixmap);
    free(buf);
}

void CShowPicWnd::closeEvent(QCloseEvent *e)
{
    m_soundTimer.stop();
    close();
    StopMp3();
    stopTTS();
    QWidget::closeEvent(e);
}

void CShowPicWnd::OnBtnSoundClick()
{
    printf("===========CShowPicWnd::OnBtnSoundClick==============\n");
    stopTTS();
    m_soundTimer.start(1, TRUE);
}

/* Vendor bug: m_bTTS is never initialised, so whether TTS_PlayStop is called is
   chance (harmless). */
void CShowPicWnd::stopTTS()
{
    if (m_bTTS) {
        TTS_PlayStop();
        m_bTTS = FALSE;
    }
}

void CShowPicWnd::OnBtnSwitchClick()
{
    printf("===========CShowPicWnd::OnBtnSwitchClick==============\n");
    m_pBtnSound->hide();
    m_pBtnSwitch->hide();
    m_bottom = 240;
#ifdef NOAH_HOST_RESIZE
    m_bSelected = FALSE;
    m_pLabel->setPixmap(*m_pPixmap);
#endif
    if (!m_pSubPicWnd)
        m_pSubPicWnd = new CShowSubPicWnd(this, "WordDetail", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pSubPicWnd->show(m_link);
    m_pSubPicWnd->raise();
}

void CShowPicWnd::close()
{
    printf("===========CShowPicWnd::close=============\n");
    QWidget::close();
}

void CShowPicWnd::moveButton()
{
    m_pBtnSound->move(PicX(0) + 160, BoxBottom() - 40);
    m_pBtnSwitch->move(PicX(0) + 160, BoxBottom() - 21);
}

/* Unused (vendor). */
void CShowPicWnd::procSound(char *)
{
}

#ifdef NOAH_HOST_RESIZE
/* The picture at the window's size with the objects' numbers. */
void CShowPicWnd::DrawSignArea()
{
    QSize size = m_pLabel->size();
    int w = size.width(), h = w * 3 / 4;
    if (h > size.height()) {
        h = size.height();
        w = h * 4 / 3;
    }
    m_picRect = QRect((size.width() - w) / 2, (size.height() - h) / 2, w, h);
    if (!m_pPixmap)
        m_pPixmap = new QPixmap;
    m_pPixmap->resize(size);
    m_pPixmap->fill(Qt::white);
    m_objectNum = m_pParam->num;
    QPainter p(m_pPixmap);
    if (m_pParam->pixmap && !m_pParam->pixmap->isNull()) {
        if (w == 320 && h == 240) {
            p.drawPixmap(m_picRect.topLeft(), *m_pParam->pixmap);
        } else {
            QImage image = m_pParam->pixmap->convertToImage().convertDepth(32);
            QPixmap scaled;
            scaled.convertFromImage(image.smoothScale(w, h));
            p.drawPixmap(m_picRect.topLeft(), scaled);
        }
    }
    QString text;
    p.setFont(QFont("Helvetica", 10));
    p.setPen(Qt::white);
    for (int i = 0; i < m_pParam->num; i++) {
        int x = m_pParam->object[i].x;
        int y = m_pParam->object[i].y;
        if (x * y < PIC_COLS * PIC_ROWS) {
            text.sprintf("%x", i + 1);
            p.fillRect(PicX(x * 8), PicY(y * 8), 8, 10, QBrush(QColor(0, 128, 255)));
            p.drawText(PicX(x * 8), PicY(y * 8), 8, 10, AlignCenter, text);
        }
    }
    p.end();
    m_pLabel->setPixmap(*m_pPixmap);
}

void CShowPicWnd::ShowPic()
{
    m_curObject = 0;
    m_bSelected = FALSE;
    m_bottom = 240;
    m_soundTimer.stop();
    if (parentWidget())
        m_pPage->openFrom(noahPageOf(parentWidget()));
    DrawSignArea();
    if (noah_qws_rootless())
        QWidget::show();
    else
        showMaximized();
}

/* The picture follows the size, and the box if one is shown (without its
   sound). */
void CShowPicWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_pLabel || !m_pParam || !m_pPixmap || m_pLabel->size() == m_pPixmap->size())
        return;
    DrawSignArea();
    if (m_bSelected && m_curObject) {
        const bool sound = m_soundTimer.isActive();
        ShowExplain(m_curObject);
        if (!sound)
            m_soundTimer.stop();
    }
}
#endif

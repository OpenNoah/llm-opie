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
    DrawSignArea();
    m_pPixmap = new QPixmap(*m_pParam->pixmap);
    m_pLabel->setPixmap(*m_pPixmap);
    showMaximized();
}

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

/* A tap on an object shows it, a tap beside them removes the box. */
bool CShowPicWnd::eventFilter(QObject *, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease) {
        QMouseEvent *me = (QMouseEvent *)e;
        unsigned int col = me->x() / 8;
        unsigned int y = me->y();
        unsigned int row = y / 8;
        if (col <= PIC_COLS && row <= PIC_ROWS) {
            if (y > 200)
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
    p.fillRect(x * 8, y * 8, 8, 10, QBrush(QColor(0, 0, 0)));
    p.drawText(x * 8, y * 8, 8, 10, AlignCenter, text);
    p.setPen(QPen(Qt::blue, 2));
    p.setBrush(QBrush(Qt::white));
    p.drawRect(0, m_bottom - 40, 180, 38);
    p.setFont(QFont("Helvetica", 16));
    p.setPen(Qt::black);
    p.drawText(0, m_bottom - 40, 200, 20, AlignLeft, " " + QTextCodec::codecForName("gbk")->toUnicode(m_pParam->object[index - 1].name));
    p.drawText(0, m_bottom - 21, 200, 20, AlignLeft, " " + QTextCodec::codecForName("gbk")->toUnicode(m_pParam->object[index - 1].name2));
    moveButton();
    memset(m_name, 0, sizeof(m_name));
    strcpy(m_name, m_pParam->object[index - 1].name);
    bitBlt(m_pLabel, 0, 0, &pixmap);
    m_soundTimer.start(500, TRUE);
}

bool CShowPicWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        m_pBtnSound->hide();
        m_pBtnSwitch->hide();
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
    m_pBtnSound->move(160, m_bottom - 40);
    m_pBtnSwitch->move(160, m_bottom - 21);
}

/* Unused (vendor). */
void CShowPicWnd::procSound(char *)
{
}

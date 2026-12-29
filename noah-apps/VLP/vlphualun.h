#ifndef VLPHUALUN_H
#define VLPHUALUN_H

/* vlpHuaLun: 滑轮器件设置, the settings of a VLPPulleyGroup: a page for the fixed
 * pulley, one for the movable one and one for the group, where the rope is laid
 * by hand. 608 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"
#include "vlppulleygroup.h"
#include <qlabel.h>
#include <qpixmap.h>

class QTabWidget;
class QVBox;
class QFrame;
class QCheckBox;
class QPushButton;
class VLLineEdit;

class VLPGroupPrivate;

class vlpHuaLun : public NK2Dialog
{
    Q_OBJECT
public:
    vlpHuaLun(VLPPulleyGroup* group, QWidget* parent = 0, const char* name = 0);
    ~vlpHuaLun();

    void createDialogA(QWidget* page);
    void createDialogB(QWidget* page);
    void createDialogC(QWidget* page);
    void setData();
    void saveData();
    void guaZhongWu();
    void drawZhongWuPic();
    void drawZhongWuPicZu();
    void drawLines(QPainter& p);
    void drawLineDots(QPainter& p);

public slots:
    void btnClickOk_Ding();
    void btnClickOk_Dong();
    void btnClickOk_Zu();
    void choiceZhongWu_Ding();
    void choiceZhongWu_Dong();
    void choiceZhongWu_Zu();
    void clearZhongWu_Ding();
    void clearZhongWu_Dong();
    void clearZhongWu_Zu();
    void choiceDongHuaLun();
    void choiceDingHuaLun();
    void tabChanged();
    void picZuMousePressed(const QPoint& pnt);
    void resetRopeDots();

private:
    int  ropeDotsNum();
    long isRopeDotFree(int dot);
    int  nextRopeDot();

    QTabWidget*  m_pTab;           /* +236 */
    QVBox*       m_pBox[3];        /* +240 */
    QFrame*      m_pPage[3];       /* +252 */
    int          m_iH;             /* +264 of a row */
    int          m_iW;             /* +268 of a character */
    int          m_iButtonH;       /* +272 */
    int          m_iButtonW;       /* +276 */
    int          m_iPictureW;      /* +280 */
    QColor       m_colorBg;        /* +284 */
    QColor       m_colorLine;      /* +292 */
    QLabel*      m_pFrameDing;     /* +300 the pictures' frames */
    QLabel*      m_pFrameDong;     /* +304 */
    QLabel*      m_pFrameZu;       /* +308 */
    QLabel*      m_pPictureDing;   /* +312 */
    QPushButton* m_pHeavyDing;     /* +316 */
    QPushButton* m_pClearDing;     /* +320 */
    VLLineEdit*  m_pEfficiencyDing; /* +324 */
    QCheckBox*   m_pShowPullDing;  /* +328 */
    QPushButton* m_pOkDing;        /* +332 */
    QPushButton* m_pCancelDing;    /* +336 */
    QLabel*      m_pPictureDong;   /* +340 */
    QPushButton* m_pHeavyDong;     /* +344 */
    QPushButton* m_pClearDong;     /* +348 */
    VLLineEdit*  m_pEfficiencyDong; /* +352 */
    QCheckBox*   m_pShowPullDong;  /* +356 */
    QPushButton* m_pOkDong;        /* +360 */
    QPushButton* m_pCancelDong;    /* +364 */
    VLPGroupPrivate* m_pPictureZu; /* +368 */
    QPushButton* m_pHeavyZu;       /* +372 */
    QPushButton* m_pClearZu;       /* +376 */
    QPushButton* m_pChoiceDing;    /* +380 */
    QPushButton* m_pChoiceDong;    /* +384 */
    QPushButton* m_pReset;         /* +388 */
    VLLineEdit*  m_pEfficiencyZu;  /* +392 */
    QCheckBox*   m_pShowPullZu;    /* +396 */
    QPushButton* m_pOkZu;          /* +400 */
    QPushButton* m_pCancelZu;      /* +404 */
    VLPPulleyGroup* m_pGroup;      /* +408 */
    QPoint       m_pntDing;        /* +412 the blocks in the group's picture */
    QPoint       m_pntDong;        /* +420 */
    PULLEY_GROUP_TYPE m_type;      /* +428 the page */
    PULLEY_HEAVY_TYPE m_heavy;     /* +432 */
    double       m_dbEfficiency;   /* +440 */
    long         m_bShowPull;      /* +448 */
    int          m_iDingNum;       /* +452 */
    int          m_iDongNum;       /* +456 */
    GROUP_ROPE_DOT_TYPE* m_pDots;  /* +460 VLPPulleyGroup::ROPE_DOTS of them */
    QPixmap      m_pixDing;        /* +464 */
    QPixmap      m_pixDing1;       /* +480 */
    QPixmap      m_pixDing2;       /* +496 */
    QPixmap      m_pixDong;        /* +512 */
    QPixmap      m_pixDong1;       /* +528 */
    QPixmap      m_pixDong2;       /* +544 */
    QPixmap      m_pixWoodBox;     /* +560 */
    QPixmap      m_pixIronBox;     /* +576 */
    QPixmap      m_pixWaterBarrel; /* +592 */
};

/* The group's picture; it tells where it is clicked. 232 bytes. */
class VLPGroupPrivate : public QLabel
{
    Q_OBJECT
public:
    VLPGroupPrivate(QWidget* parent);
    VLPGroupPrivate(const QString& text, QWidget* parent);     /* nobody calls it */
    ~VLPGroupPrivate();

    vlpHuaLun* m_pDialog;       /* +228 */

signals:
    void mousePressed(const QPoint& pnt);

protected:
    void mousePressEvent(QMouseEvent* e);
};

#endif /* VLPHUALUN_H */

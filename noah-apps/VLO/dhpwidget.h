#ifndef DHPWIDGET_H
#define DHPWIDGET_H

/* DHPWidget: the animation property tabs inside VLODongHuaPro (vendor
 * TU 0x5107B0..0x51DE20, moc unit 0x560570..). Tabs 按钮属性 / 移动动画 /
 * 转动动画 / 同时动画 (tab_Item_DongHua). For a new button (m_utensil 0)
 * savedata keeps the values in the m_str / m_i / m_d members for the
 * caller; for an existing VLOAnimationButton it writes them to the
 * button.
 *
 * Object layout (416 B; QWidget ends at +156):
 *   +156 int          m_iFontW        YI_FONT_WIDTH
 *   +160 int          m_iRowH         YI_FONT_HEIGHT + 3
 *   +164 int          m_iMoveSpeed    slider start value (4)
 *   +168 int          m_iRotateSpeed  set to 4, never read
 *   +172 QTabWidget*  m_tabWidget
 *   +176 QVBox*       m_vbox[4]
 *   +192 QFrame*      m_frame[4]
 *   +208 QPushButton* m_btnOk, +212 m_btnCancel
 *   +216 QPushButton* m_btnReselect[3]   move, rotate, together
 *   +228 QLabel*      m_lbl[16]   X1 X2 Y1 Y2 文字 | 器件 部分 沿着 方式 速度 |
 *                                 器件 方式 开始角 终止角 速度 | together prompt
 *   +292 VLLineEdit*  m_editX[2], +300 m_editY[2]
 *   +308 VLLineEdit*  m_editAngle[2]  start, end
 *   +316 QLineEdit*   m_editWenZi, +320 m_editMove, +324 m_editMovePart,
 *                     +328 m_editAlong, +332 m_editRotate, +336 m_editTS
 *   +340 QComboBox*   m_cbMoveWay, +344 m_cbRotateWay
 *   +348 QSlider*     m_sliderMove, +352 m_sliderRotate
 *   +356 VLOUtensil*  m_utensil       0 when creating a new button
 *   +360 QString      m_strWenZi, +364 m_strMove, +368 m_strMovePart,
 *                     +372 m_strAlong
 *   +376 int          m_iWaytoMove, +380 m_iSpeedMove
 *   +384 QString      m_strRotate
 *   +388 int          m_iWaytoRotate
 *   +392 double       m_dStartAngle, +400 m_dEndAngle
 *   +408 int          m_iSpeedRotate
 *   +412 QString      m_strTS */

#include <qwidget.h>
#include <qstring.h>
#include "nk2pub.h"

class QLabel;
class QLineEdit;
class QComboBox;
class QSlider;
class QTabWidget;
class QVBox;
class QFrame;
class QPushButton;
class VLLineEdit;
class VLOUtensil;

extern const char* tab_Item_DongHua[4];
extern const char* combobox_Item_YiDongDongHua[3];
extern int g_tabIndex;   /* the DHPWidget tab last switched to */

class DHPWidget : public QWidget
{
    Q_OBJECT
public:
    int getWaytoMove();
    int getSpeedMove();
    int getWaytoRotate();
    double getStartAngle();
    double getEndAngle();
    int getSpeedRotate();
    void setMovePartQiJian(QString& s);
    QString getWenZiText();
    void init();
    int getTabIndex();
    void loadDHProperty();
    void createTongShiDongHua(QWidget* parent);
    void createZhuanDongDongHua(QWidget* parent);
    void createYiDongDongHua(QWidget* parent);
    void setRotateQiJian(QString& s);
    void setAlongQiJian(QString& s);
    void setMoveQiJian(QString& s);
    void setPoint(QPoint pt);
    QString getTSText();
    QString getRotateQiJian();
    QString getAlongQiJian();
    QString getMovePartQiJian();
    QString getMoveQiJian();
    void setTSText(QString& s);
    ~DHPWidget();
    bool savedata();
    void createAnNiuShuXing(QWidget* parent);
    void createWidget();
    DHPWidget(VLOUtensil* u, QWidget* parent = 0, const char* name = 0);

public slots:
    /* moc order; defined in the vendor order below */
    void btnClickOk();
    void clearLineEdit0();
    void clearLineEdit1();
    void clearLineEdit2();
    void recordIndex(QWidget* w);

signals:
    void createButton();
    void closeWidget();
    void adjustPro();

public:
    int          m_iFontW;          /* +156 */
    int          m_iRowH;           /* +160 */
    int          m_iMoveSpeed;      /* +164 */
    int          m_iRotateSpeed;    /* +168 */
    QTabWidget*  m_tabWidget;       /* +172 */
    QVBox*       m_vbox[4];         /* +176 */
    QFrame*      m_frame[4];        /* +192 */
    QPushButton* m_btnOk;           /* +208 */
    QPushButton* m_btnCancel;       /* +212 */
    QPushButton* m_btnReselect[3];  /* +216 */
    QLabel*      m_lbl[16];         /* +228 */
    VLLineEdit*  m_editX[2];        /* +292 */
    VLLineEdit*  m_editY[2];        /* +300 */
    VLLineEdit*  m_editAngle[2];    /* +308 */
    QLineEdit*   m_editWenZi;       /* +316 */
    QLineEdit*   m_editMove;        /* +320 */
    QLineEdit*   m_editMovePart;    /* +324 */
    QLineEdit*   m_editAlong;       /* +328 */
    QLineEdit*   m_editRotate;      /* +332 */
    QLineEdit*   m_editTS;          /* +336 */
    QComboBox*   m_cbMoveWay;       /* +340 */
    QComboBox*   m_cbRotateWay;     /* +344 */
    QSlider*     m_sliderMove;      /* +348 */
    QSlider*     m_sliderRotate;    /* +352 */
    VLOUtensil*  m_utensil;         /* +356 */
    QString      m_strWenZi;        /* +360 */
    QString      m_strMove;         /* +364 */
    QString      m_strMovePart;     /* +368 */
    QString      m_strAlong;        /* +372 */
    int          m_iWaytoMove;      /* +376 */
    int          m_iSpeedMove;      /* +380 */
    QString      m_strRotate;       /* +384 */
    int          m_iWaytoRotate;    /* +388 */
    double       m_dStartAngle;     /* +392 */
    double       m_dEndAngle;       /* +400 */
    int          m_iSpeedRotate;    /* +408 */
    QString      m_strTS;           /* +412 */
};

#endif /* DHPWIDGET_H */

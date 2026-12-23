#ifndef VLOPROPDIALOG_H
#define VLOPROPDIALOG_H

/* vloPropDialog: the 属性 (properties) dialog of one utensil (vendor TU
 * 0x4F6240..0x5089D0, moc unit 0x55EA38..). The rows shown depend on the
 * utensil type (m_iType); the animation button (UT_BUTTON) gets a tab
 * widget instead (createDongHua). The members are pointers that stay 0
 * when a row is not built; loadData/saveData test them.
 *
 * Object layout (652 B; NK2Dialog ends at +236). Several pointers are
 * reused with different meanings by the animation-button tabs (noted
 * per member):
 *   +236 int            m_iType
 *   +240 QLabel*        m_lblPt[6]       X1 Y1 X2 Y2 X3 Y3 (button: X1 X2 Y1 Y2 文字 器件)
 *   +264 QLabel*        m_lblR           (button: 部分)
 *   +268 QLabel*        m_lblText        (button: 沿着)
 *   +272 QLabel*        m_lblColor       (button: 方式)
 *   +276 QLabel*        m_lblZheSheLv    (button: 速度)
 *   +280 QLabel*        m_lblJiaoDu      (button: rotate 器件)
 *   +284 QLabel*        m_lblFrom        (button: rotate 方式)
 *   +288 QLabel*        m_lblTo          (button: 开始角)
 *   +292 QLabel*        m_lblJiaoDuB     (button: 终止角)
 *   +296 QLabel*        m_lblJiaoJu      (button: rotate 速度)
 *   +300 QLabel*        m_lblBeiShu      (button: 同时 prompt)
 *   +304..+336 QLabel*  m_lblHouDu .. m_lblLength
 *   +340 void*          m_unused[7]      never touched
 *   +368 VLLineEdit*    m_editX[8]       only [0..3] are zeroed
 *   +400 VLLineEdit*    m_editY[8]
 *   +432..+484          the other line edits (see the members)
 *   +488 QCheckBox*     m_chk[4]
 *   +504..+528 QLineEdit* text edits
 *   +532 vlColorLabel*  m_colorLabel
 *   +536 QMultiLineEdit* m_mleText, +540 m_mleAngle
 *   +544 QGroupBox*     m_gbText, +548 m_gbAngle
 *   +552 QComboBox*     m_cbXianXing, +556 m_cbMoveWay, +560 m_cbRotateWay
 *   +564 QTabWidget*    m_tabWidget
 *   +568 QVBox*         m_vbox[4]
 *   +584 QFrame*        m_frame[4]
 *   +600 QPushButton*   m_btnOk, +604 m_btnCancel, +608..+616 reselect buttons
 *   +620 QSlider*       m_sliderMove, +624 m_sliderRotate
 *   +628 VLOUtensil*    m_pUtensil
 *   +632 bool           m_bAngleChanged, +633 m_bLenChanged
 *   +636 int            m_iFontH         YI_FONT_HEIGHT + 3
 *   +640 int            m_iFontW         YI_FONT_WIDTH
 *   +644 int            m_iMoveSpeed     (newValue_y)
 *   +648 int            m_iRotateSpeed   (newValue_z) */

#include "nk2dialog.h"
#include <qstring.h>

class QLabel;
class QLineEdit;
class QCheckBox;
class QComboBox;
class QGroupBox;
class QMultiLineEdit;
class QTabWidget;
class QVBox;
class QFrame;
class QPushButton;
class QSlider;
class QCloseEvent;
class VLLineEdit;
class vlColorLabel;
class VLOUtensil;

/* Row texts (exported .data tables). */
extern int         y_b;
extern const char* checkBoxItem_DianGuangYuan[4];
extern const char* checkBoxItem_WuTi[1];
extern const char* comboboxItem_XianXing[2];
extern const char* tabItem_DongHua[4];
extern const char* comboboxItem_YiDongDongHua[3];

class vloPropDialog : public NK2Dialog
{
    Q_OBJECT
public:
    vloPropDialog(VLOUtensil* utensil, QWidget* parent = 0, const char* name = 0);
    ~vloPropDialog();

    static bool IsNumeric(QString& s);
    QString lineText();                 /* uncalled */
    void    vloSetCaption();
    void    drawRadii();
    void    drawOpintC();
    void    drawOpintB();
    void    drawOpintA();
    void    drawColor();
    void    drawZheSheLv();
    void    drawJiaoDuA();
    void    drawJiaoDuB();
    void    drawJiaoJu();
    void    drawZheSheLvBeiShu();
    void    drawOther();
    void    createTongShiDongHua(QWidget* parent);
    void    createZhuanDongDongHua(QWidget* parent);
    void    createYiDongDongHua(QWidget* parent);
    void    loadDHProperty();
    void    loadData();
    bool    saveData();
    void    createAnNiuShuXing(QWidget* parent);
    void    createDongHua();

public slots:
    void    btnClickOk();
    void    newValue_y(int v);
    void    newValue_z(int v);
    void    changeCheckNum();
    void    closeDialog();
    void    judgeJJChange(const QString& s);
    void    judgePDChange(const QString& s);

signals:
    void    showRealPic();
    void    hideRealPic();

protected:
    void    closeEvent(QCloseEvent* e);

public:
    int             m_iType;            /* +236 */
    QLabel*         m_lblPt[6];         /* +240 */
    QLabel*         m_lblR;             /* +264 */
    QLabel*         m_lblText;          /* +268 */
    QLabel*         m_lblColor;         /* +272 */
    QLabel*         m_lblZheSheLv;      /* +276 */
    QLabel*         m_lblJiaoDu;        /* +280 */
    QLabel*         m_lblFrom;          /* +284 */
    QLabel*         m_lblTo;            /* +288 */
    QLabel*         m_lblJiaoDuB;       /* +292 */
    QLabel*         m_lblJiaoJu;        /* +296 */
    QLabel*         m_lblBeiShu;        /* +300 */
    QLabel*         m_lblHouDu;         /* +304 */
    QLabel*         m_lblBiaoQian;      /* +308 */
    QLabel*         m_lblLightNum;      /* +312 */
    QLabel*         m_lblLightAngle;    /* +316 */
    QLabel*         m_lblPianCha;       /* +320 */
    QLabel*         m_lblBeamNum;       /* +324 */
    QLabel*         m_lblBeamGap;       /* +328 */
    QLabel*         m_lblXianXing;      /* +332 */
    QLabel*         m_lblLength;        /* +336 */
    void*           m_unused[7];        /* +340 */
    VLLineEdit*     m_editX[8];         /* +368 */
    VLLineEdit*     m_editY[8];         /* +400 */
    VLLineEdit*     m_editR;            /* +432 */
    VLLineEdit*     m_editZheSheLv;     /* +436 */
    VLLineEdit*     m_editBeiShu;       /* +440 */
    VLLineEdit*     m_editFrom;         /* +444 */
    VLLineEdit*     m_editTo;           /* +448 */
    VLLineEdit*     m_editJiaoDuB;      /* +452 */
    VLLineEdit*     m_editJiaoJu;       /* +456 */
    VLLineEdit*     m_editHouDu;        /* +460 */
    VLLineEdit*     m_editLightNum;     /* +464 */
    VLLineEdit*     m_editPianCha;      /* +468 */
    VLLineEdit*     m_editBeamGap;      /* +472 */
    VLLineEdit*     m_editLength;       /* +476 */
    VLLineEdit*     m_editStartAngle;   /* +480 */
    VLLineEdit*     m_editEndAngle;     /* +484 */
    QCheckBox*      m_chk[4];           /* +488 */
    QLineEdit*      m_editBiaoQian;     /* +504 */
    QLineEdit*      m_editLineText;     /* +508 */
    QLineEdit*      m_editMoveQiJian;   /* +512 */
    QLineEdit*      m_editAlongQiJian;  /* +516 */
    QLineEdit*      m_editPartMoveQiJian; /* +520 */
    QLineEdit*      m_editRotateQiJian; /* +524 */
    QLineEdit*      m_editTSButton;     /* +528 */
    vlColorLabel*   m_colorLabel;       /* +532 */
    QMultiLineEdit* m_mleText;          /* +536 */
    QMultiLineEdit* m_mleAngle;         /* +540 */
    QGroupBox*      m_gbText;           /* +544 */
    QGroupBox*      m_gbAngle;          /* +548 */
    QComboBox*      m_cbXianXing;       /* +552 */
    QComboBox*      m_cbMoveWay;        /* +556 */
    QComboBox*      m_cbRotateWay;      /* +560 */
    QTabWidget*     m_tabWidget;        /* +564 */
    QVBox*          m_vbox[4];          /* +568 */
    QFrame*         m_frame[4];         /* +584 */
    QPushButton*    m_btnOk;            /* +600 */
    QPushButton*    m_btnCancel;        /* +604 */
    QPushButton*    m_btnMoveReselect;  /* +608 */
    QPushButton*    m_btnRotateReselect; /* +612 */
    QPushButton*    m_btnTSReselect;    /* +616 */
    QSlider*        m_sliderMove;       /* +620 */
    QSlider*        m_sliderRotate;     /* +624 */
    VLOUtensil*     m_pUtensil;         /* +628 */
    bool            m_bAngleChanged;    /* +632 */
    bool            m_bLenChanged;      /* +633 */
    int             m_iFontH;           /* +636 */
    int             m_iFontW;           /* +640 */
    int             m_iMoveSpeed;       /* +644 */
    int             m_iRotateSpeed;     /* +648 */
};

#endif /* VLOPROPDIALOG_H */

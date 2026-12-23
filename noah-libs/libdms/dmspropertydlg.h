#ifndef DMSPROPERTYDLG_H
#define DMSPROPERTYDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "presslabel.h"
#include "nmqdialog.h"
#include <qframe.h>
#include <qlistbox.h>
#include <qmap.h>
#include <qstring.h>
#include <qvaluelist.h>

class DMSCircleGuganFrm;
class DMSCtrlButton;
class DMSGuganFrm;
class DMSPropertyFuncDlg;
class DMSPropertyLabelDlg;
class DMSPropertyLineDlg;
class DMSPropertyPicDlg;
class DMSPropertyPointDlg;
class DMSPropertyPolygonDlg;
class DMSPropertySectorDlg;
class DMSPropertyTextDlg;
class DMSPropertyVectorDlg;
class DmsSkinButton;
class QCanvasItem;
class QCanvasItemList;
class QCheckBox;
class QComboBox;
class QGroupBox;
class QLabel;
class QPushButton;
class QWidget;
class QWidgetStack;

class DMSPropertyAngleDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyAngleDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                        const char *name = 0);
    virtual ~DMSPropertyAngleDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QLabel *                m_196;
    PressLabel *            m_200;
    int                     m_204;    // not seen in use
    int                     m_208;    // not seen in use
    QLabel *                m_212;
    QComboBox *             m_216;
};

class DMSPropertyArcDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyArcDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                      const char *name = 0);
    virtual ~DMSPropertyArcDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    QLabel *                m_200;
    PressLabel *            m_204;
    QLabel *                m_208;
    QComboBox *             m_212;
    QLabel *                m_216;
    QComboBox *             m_220;
};

class DMSPropertyAreaDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyAreaDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                       const char *name = 0);
    virtual ~DMSPropertyAreaDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    int                     m_192[3];    // not seen in use
    QLabel *                m_204;
    PressLabel *            m_208;
    QLabel *                m_212;
    QComboBox *             m_216;
    QLabel *                m_220;
    QComboBox *             m_224;
};

class DMSPropertyButtonDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyButtonDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                         const char *name = 0);
    virtual ~DMSPropertyButtonDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int, int);

private slots:
    void setObjShowClicked();
    void setSpeed(int);
    void setDirect(int);
    void relabelClicked();

public:
    QCheckBox *             m_188;
    QLabel *                m_192;
    PressLineEdit *         m_196;
    QLabel *                m_200;
    QLabel *                m_204;
    QLabel *                m_208;
    QComboBox *             m_212;
    QLabel *                m_216;
    QComboBox *             m_220;
    DMSCtrlButton *         m_224;
};

class DMSPropertyCircleDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyCircleDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                         const char *name = 0);
    virtual ~DMSPropertyCircleDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    QCheckBox *             m_200;
    int                     m_204;    // not seen in use
    int                     m_208;    // not seen in use
    QLabel *                m_212;
    PressLabel *            m_216;
    QLabel *                m_220;
    PressLabel *            m_224;
    QLabel *                m_228;
    QComboBox *             m_232;
    QLabel *                m_236;
    QComboBox *             m_240;
    QLabel *                m_244;
    QComboBox *             m_248;
    QLabel *                m_252;
    QComboBox *             m_256;
    QGroupBox *             m_260;
};

class DMSPropertyConicDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyConicDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                        const char *name = 0);
    virtual ~DMSPropertyConicDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

private slots:
    void testFuncClicked() { emit signalLineeditClick(m_228); }

signals:
    void signalLineeditClick(QLabel *);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    int                     m_200;    // not seen in use
    QLabel *                m_204;
    PressLabel *            m_208;
    QLabel *                m_212;
    QComboBox *             m_216;
    QLabel *                m_220;
    QComboBox *             m_224;
    PressLabel *            m_228;
    PressLineEdit *         m_232;
};

class DMSListBox : public QListBox
{
    Q_OBJECT
public:
    QMap<QString, int>      m_196;
};

class DMSPropertyDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSPropertyDlg(QCanvasItemList, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSPropertyDlg();
    void initUI(QCanvasItemList);
    int ReplaceName(QString, QString);
    void SetAttrName(QValueListIterator<QCanvasItem*>, int, QString);
    void InsertItemObj(int, int, bool);
    QValueListIterator<QCanvasItem*> GetListAttr(int);
    QValueListIterator<QCanvasItem*> FindItemObj(int *, int, int);
    int GetAttrValue(QValueListIterator<QCanvasItem*>);
    QString GetPAttrValue(QValueListIterator<QCanvasItem*>);
    QString GetAttrName(QValueListIterator<QCanvasItem*>, int);
    bool NameResult(int);
    bool GuganChange();

public slots:
    void enterBtnClicked();
    void PlaceBtnClicked();
    void enterObjectselected(int);
    void SetConicExpClicked(QLabel *);
    void SetColorClicked(QLabel *);
    void SetFillColorClicked(QLabel *);
    void SetObjectNameClicked();
    void SetObjchkClicked();
    void SetTitleClicked(bool);
    void SetTraceClicked();
    void SetTracePointClicked(int);
    void SetTraceFillClicked();
    void SetMoveClicked();
    void SetHideCValueClicked();
    void SetLineWideClicked(int);
    void SetLineTypeClicked(int);
    void SetFunctionClicked(int);
    void SetStartPlaceClicked(int);
    void SetRoomClicked(double, double, double, double, int, int);
    void SetDotSizeClicked(int);
    void SetLengthClicked();
    void RenameObjectClicked();
    void SetFillTypeClicked(int);
    void SetAngleFuncClicked(int);
    void SetShowCircleCentreClicked();
    void XietiBtnClicked();
    void BoldBtnClicked();
    void SetFuncClicked(QLabel *);
    void FillModeClicked(int);
    void LineAraeFill(int);

public:
    int                     m_212;
    int                     m_216;
    QGroupBox *             m_220;
    QGroupBox *             m_224;
    QListBox *              m_228;
    DmsSkinButton *         m_232;
    DmsSkinButton *         m_236;
    QPushButton *           m_240;
    QWidgetStack *          m_244;
    DMSPropertyPointDlg *   m_248;
    DMSPropertyLineDlg *    m_252;
    DMSPropertyCircleDlg *  m_256;
    DMSPropertyArcDlg *     m_260;
    DMSPropertySectorDlg *  m_264;
    DMSPropertyConicDlg *   m_268;
    DMSPropertyPolygonDlg * m_272;
    DMSPropertyAngleDlg *   m_276;
    DMSPropertyTextDlg *    m_280;
    DMSPropertyPicDlg *     m_284;
    DMSPropertyAreaDlg *    m_288;
    DMSPropertyFuncDlg *    m_292;
    DMSGuganFrm *           m_296;
    DMSPropertyVectorDlg *  m_300;
    DMSPropertyVectorDlg *  m_304;
    DMSCircleGuganFrm *     m_308;
    DMSPropertyLabelDlg *   m_312;
    DMSPropertyLabelDlg *   m_316;
    DMSPropertyFuncDlg *    m_320;
    DMSPropertyFuncDlg *    m_324;
    DMSPropertyFuncDlg *    m_328;
    DMSPropertyVectorDlg *  m_332;
    DMSPropertyFuncDlg *    m_336;
    DMSPropertyFuncDlg *    m_340;
    DMSPropertyFuncDlg *    m_344;
    DMSPropertyFuncDlg *    m_348;
    DMSPropertyFuncDlg *    m_352;
    DMSPropertyButtonDlg *  m_356;
    int                     m_360;
    bool                    m_364;
    int                     m_368;
    int                     m_372;
    bool                    m_376;
    bool                    m_377;
    int                     m_380;
    int                     m_384;
    bool                    m_388;
    bool                    m_389;
    bool                    m_390;
    bool                    m_391;
    bool                    m_392;
    bool                    m_393;
    bool                    m_394;
    bool                    m_395;
    bool                    m_396;
    bool                    m_397;
    bool                    m_398;
    bool                    m_399;
    bool                    m_400;
    bool                    m_401;
    bool                    m_402;
    bool                    m_403;
    bool                    m_404;
    bool                    m_405;
    bool                    m_406;
    bool                    m_407;
    bool                    m_408;    // not seen in use
    bool                    m_409;
    bool                    m_410;
    bool                    m_411;
    bool                    m_412;
    bool                    m_413;
    bool                    m_414;    // not seen in use
    bool                    m_415;
    bool                    m_416[3];    // not seen in use
    bool                    m_419;
    int                     m_420;
};

class DMSPropertyFuncDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyFuncDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                       const char *name = 0);
    virtual ~DMSPropertyFuncDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int, int);

private slots:
    void testFuncClicked() { emit signalLineeditClick(m_200); }

signals:
    void signalLineeditClick(QLabel *);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    PressLabel *            m_200;
    PressLineEdit *         m_204;
    QLabel *                m_208;
    PressLabel *            m_212;
    QLabel *                m_216;
    QComboBox *             m_220;
    QLabel *                m_224;
    QComboBox *             m_228;
};

class DMSPropertyLabelDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyLabelDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                        const char *name = 0);
    virtual ~DMSPropertyLabelDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
};

class DMSPropertyLineDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyLineDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                       const char *name = 0);
    virtual ~DMSPropertyLineDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    QLabel *                m_200;
    PressLabel *            m_204;
    QLabel *                m_208;
    QComboBox *             m_212;
    QLabel *                m_216;
    QComboBox *             m_220;
    QLabel *                m_224;
    QComboBox *             m_228;
    QLabel *                m_232;
    QComboBox *             m_236;
};

class DMSPropertyPicDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyPicDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                      const char *name = 0);
    virtual ~DMSPropertyPicDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    int                     m_196;    // not seen in use
    QLabel *                m_200;
    QComboBox *             m_204;
};

class DMSPropertyPointDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyPointDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                        const char *name = 0);
    virtual ~DMSPropertyPointDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int, bool);

private slots:
    void testFuncClicked() { emit signalLineeditClick(m_228); }

signals:
    void signalLineeditClick(QLabel *);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    QCheckBox *             m_200;
    QComboBox *             m_204;
    QCheckBox *             m_208;
    QLabel *                m_212;
    QComboBox *             m_216;
    QLabel *                m_220;
    PressLabel *            m_224;
    PressLabel *            m_228;
    PressLineEdit *         m_232;
    QLabel *                m_236;
    QComboBox *             m_240;
    QGroupBox *             m_244;
};

class DMSPropertyPolygonDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyPolygonDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                          const char *name = 0);
    virtual ~DMSPropertyPolygonDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int, int);

public:
    QCheckBox *             m_188;
    int                     m_192;    // not seen in use
    QLabel *                m_196;
    PressLabel *            m_200;
    QLabel *                m_204;
    QComboBox *             m_208;
    int                     m_212;    // not seen in use
    int                     m_216;    // not seen in use
};

class DMSPropertySectorDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertySectorDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                         const char *name = 0);
    virtual ~DMSPropertySectorDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    int                     m_200;    // not seen in use
    int                     m_204;    // not seen in use
    QLabel *                m_208;
    PressLabel *            m_212;
    QLabel *                m_216;
    PressLabel *            m_220;
    QComboBox *             m_224;
    QComboBox *             m_228;
    QLabel *                m_232;
    QComboBox *             m_236;
    QLabel *                m_240;
    QLabel *                m_244;
    QGroupBox *             m_248;
};

class DMSPropertyTextDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyTextDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                       const char *name = 0);
    virtual ~DMSPropertyTextDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int);

private slots:
    void testFuncClicked() { emit signalLineeditClick(m_220); }

signals:
    void signalLineeditClick(QLabel *);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    int                     m_196;    // not seen in use
    QLabel *                m_200;
    PressLabel *            m_204;
    QLabel *                m_208;
    QComboBox *             m_212;
    QLabel *                m_216;
    PressLabel *            m_220;
    PressLineEdit *         m_224;
    QPushButton *           m_228;
    QPushButton *           m_232;
    QLabel *                m_236;
    QComboBox *             m_240;
};

class DMSPropertyVectorDlg : public QFrame
{
    Q_OBJECT
public:
    DMSPropertyVectorDlg(QValueListIterator<QCanvasItem*>, QCanvasItemList, QWidget *parent = 0,
                         const char *name = 0);
    virtual ~DMSPropertyVectorDlg();
    void InitUI(QValueListIterator<QCanvasItem*>, QCanvasItemList, int, int);

public:
    QCheckBox *             m_188;
    QCheckBox *             m_192;
    QCheckBox *             m_196;
    QLabel *                m_200;
    PressLabel *            m_204;
};

#endif

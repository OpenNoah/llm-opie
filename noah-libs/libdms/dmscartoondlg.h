#ifndef DMSCARTOONDLG_H
#define DMSCARTOONDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qlist.h>
#include <qwidget.h>

class DMSBaseAttribute;
class MyLabel;
class QBoxLayout;
class QComboBox;
class QDataStream;
class QEvent;
class QLabel;
class QMouseEvent;
class QObject;
class QPushButton;
class QTimer;

class DMSCartoonDlg : public QWidget
{
    Q_OBJECT
public:
    DMSCartoonDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSCartoonDlg();
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void mouseMoveEvent(QMouseEvent *);
    virtual void mousePressEvent(QMouseEvent *);
    void initUI();
    void stopMoveObject(DMSBaseAttribute *);
    int load(QDataStream &);
    void changeCurrentDisplay();
    void initStepCombox();
    void ReinitObjectComboBox();
    void PauseAll();
    void ResumeAll();
    void PlayAll();
    void RefurbishPlayBt();
    void initSpeedCombox();
    void initCartoonStatus();
    void save(QDataStream &);
    void StopAll();
    void pressPlayStatus();
    void pressPauseStatus();
    void pressStopStatus();
    int getSpeedIndex(int);
    int getStepIndex(int);

public slots:
    void playClicked();
    void stopClicked();
    void pauseClicked();
    void directClicked();
    void setTimeClicked();
    void setStepClicked();
    void addMovingObject(DMSBaseAttribute *);
    void dispMoving();
    void dispCurrMovable(int);
    void objectComboBoxAct(int);

private slots:
    void SpaceActivated(int);
    void SpeedActivated(int);
    void ClickedExitBt();
    void clickedPlayButton();

public:
    QComboBox *             m_156;
    QPushButton *           m_160;
    QComboBox *             m_164;
    QComboBox *             m_168;
    QList<DMSBaseAttribute> m_172;
    DMSBaseAttribute *      m_204;
    bool                    m_208;
    int                     m_212;
    int                     m_216;
    QTimer *                m_220;
    bool                    m_224;
    int                     m_228[4];    // not seen in use
    QPushButton *           m_244;
    QPushButton *           m_248;
    MyLabel *               m_252;
    QLabel *                m_256;
    QLabel *                m_260;
    QLabel *                m_264;
    QBoxLayout *            m_268;
    bool                    m_272;
};

#endif

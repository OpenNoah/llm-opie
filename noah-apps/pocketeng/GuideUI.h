#ifndef GUIDEUI_H
#define GUIDEUI_H

#include <qcolor.h>
#include <qstring.h>
#include <qtimer.h>

#include "NMFullscreenDialog.h"

class HWPanel;
class MainEntryControl;
class QLabel;
class QPixmap;
class VIcon2Button;
class spellword;

// The guide: explains the handwriting page step by step and lets the learner try it
class GuideUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    GuideUI(MainEntryControl *control);
    ~GuideUI();
    void showView();

public slots:
    void PlayMP3();
    void procFinishWord();

private slots:
    void ComeMakeOne();
    void InitWindow();
    void DrawTheBest();
    void StartCartoon();
    void StartSpeaker();
    void SpeakerWink();
    void BtnGoWink();
    void HandFrameWink();
    void procClickedOnBtnDemo();
    void procClickedOnBtnSkipDemo();
    void procClickedOnBtnSkip();
    void procClickedOnBtnGo();
    void procClickedOnBtnPron();
    void procClickedOnBtnClew();
    void procClickedOnBtnAnswer();
    void procClickedOnBtnMake();
    void procClickedOnBtnStudy();
    void procClickedOnBtnReDo();
    void procSoundPopup();

protected:
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
    bool event(QEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    void DrawControl();
    void DrawOnePoint(unsigned int x, unsigned int y);
    void ShowTextMsg(unsigned int x, unsigned int y, QPixmap &pix);
    void ShowTipMsg(unsigned int x, unsigned int y, unsigned int direction, QPixmap &pix);
    void SetButtonState(unsigned int x, unsigned int y, unsigned char pressed);
    void ChangeCurButtonState(unsigned int x, unsigned int y, unsigned int left, unsigned int top, QString name);
    bool isInArea(unsigned int x, unsigned int y, unsigned int left, unsigned int top, unsigned int w, unsigned int h);
    void readConfigInfo();
    // RE: called by nobody, the names are not in the program
    void DrawBackground();
    void MakeGuideFont();

    // which of the painted buttons are there
    unsigned char m_skip;
    unsigned char m_go;
    unsigned char m_pron;
    unsigned char m_tips;
    unsigned char m_answer;
    unsigned char m_unused[3];
    unsigned char m_make;
    unsigned char m_study;
    unsigned char m_redo;
    unsigned char m_stop;               // end the animation
    unsigned int m_step;
    QPixmap *m_tablet;
    QPixmap *m_bg;
    QString m_home;
    QString m_sound;
    QLabel *m_man;
    QLabel *m_screen;
    QLabel *m_unusedLabel;
    VIcon2Button *m_btnDemo;
    VIcon2Button *m_btnSkipDemo;
    VIcon2Button *m_btnGo;
    QTimer m_handTimer;
    QTimer m_goTimer;
    QTimer m_speakerTimer;
    HWPanel *m_panel;
    spellword *m_word;
    int m_interval;
    int m_lineWidth;
    QColor m_lineColor;
    MainEntryControl *m_control;
};

#endif

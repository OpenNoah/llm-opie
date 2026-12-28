#ifndef NK2RECORDER_H
#define NK2RECORDER_H

#include <qdatetime.h>
#include "nmqwidget.h"

class QHeader;
class QLabel;
class QListView;
class QListViewItem;
class QTimer;
class NK2PlayThread;
class NK2Slider;
class NKBButton;

/* The main window: the list of the recordings and the buttons below it */
class NK2Recorder : public NMQWidget
{
    Q_OBJECT
public:
    NK2Recorder(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~NK2Recorder();

public slots:
    void addFileToListAndPlay();
    void btnPlay2Pause();
    void btnRecord();
    void btnStop();
    void btnVoice();
    void btnRename();
    void btnDeleteFile();
    void addFileToList(QString &fileName);
    void timeout();
    void play(QListViewItem *);
    void setVol(int);
    int getVol();
    void sortColumn(int);
    void setPlayPos(int);

protected:
    void keyPressEvent(QKeyEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif
    void keyReleaseEvent(QKeyEvent *);
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    void ButtonClicked(WindowDecorationInterface::Button);

private:
    enum State { Stopped, Playing, Paused, Recording };

    void setCurItem(QListViewItem *item) { lastItem = curItem; curItem = item; }
    void initParam();
    void delParam();
    void initUI();
    void initList();
    void initButtonEnable();
    bool initStartPlayStatus();
    void initEndPlayStatus();
    bool checkAndSetCurrPath();
    bool doDeleteFile(const QString &fileName, bool ask);
    bool doRenameFile(const QString &oldName, QString &newName, bool recorded);
    void showMessageDlg(const QString &text);
    void printTime(const QString &text);
    QString timeToString(QTime time);
    QString loadBtnPic(WindowDecorationInterface::Button, QString renamePic, QString deletePic) const;

    bool ascending;
    QHeader *header;
    QListView *list;
    QLabel *curTimeLabel;
    QLabel *allTimeLabel;
    NK2Slider *playSlider;
    NK2Slider *volSlider;
    NKBButton *recordBtn;
    NKBButton *playBtn;
    NKBButton *pauseBtn;        // at the place of playBtn
    NKBButton *stopBtn;
    NKBButton *voiceBtn;        // not used
    NK2PlayThread *playThread;
    QWidget *panel;
    QListViewItem *curItem;
    QListViewItem *lastItem;    // the one before curItem, not read
    QTimer *timer;
    int sampleRate;             // 22 kHz
    int state;
    double curTime;             // 0.1 s
    int allTime;                // 0.1 s
    bool pathOK;
    int curVoice;
    bool saveNew;               // a new recording stays in the list
    QString curFile;
    QString allTimeText;
    QString curTimeText;
};

#endif

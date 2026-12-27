#ifndef IMAGESETDIALOG_H
#define IMAGESETDIALOG_H

#include <nmqwidget.h>

class NMFileBrowser;
class QButtonGroup;
class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;
class QSpinBox;

/* The settings of the slide show */
class ImageSetDialog : public NMQWidget
{
    Q_OBJECT
public:
    ImageSetDialog(QWidget *parent = 0);
    ~ImageSetDialog();

    void readConfigFile();
    void saveConfigFile();

public slots:
    void confirm();
    void switchRadioMusic();
    void SetGradation(int);
    void SetCircle(int);
    void SetBGMusic(int);
    void SetEffect(int);
    void ProcSelectFile();
    void endOpenFile();

protected:
    bool event(QEvent *);
    void keyPressEvent(QKeyEvent *);

private:
    void Init();
    QString GetFileName(QString &path);

    bool unused;
    int gradation;
    int effect;
    int circle;
    int timeSec;
    int bgMusic;
    QString musicFile;
    NMFileBrowser *browser;
    QLabel *gradationLabel;
    QRadioButton *orderButton;
    QRadioButton *unused1;
    QRadioButton *randomButton;
    QButtonGroup *gradationGroup;
    QLabel *effectLabel;
    QRadioButton *normalButton;
    QRadioButton *effectButton;
    QButtonGroup *effectGroup;
    QLabel *circleLabel;
    QRadioButton *circleButton;
    QRadioButton *noCircleButton;
    QButtonGroup *circleGroup;
    QLabel *timeLabel;
    QLabel *secLabel;
    QSpinBox *timeBox;
    QLabel *musicLabel;
    QRadioButton *noMusicButton;
    QRadioButton *randomMusicButton;
    QRadioButton *selectMusicButton;
    QButtonGroup *musicGroup;
    QLineEdit *musicEdit;
    QPushButton *musicButton;
    QPushButton *okButton;
    QPushButton *cancelButton;
};

#endif

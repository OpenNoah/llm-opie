#include <qbuttongroup.h>
#include <qfileinfo.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qspinbox.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include "imagesetdialog.h"
#include "nmfilebrowser.h"
#include "nmmessagedialog.h"

ImageSetDialog::ImageSetDialog(QWidget *parent)
    : NMQWidget(parent, 0, 0), unused(false)
{
    gradationLabel = 0;
    orderButton = 0;
    unused1 = 0;
    randomButton = 0;
    gradationGroup = 0;
    circleLabel = 0;
    effectLabel = 0;
    circleButton = 0;
    noCircleButton = 0;
    circleGroup = 0;
    effectGroup = 0;
    timeLabel = 0;
    secLabel = 0;
    timeBox = 0;
    musicLabel = 0;
    noMusicButton = 0;
    randomMusicButton = 0;
    selectMusicButton = 0;
    musicGroup = 0;
    musicEdit = 0;
    musicButton = 0;
    okButton = 0;
    cancelButton = 0;
    browser = 0;
    Init();
}

void ImageSetDialog::Init()
{
    setCaption(QObject::tr("set"));
    setName("ImageSetDialog");
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    setGeometry(0, 0, 320, 214);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    gradationLabel = new QLabel(QObject::tr("gradation:"), this);
    gradationLabel->setGeometry(2, 10, 70, 20);
    gradationLabel->setAlignment(AlignRight | AlignVCenter);
    gradationGroup = new QButtonGroup(this);
    gradationGroup->setGeometry(75, 10, 220, 20);
    gradationGroup->setFrameShape(QFrame::NoFrame);
    connect(gradationGroup, SIGNAL(clicked(int)), this, SLOT(SetGradation(int)));
    orderButton = new QRadioButton(QObject::tr("gradation"), this, "m_prbOrder");
    orderButton->setGeometry(80, 10, 75, 20);
    orderButton->setFocusPolicy(NoFocus);
    gradationGroup->insert(orderButton, 1);
    randomButton = new QRadioButton(QObject::tr("random"), this, "m_prbRamdom");
    randomButton->setGeometry(155, 10, 75, 20);
    randomButton->setFocusPolicy(NoFocus);
    gradationGroup->insert(randomButton, 2);
    effectLabel = new QLabel(QObject::tr("effect"), this);
    effectLabel->setGeometry(2, 45, 70, 20);
    effectLabel->setAlignment(AlignRight | AlignVCenter);
    effectGroup = new QButtonGroup(this);
    effectGroup->setGeometry(75, 45, 220, 20);
    effectGroup->setFrameShape(QFrame::NoFrame);
    connect(effectGroup, SIGNAL(clicked(int)), this, SLOT(SetEffect(int)));
    normalButton = new QRadioButton(QObject::tr("effect normal"), this, "m_prbNormal");
    normalButton->setGeometry(80, 45, 75, 20);
    normalButton->setFocusPolicy(NoFocus);
    effectGroup->insert(normalButton, 1);
    effectButton = new QRadioButton(QObject::tr("effect play"), this, "m_prbEffect");
    effectButton->setGeometry(155, 45, 75, 20);
    effectButton->setFocusPolicy(NoFocus);
    effectGroup->insert(effectButton, 2);
    timeLabel = new QLabel(QObject::tr("distance"), this);
    timeLabel->setGeometry(2, 80, 70, 20);
    timeLabel->setAlignment(AlignRight | AlignVCenter);
    timeBox = new QSpinBox(this);
    timeBox->setGeometry(80, 80, 100, 20);
    timeBox->setMinValue(1);
    timeBox->setMaxValue(9);
    timeBox->setValue(2);
    secLabel = new QLabel(QObject::tr("sec"), this);
    secLabel->setGeometry(185, 80, 20, 20);
    secLabel->setAlignment(AlignVCenter);
    musicLabel = new QLabel(QObject::tr("bg music"), this);
    musicLabel->setGeometry(2, 115, 70, 20);
    musicLabel->setAlignment(AlignRight | AlignVCenter);
    musicGroup = new QButtonGroup(this);
    musicGroup->setGeometry(75, 115, 220, 20);
    musicGroup->setFrameShape(QFrame::NoFrame);
    connect(musicGroup, SIGNAL(clicked(int)), this, SLOT(SetBGMusic(int)));
    noMusicButton = new QRadioButton(QObject::tr("nothing"), this, "m_prbNoMusic");
    noMusicButton->setGeometry(80, 115, 75, 20);
    noMusicButton->setFocusPolicy(NoFocus);
    noMusicButton->setChecked(true);
    connect(noMusicButton, SIGNAL(clicked()), this, SLOT(switchRadioMusic()));
    musicGroup->insert(noMusicButton, 1);
    randomMusicButton = new QRadioButton(QObject::tr("random"), this, "m_prbRamdomMusic");
    randomMusicButton->setGeometry(155, 115, 75, 20);
    randomMusicButton->setFocusPolicy(NoFocus);
    connect(randomMusicButton, SIGNAL(clicked()), this, SLOT(switchRadioMusic()));
    musicGroup->insert(randomMusicButton, 2);
    selectMusicButton = new QRadioButton(QObject::tr("select song"), this, "m_prbSelectMusic");
    selectMusicButton->setGeometry(230, 115, 85, 20);
    selectMusicButton->setFocusPolicy(NoFocus);
    connect(selectMusicButton, SIGNAL(clicked()), this, SLOT(switchRadioMusic()));
    musicGroup->insert(selectMusicButton, 3);
    musicEdit = new QLineEdit(this);
    musicEdit->setGeometry(80, 145, 150, 22);
    musicEdit->setReadOnly(true);
    musicEdit->hide();
    musicButton = new QPushButton(QObject::tr("select music file"), this);
    musicButton->setGeometry(235, 145, 55, 22);
    musicButton->hide();
    connect(musicButton, SIGNAL(clicked()), this, SLOT(ProcSelectFile()));
    okButton = new QPushButton(QObject::tr("ok"), this);
    okButton->setGeometry(50, 180, 55, 25);
    connect(okButton, SIGNAL(clicked()), this, SLOT(confirm()));
    cancelButton = new QPushButton(QObject::tr("cancel"), this);
    cancelButton->setGeometry(150, 180, 55, 25);
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));
    showMaximized();
}

ImageSetDialog::~ImageSetDialog()
{
    if (browser) {
        delete browser;
        browser = 0;
    }
}

void ImageSetDialog::confirm()
{
    bool missing = bgMusic == 3 ? musicEdit->text().isEmpty() : false;
    if (missing) {
        NMMessageDialog::confirm(this, QObject::tr("Select file first"), QObject::tr("ok"), QString::null,
                                 0, 0, -1, 220, 124);
        return;
    }
    saveConfigFile();
    close();
}

void ImageSetDialog::switchRadioMusic()
{
    if (selectMusicButton->isChecked()) {
        musicEdit->show();
        musicButton->show();
        musicEdit->setText(GetFileName(musicFile));
    } else {
        musicEdit->hide();
        musicButton->hide();
    }
}

void ImageSetDialog::ProcSelectFile()
{
    if (!browser) {
        browser = new NMFileBrowser(0, 0, false, 0);
        connect(browser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
    }
    QString dir = QTextCodec::codecForName("gbk")->toUnicode("/mnt/UsrDisk/娱乐/诺亚音乐/");
    browser->setDir(dir);
    browser->setNameFilter("*.mp3");
    browser->setMultiSelection(false);
    browser->showMaximized();
}

void ImageSetDialog::endOpenFile()
{
    if (browser->result() != 1)
        return;
    if (!browser->selectedItem())
        return;
    musicFile = browser->selectedItem()->getFilePath();
    musicEdit->setText(GetFileName(musicFile));
}

void ImageSetDialog::saveConfigFile()
{
    timeSec = timeBox->value();
    Config config("photo");
    config.setGroup("config");
    config.writeEntry("Gradation", gradation);
    config.writeEntry("Effect", effect);
    config.writeEntry("Time", timeSec);
    config.writeEntry("BGMusic", bgMusic);
    config.writeEntry("MusicFileName", musicFile);
    config.write();
}

void ImageSetDialog::readConfigFile()
{
    Config config("photo");
    config.setGroup("config");
    gradation = config.readNumEntry("Gradation", 2);
    effect = config.readNumEntry("Effect", 2);
    timeSec = config.readNumEntry("Time", 2);
    bgMusic = config.readNumEntry("BGMusic", 2);
    musicFile = config.readEntry("MusicFileName");
    gradationGroup->setButton(gradation);
    effectGroup->setButton(effect);
    timeBox->setValue(timeSec);
    musicGroup->setButton(bgMusic);
    if (bgMusic == 3) {
        musicEdit->show();
        musicButton->show();
        musicEdit->setText(GetFileName(musicFile));
    } else {
        musicEdit->hide();
        musicButton->hide();
    }
}

void ImageSetDialog::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
}

bool ImageSetDialog::event(QEvent *e)
{
#ifdef __mips__
    QWidget::event(e);                  // Vendor bug: no return
#else
    return QWidget::event(e);
#endif
}

QString ImageSetDialog::GetFileName(QString &path)
{
    if (path.isEmpty())
        return QString::null;
    QFileInfo info;
    info.setFile(path);
    return info.fileName();
}

void ImageSetDialog::SetEffect(int id)
{
    effect = id;
}

void ImageSetDialog::SetBGMusic(int id)
{
    bgMusic = id;
}

void ImageSetDialog::SetCircle(int id)
{
    circle = id;
}

void ImageSetDialog::SetGradation(int id)
{
    gradation = id;
}

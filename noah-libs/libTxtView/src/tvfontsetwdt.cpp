// TVFontSetWdt (see tvfontsetwdt.h): vendor object 7.

#include "tvfontsetwdt.h"
#include "tvpalette.h"
#include "tvoptionpreview.h"
#include "tvconfig.h"
#include "tvpublic.h"
#include <qpe/config.h>
#include <qlabel.h>
#include <qhbuttongroup.h>
#include <qradiobutton.h>
#include <unistd.h>
#ifdef NOAH_HOST_RESIZE
#include <qobjectlist.h>
#endif

// The options file (each user has its own copy in .rodata, as in the vendor).
static const char TV_OPTION_FILE[] = "/Settings/txtview/option.conf";

// Pixel sizes of the Little/Middle/Large buttons (ids 1..3).
static const int s_fontSizes[] = { 12, 16, 24 };

void TVFontSetWdt::procFontSizeClicked(int id)
{
    emit signal_fontsizeChanged(s_fontSizes[id - 1]);
}

void TVFontSetWdt::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
}

TVFontSetWdt::~TVFontSetWdt()
{
}

void TVFontSetWdt::loadConfig()
{
    Config cfg(QString(TV_OPTION_FILE), Config::File);
    cfg.setGroup(QString("Font"));
    int size = cfg.readNumEntry(QString("FontSize"), 16);
    int color = cfg.readNumEntry(QString("FontColor"), -1);
    int picture = cfg.readNumEntry(QString("Background"), 0);
    if (size == 12)
        m_sizeGroup->setButton(1);
    else if (size == 24)
        m_sizeGroup->setButton(3);
    else
        m_sizeGroup->setButton(2);
    // No colour saved: the widget's text colour.
    long rgb;
    if (color == -1)
        rgb = (((colorGroup().foreground().red() << 8) + colorGroup().foreground().green()) << 8)
              + colorGroup().foreground().blue();
    else
        rgb = color;
    m_preview->setFontSize(size);
    m_palette->setCurrentColor(rgb);
    m_preview->setBackgroundPicture(picture);
}

void TVFontSetWdt::saveConfig()
{
    TVConfig cfg((QString(TV_OPTION_FILE)));
    cfg.setGroup(QString("Font"));
    cfg.writeEntry(QString("FontSize"), m_preview->m_fontSize);
    cfg.writeEntry(QString("FontColor"), (int)m_preview->m_fontColor);
    cfg.writeEntry(QString("Background"), m_preview->m_background);
    cfg.write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
}

void TVFontSetWdt::initUI()
{
    QFont f(font());
    f.setPixelSize(12);
    setFont(f);
    QLabel *fontTitle = new QLabel(tr("Font Option"), this, 0, 0);
    QLabel *line1 = new QLabel(this, 0, 0);
    QLabel *sizeLabel = new QLabel(tr("Font Size:"), this, 0, 0);
    QLabel *colorLabel = new QLabel(tr("Font Color:"), this, 0, 0);
    QLabel *bgTitle = new QLabel(tr("Background Option"), this, 0, 0);
    QLabel *line2 = new QLabel(this, 0, 0);
    QLabel *pictureLabel = new QLabel(tr("Picture:"), this, 0, 0);
    fontTitle->setGeometry(2, 1, 300, 18);
    line1->setGeometry(0, 20, 300, 1);
    sizeLabel->setGeometry(2, 22, 70, 18);
    colorLabel->setGeometry(2, 41, 70, 38);
    bgTitle->setGeometry(2, 80, 300, 18);
    line2->setGeometry(0, 99, 300, 1);
    pictureLabel->setGeometry(2, 101, 70, 38);
    line1->setBackgroundPixmap(tvLoadPixmap(QString("SEPARATE_LINE")));
    line2->setBackgroundPixmap(tvLoadPixmap(QString("SEPARATE_LINE")));
    m_sizeGroup = new QHButtonGroup(this, 0);
    m_sizeGroup->setFrameShape(QFrame::NoFrame);
    m_sizeGroup->setGeometry(72, 22, 200, 18);
    connect(m_sizeGroup, SIGNAL(clicked(int)), this, SLOT(procFontSizeClicked(int)));
    QRadioButton *little = new QRadioButton(tr("Little"), this, 0);
    QRadioButton *middle = new QRadioButton(tr("Middle"), this, 0);
    QRadioButton *large = new QRadioButton(tr("Large"), this, 0);
    little->setGeometry(72, 22, 60, 18);
    middle->setGeometry(134, 22, 60, 18);
    large->setGeometry(196, 22, 60, 18);
    m_sizeGroup->insert(little, 1);
    m_sizeGroup->insert(middle, 2);
    m_sizeGroup->insert(large, 3);
    little->setFocusPolicy(NoFocus);
    middle->setFocusPolicy(NoFocus);
    large->setFocusPolicy(NoFocus);
    m_sizeGroup->setButton(2);
    m_palette = new TVPalette(0, this, 0, 0);
    m_palette->setGeometry(74, 45, 240, 30);
    m_preview = new TVOptionPreview(this, 0, 0);
    m_preview->setGeometry(74, 101, 200, 38);
    connect(m_palette, SIGNAL(signal_color(long)), m_preview, SLOT(setFontColor(long)));
    connect(this, SIGNAL(signal_fontsizeChanged(int)), m_preview, SLOT(setFontSize(int)));
    loadConfig();
}

TVFontSetWdt::TVFontSetWdt(QWidget *parent, const char *name)
    : NMQWidget(parent, name, 0, FALSE)
{
    initUI();
}

#ifdef NOAH_HOST_RESIZE
// The vendor's places are for a page of 320 pixels: in a wider one they are in the middle.
void TVFontSetWdt::resizeEvent(QResizeEvent *e)
{
    const int shift = QMAX(width() - 320, 0) / 2 - QMAX(e->oldSize().width() - 320, 0) / 2;
    if (shift && children()) {
        QObjectListIt it(*children());
        for (; it.current(); ++it)
            if (it.current()->isWidgetType()) {
                QWidget *w = (QWidget *)it.current();
                w->move(w->x() + shift, w->y());
            }
    }
    NMQWidget::resizeEvent(e);
}
#endif

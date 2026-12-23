/*
 * ksselectdict.cpp: see ksselectdict.h. Reconstructed from the vendor binary.
 */
#include <qapplication.h>
#include <qbuttongroup.h>
#include <qcheckbox.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qradiobutton.h>
#include <qscrollview.h>
#include "ksselectdict.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

KSSelectDict::KSSelectDict(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("诺亚词霸"));
    setFixedSize(320, 240);
    QWidget::setBackgroundMode(PaletteBase);
    m_modeGroup = new QButtonGroup(this);
    m_modeGroup->setGeometry(2, 2, 318, 20);
    m_modeGroup->hide();

    m_default = new QRadioButton(this);
    m_default->setBackgroundOrigin(ParentOrigin);
    if (g_KS_ptGlobalVar->mode == KS_MODE_DEFAULT)
        m_default->setChecked(TRUE);
    else
        m_default->setChecked(FALSE);
    m_default->setGeometry(2, 2, 100, 20);
    /* Vendor quirk: latin1() of the GBK bytes, one per QChar, gives them back. */
    m_default->setText(tr(QString("默认词典").latin1()));
    m_modeGroup->insert(m_default);
    setSubControlBG(m_default);
    connect(m_default, SIGNAL(clicked()), this, SLOT(procGroupChange()));

    m_all = new QRadioButton(this);
    m_all->setBackgroundOrigin(ParentOrigin);
    if (g_KS_ptGlobalVar->mode == KS_MODE_ALL)
        m_all->setChecked(TRUE);
    else
        m_all->setChecked(FALSE);
    m_all->setGeometry(2, 22, 100, 20);
    m_all->setText(QObject::tr("All dictionarys"));
    m_modeGroup->insert(m_all);
    connect(m_all, SIGNAL(clicked()), this, SLOT(procGroupChange()));
    setSubControlBG(m_all);

    m_selected = new QRadioButton(this);
    m_selected->setBackgroundOrigin(ParentOrigin);
    if (g_KS_ptGlobalVar->mode == KS_MODE_SELECTED)
        m_selected->setChecked(TRUE);
    else
        m_selected->setChecked(FALSE);
    m_selected->setGeometry(2, 42, 100, 20);
    m_selected->setText(QObject::tr("Select dictionary"));
    m_modeGroup->insert(m_selected);
    connect(m_selected, SIGNAL(clicked()), this, SLOT(procGroupChange()));
    setSubControlBG(m_selected);

    m_scroll = new QScrollView(this);
    m_scroll->setGeometry(0, 62, 318, 172);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setVScrollBarMode(QScrollView::Auto);
    m_scroll->enableClipper(TRUE);
    m_scroll->setFrameStyle(QFrame::NoFrame);
    m_dictGroup = new QButtonGroup(3, Horizontal, this);
    m_dictGroup->setGeometry(0, 62, 318, 152);
    m_dictGroup->setMinimumHeight(152);
    m_dictGroup->setBackgroundMode(PaletteBase);
    m_dictGroup->setFrameStyle(QFrame::NoFrame);
    m_unused = 0;
    insertItem();
    ActiveDictListActive(g_KS_ptGlobalVar->mode);
    m_scroll->addChild(m_dictGroup);
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);         /* laid out in resizeEvent */
#endif
}

KSSelectDict::~KSSelectDict()
{
}

void KSSelectDict::paintEvent(QPaintEvent *)
{
#ifdef NOAH_HOST_RESIZE
    if (height() > 240)         /* below the screen on the device */
        return;
#endif
    QPainter p;
    p.begin(this);
    p.drawPixmap(0, 220, QPixmap(KS_Loadbmp("/pics/np1000/dict/", "deco_attrsbanner_bg.png")));
    p.end();
}

void KSSelectDict::insertItem()
{
    for (int i = 0; i < KS_DICT_COUNT; i++) {
        KSDictInfo *info = &g_KS_ptGlobalVar->dicts[i];
        QCheckBox *box = new QCheckBox(m_dictGroup);
        box->setBackgroundMode(PaletteBase);
        box->setText(getDictNameByID(info->id));
        box->setChecked(info->on != 0);
    }
}

void KSSelectDict::procGroupChange()
{
    if (m_default->isChecked())
        g_KS_ptGlobalVar->mode = KS_MODE_DEFAULT;
    else if (m_all->isChecked())
        g_KS_ptGlobalVar->mode = KS_MODE_ALL;
    else
        g_KS_ptGlobalVar->mode = KS_MODE_SELECTED;
    ActiveDictListActive(g_KS_ptGlobalVar->mode);
}

/* Vendor quirk: leaving the default or "all" mode does not bring the old
   switches back. The multi-language dictionary is not a default one. */
/* Residual: the vendor's code has the end of the loop body twice, once for the
   box that is switched off. */
void KSSelectDict::ActiveDictListActive(UINT8 mode)
{
    bool all = mode != KS_MODE_SELECTED;
    for (unsigned short i = 0; i < KS_DICT_COUNT; i++) {
        QCheckBox *box = (QCheckBox *)m_dictGroup->find(i);
        if (all)
            box->setChecked(!(mode == KS_MODE_DEFAULT && i == KS_DICT_COUNT - 1));
        box->setEnabled(!all);
    }
}

bool KSSelectDict::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
        case Key_Enter:
            close();
            break;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        update();
        qApp->processEvents();
    }
    return NMQWidget::event(e);
}

void KSSelectDict::closeEvent(QCloseEvent *e)
{
    RefreshDictList();
    NMQWidget::closeEvent(e);
}

void KSSelectDict::RefreshDictList()
{
    for (int i = 0; i < KS_DICT_COUNT; i++) {
        QCheckBox *box = (QCheckBox *)m_dictGroup->find(i);
        KSSetDictInfo(i, box->isChecked());
    }
}

void KSSelectDict::setSubControlBG(QWidget *w)
{
    if (w->parentWidget()->backgroundPixmap()) {
        w->setBackgroundPixmap(*w->parentWidget()->backgroundPixmap());
        w->setBackgroundOrigin(ParentOrigin);
    }
}

#ifdef NOAH_HOST_RESIZE
/* The dictionaries take the extra room. */
void KSSelectDict::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (width() == 320 && (height() == 240 || height() == 214)) {
        m_scroll->setGeometry(0, 62, 318, 172);
        m_dictGroup->resize(318, 152);
        return;
    }
    m_scroll->setGeometry(0, 62, width() - 2, height() - 62);
    m_dictGroup->resize(width() - 2, QMAX(height() - 62, 152));
}
#endif

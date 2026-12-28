#include <qfile.h>
#include <qtextcodec.h>

#include "pssourcemainwnd.h"
#include "macstylebutton.h"
#include "nk2messagebox.h"
#include "programsalon.h"
#include "pscselector.h"

static const char *const s_names[] = { "趣味导学", "源码库", "" };

void PSSourceMainWnd::procGuide()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    if (QFile::exists(GUIDE_FILENAME)) {
        execNEPlayer(QTextCodec::codecForName("GBK")->fromUnicode(GUIDE_FILENAME));
    } else {
        QString file = GUIDE_FILENAME;
        file = logicDiskFileName(file);
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::warning(this, "", tr("“") + file + tr("”文件不存在"));
        NK2MessageBox::setCloseTime(2000);
    }
}

PSSourceMainWnd::PSSourceMainWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    initUI();
}

void PSSourceMainWnd::initUI()
{
    setCaption(tr("源码宝典"));
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setGeometry(0, 0, 320, 240);
#endif
    QFont f = font();
    f.setPointSize(16);
    setFont(f);

    QString text;
    QImage img = psLoadImage(BUTTON_STYLE);
    for (int i = 0; i < 2; i++) {
        text = tr(s_names[i]);
        m_button[i] = new MacStyleButton(text, this);
        m_button[i]->setStyleImage(img);
    }
    connect(m_button[0], SIGNAL(clicked()), this, SLOT(procGuide()));
    connect(m_button[1], SIGNAL(clicked()), this, SLOT(procLibrary()));
    m_button[0]->setGeometry(30, 30, 261, 60);
    m_button[1]->setGeometry(30, 100, 261, 60);
}

PSSourceMainWnd::~PSSourceMainWnd()
{
}

void PSSourceMainWnd::procLibrary()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    PSCSelector dlg(this, "pscselector");
    dlg.exec(true);
}

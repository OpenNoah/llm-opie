#include <qfile.h>
#include <qtextcodec.h>

#include "psstudymainwnd.h"
#include "macstylebutton.h"
#include "nk2messagebox.h"
#include "programsalon.h"
#include "pstselector.h"

static const char *const s_names[] = { "语言教室", "专题IT", "" };

void PSStudyMainWnd::procDissertation()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    if (QFile::exists(DissertationIT_FILE)) {
        execIE(QTextCodec::codecForName("GBK")->fromUnicode(DissertationIT_FILE));
    } else {
        QString file = DissertationIT_FILE;
        file = logicDiskFileName(file);
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::warning(this, "", tr("“") + file + tr("”文件不存在"));
        NK2MessageBox::setCloseTime(2000);
    }
}

PSStudyMainWnd::PSStudyMainWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    initUI();
}

void PSStudyMainWnd::initUI()
{
    setCaption(tr("语言教室"));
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
    connect(m_button[0], SIGNAL(clicked()), this, SLOT(procClassroom()));
    connect(m_button[1], SIGNAL(clicked()), this, SLOT(procDissertation()));
    m_button[0]->setGeometry(30, 30, 261, 60);
    m_button[1]->setGeometry(30, 100, 261, 60);
}

PSStudyMainWnd::~PSStudyMainWnd()
{
}

void PSStudyMainWnd::procClassroom()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    PSTSelector dlg(this, "pstselector");
    dlg.exec(true);
}

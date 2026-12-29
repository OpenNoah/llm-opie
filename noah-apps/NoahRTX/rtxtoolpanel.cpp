#include "nk2pub.h"
#include "rtxtoolpanel.h"

#include "nk2skinbutton.h"
#include "noahrtx.h"

static const char *const s_toolPics[] = { "tool_font", "tool_face", "tool_file", "tool_full" };
static const char *const s_toolTexts[] = { "字体", "表情", "文件", "满屏" };

RTXToolPanel::RTXToolPanel(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
}

RTXToolPanel::~RTXToolPanel()
{
}

void RTXToolPanel::initUI()
{
    setBackgroundPixmap(rtxLoadPixmap("toolbox_bg"));
    QString normal, clk, gry;
    for (int i = 0; i < 4; i++) {
        normal = clk = gry = s_toolPics[i];
        if (normal.length() != 0) {
            clk += "_clk";
            gry += "_gry";
        }
        m_buttons[i] = new NK2SkinButton(this, rtxLoadPixmap(normal), rtxLoadPixmap(clk),
                                         rtxLoadPixmap(gry), tr(s_toolTexts[i]));
        m_buttons[i]->setFrame(TRUE);
        connect(m_buttons[i], SIGNAL(clicked()), this, SLOT(procToolButtonClicked()));
    }
}

void RTXToolPanel::relayout()
{
    int x = 2;
    for (int i = 0; i < 4; i++) {
        m_buttons[i]->move(x, (height() - m_buttons[i]->height()) / 2);
#ifdef NOAH_HOST_PORT           // the text keeps the keyboard
        m_buttons[i]->setFocusPolicy(NoFocus);
#endif
        x += m_buttons[i]->width() + 2;
    }
}

void RTXToolPanel::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    relayout();
}

void RTXToolPanel::setToolButton(int no, NK2SkinButton *button)
{
    if (!button)
        return;
    int index = QMAX(QMIN(no, 3), 0);
    button->reparent(this, QPoint(0, 0), TRUE);
    if (m_buttons[index]) {
        delete m_buttons[index];
        m_buttons[index] = 0;
    }
    m_buttons[index] = button;
    connect(button, SIGNAL(clicked()), this, SLOT(procToolButtonClicked()));
    relayout();
}

void RTXToolPanel::procToolButtonClicked()
{
    for (int i = 0; i < 4; i++) {
        if (sender() == m_buttons[i]) {
            emit clicked(i);
            break;
        }
    }
}

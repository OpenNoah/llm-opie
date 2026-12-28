#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qscrollbar.h>
#include <qscrollview.h>
#include "myqtextview.h"
#include <qtimer.h>
#include "petextview.h"

PETextView::PETextView(const QString &text, const QString &pic, int picLines, int picWidth, int width,
                       QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_loaded = FALSE;
#ifdef NOAH_HOST_RESIZE
    m_extra = 0;
    m_high = 0;
#endif
    m_pixmap.resize(0, 0);
    m_picLines = picLines;
    m_picWidth = picWidth > 284 ? 284 : picWidth;
    m_width = width > 284 ? 284 : width;
    m_text = text;
    m_picName = pic;
    m_scroll = new QScrollView(this);
    m_scroll->setResizePolicy(QScrollView::AutoOneFit);
    m_scroll->setFrameStyle(QFrame::NoFrame);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOn);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_page = new QWidget(m_scroll->viewport());
    m_scroll->addChild(m_page);
    m_view = new MyQTextView(m_page);
    m_view->setVScrollBarMode(QScrollView::AlwaysOff);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->setFocusPolicy(NoFocus);
    m_metrics = new QFontMetrics(m_view->font());
    m_picWidth -= m_metrics->width('\n');
    m_width -= m_metrics->width('\n');
    m_view->setText(processStr());
    m_label = new QLabel("pic", m_view);
    m_label->setScaledContents(TRUE);
    m_label->hide();
    m_pageLayout = new QVBoxLayout(m_page);
    m_pageLayout->addWidget(m_view);
    m_layout = new QVBoxLayout(this);
    m_layout->setAlignment(AlignTop);
    m_layout->addWidget(m_scroll);
}

// The font metrics are not deleted.
PETextView::~PETextView()
{
}

// Breaks the lines of m_text that are too wide and sets the height of the page.
const QString &PETextView::processStr()
{
    int width = m_picWidth;
    int pos = 0;
    int line = 0;
    while (pos < (int)m_text.length()) {
        if (line == m_picLines)
            width = m_width;
        int n = m_text.find('\n', pos) - pos;
        if (n > 0) {
            if (m_metrics->width(m_text.mid(pos, n)) > width) {
                QString s;
                int last = 0;
                int i = 0;
                while (m_metrics->width(s) < width) {
                    s.append(m_text.at(pos + i));
                    last = i;
                    i++;
                }
                m_text = m_text.insert(pos + last, '\n');
                pos = last + pos + 1;
                line++;
            } else {
                pos += n + 1;
                line++;
            }
        } else if (n == 0) {
            m_text = m_text.insert(pos, ' ');
            pos += 2;
            line++;
        } else {
            if (m_metrics->width(m_text.right(m_text.length() - pos)) > width) {
                QString s;
                int last = 0;
                int i = 0;
                while (m_metrics->width(s) < width) {
                    s.append(m_text.at(pos + i));
                    last = i;
                    i++;
                }
                m_text = m_text.insert(pos + last, '\n');
                pos++;
                pos += last;
                line++;
            } else {
                line++;
                break;
            }
        }
    }
    int height = line * (m_metrics->height() + 1) + 24;
    if (height < 194)
        height = 194;
#ifdef NOAH_HOST_RESIZE
    m_view->setFixedSize(300 + m_extra, QMAX(height, m_high));
    return m_text;
#endif
    m_view->setFixedSize(300, height);
    return m_text;
}

void PETextView::setText(const QString &text, const QString &pic, int picLines, int picWidth, int width)
{
    m_text = text;
    m_picName = pic;
    m_picLines = picLines;
    m_picWidth = picWidth > 284 ? 284 : picWidth;
    m_width = width > 284 ? 284 : width;
#ifdef NOAH_HOST_RESIZE
    m_given = text;
    m_picWidth += m_extra;
    m_width += m_extra;
#endif
    m_picWidth -= m_metrics->width('\n');
    m_width -= m_metrics->width('\n');
    m_view->setText(processStr());
    m_label->setGeometry(m_picWidth + 16, m_view->y() + 12, m_view->width() - m_picWidth - 24,
                         m_metrics->height() * m_picLines);
    if (!pic.isEmpty()) {
        QFileInfo info(m_picName);
        if (!info.exists()) {
            m_label->setText(tr(" 头像 \n不存在！"));
        } else {
            if (m_pixmap.isNull()) {
                m_label->setText(tr("装载中..."));
                QTimer::singleShot(100, this, SLOT(dealwithPic()));
            } else {
                m_label->setPixmap(m_pixmap);
            }
        }
        m_label->show();
    } else {
        m_label->setText(tr("头像为空！"));
        m_label->show();
    }
}

#ifdef NOAH_HOST_RESIZE
void PETextView::resizeEvent(QResizeEvent *)
{
    const int extra = QMAX(0, width() - 320);
    const int high = height() > 214 ? height() - 20 : 0;        // else a short text is in the middle
    if (extra == m_extra && high == m_high)
        return;
    m_extra = extra;
    m_high = high;
    setText(QString(m_given), QString(m_picName), m_picLines, 210, 284);
}
#endif

void PETextView::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    QScrollBar *bar = m_scroll->verticalScrollBar();
    switch (e->key()) {
    case Key_Up:
        bar->subtractLine();
        if (bar->value() < 13)
            bar->setValue(0);
        break;
    case Key_Down:
        if (bar->value() < 12)
            bar->setValue(m_metrics->height() + 13);
        else
            bar->addLine();
        break;
    case Key_Prior:
    case Key_F9:
        bar->subtractPage();
        break;
    case Key_Next:
    case Key_F10:
        bar->addPage();
        break;
    }
    QWidget::keyPressEvent(e);
}

void PETextView::dealwithPic()
{
    QImage image(m_picName);
    image = image.smoothScale(100, 100);
    m_pixmap.convertFromImage(image);
    m_label->setPixmap(m_pixmap);
    m_loaded = TRUE;
}

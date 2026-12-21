/*
 * colorprocessbar.h: ColorProcessBar, the progress bar of the read-after
 * dialog. Header-only in the vendor library: every member function is inline
 * (they are emitted as weak symbols), there is no Q_OBJECT (the vtable uses
 * QFrame's metaobject) and no d pointer (sizeof 208). It is Qt 2.3's
 * QProgressBar (src/widgets/qprogressbar.cpp) with the vendor's changes:
 *  - the segmented bar colours its units by position: green in the first
 *    third, yellow in the second, red in the last;
 *  - units are up to 24 pixels high (Qt: 12);
 *  - no percentage text: the text width is fixed at 2 and nothing is drawn
 *    with drawText (the "100%" metrics are still computed);
 *  - the segmented bar is used for every style but Motif (Qt: Windows), and
 *    the mask draws nothing for Motif.
 */
#ifndef COLORPROCESSBAR_H
#define COLORPROCESSBAR_H

#include <limits.h>
#include <qframe.h>
#include <qpainter.h>
#include <qdrawutil.h>
#include <qstyle.h>

class ColorProcessBar : public QFrame
{
public:
    ColorProcessBar(QWidget *parent = 0, const char *name = 0, WFlags f = 0)
        : QFrame(parent, name, f, TRUE),
          total_steps(100),
          progress_val(-1),
          percentage(-1),
          center_indicator(TRUE),
          auto_indicator(TRUE)
    {
        setSizePolicy(QSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed));
        initFrame();
    }

    int totalSteps() const { return total_steps; }
    int progress() const { return progress_val; }

    QSize sizeHint() const
    {
        constPolish();
        QFontMetrics fm = fontMetrics();
        return QSize(fm.height() * 4, fm.height() + 8);
    }

    QSizePolicy sizePolicy() const
    {
        return QWidget::sizePolicy();
    }

    QSize minimumSizeHint() const
    {
        return sizeHint();
    }

    void show()
    {
        setIndicator(progress_str, progress_val, total_steps);
        QFrame::show();
    }

    void reset()
    {
        progress_val = -1;
        percentage = -1;
        setIndicator(progress_str, progress_val, total_steps);
        update();
        if (autoMask())
            updateMask();
    }

    virtual void setTotalSteps(int totalSteps)
    {
        bool clear = totalSteps != total_steps;
        total_steps = totalSteps;
        if (isVisible()) {
            if (setIndicator(progress_str, progress_val, total_steps)) {
                repaint(clear);
                if (autoMask())
                    updateMask();
            }
        }
    }

    virtual void setProgress(int progress)
    {
        if (progress == progress_val ||
            progress < 0 || progress > total_steps)
            return;
        bool needClearing = progress < progress_val;
        progress_val = progress;
        if (!isVisible())
            return;
        if (setIndicator(progress_str, progress_val, total_steps))
            needClearing = TRUE;
        repaint(needClearing);
        if (autoMask())
            updateMask();
    }

protected:
    void drawContents(QPainter *p)
    {
        const int unit_width = 9;           /* includes 2 bg pixels */
        const int unit_height = 24;         /* Qt: 12 */
        const QRect bar = contentsRect();

        if ((style() != MotifStyle && auto_indicator) ||
            (!auto_indicator && !center_indicator)) {
            QFontMetrics fm = p->fontMetrics();
            int textw = fm.width(QString::fromLatin1("100%"));
            textw = 2;                      /* Vendor quirk: the width above is unused */
            int u = (bar.width() - textw - 2) / unit_width;
            int ox = (bar.width() - (u * unit_width + textw)) / 2;

            if (total_steps) {
                int p_v = progress_val;
                int t_s = total_steps;
                if (u > 0 && progress_val >= INT_MAX / u && t_s >= u) {
                    p_v /= u;
                    t_s /= u;
                }
                int nu = (u * p_v + t_s / 2) / t_s;
                int x = bar.x() + ox;
                int uh = QMIN(bar.height() - 4, unit_height);
                int vm = (bar.height() - 4 - uh) / 2 + 2;
                p->setPen(NoPen);
                for (int i = 0; i < nu; i++) {
                    /* Vendor quirk: initialized from the colour role number */
                    QColor color(QColorGroup::Highlight);
                    int pos = x + 2 - bar.x() - ox;
                    if (pos >= (bar.width() - textw - 2) * 2 / 3) {
                        color = QColor(0xff0000);
                    } else {
                        if (pos >= (bar.width() - textw - 2) / 3)
                            color = QColor(0xffff00);
                        else
                            color = QColor(0x00ff00);
                    }
                    p->fillRect(x + 2, bar.y() + vm,
                                unit_width - 2, bar.height() - vm - vm,
                                QBrush(color));
                    x += unit_width;
                }
            }

            const QRect r(ox + bar.x(), bar.y(), u * unit_width + 2, bar.height());
            qDrawShadePanel(p, r, colorGroup(), TRUE, 1);
            p->setPen(colorGroup().foreground());
            erase(r.x() + r.width(), bar.y(), textw, bar.height());
        } else {
            if (total_steps) {
                int u = bar.width();
                int pw;
                if (u > 0 && progress_val >= INT_MAX / u && total_steps >= u)
                    pw = (u * (progress_val / u)) / (total_steps / u);
                else
                    pw = bar.width() * progress_val / total_steps;
                p->setPen(colorGroup().highlightedText());
                p->setClipRect(bar.x(), bar.y(), pw, bar.height());
                p->fillRect(bar, colorGroup().brush(QColorGroup::Highlight));
                p->setClipRect(bar.x() + pw, bar.y(), bar.width() - pw, bar.height());
            }
            if (progress_val != total_steps)
                p->fillRect(bar, colorGroup().brush(style() == MotifStyle ?
                    QColorGroup::Background : QColorGroup::Base));
            p->setPen(style() == MotifStyle ? colorGroup().foreground() : colorGroup().text());
        }
    }

    void drawContentsMask(QPainter *p)
    {
        const int unit_width = 9;
        const QRect bar = contentsRect();

        if (style() != MotifStyle) {
            QFontMetrics fm = p->fontMetrics();
            int textw = fm.width(QString::fromLatin1("100%"));
            textw = 2;                      /* Vendor quirk: as in drawContents */
            int u = (bar.width() - textw - 2) / unit_width;
            int ox = (bar.width() - (u * unit_width + textw)) / 2;
            const QRect r(ox + bar.x(), bar.y(), u * unit_width + 2, bar.height());
            p->drawRect(r);
        }
    }

    virtual bool setIndicator(QString &indicator, int progress, int totalSteps)
    {
        if (!totalSteps)
            return FALSE;
        if (progress < 0) {
            indicator = QString::fromLatin1("");
            return TRUE;
        } else {
            if (totalSteps > INT_MAX / 1000) {
                progress /= 1000;
                totalSteps /= 1000;
            }
            int np = progress * 100 / totalSteps;
            if (np != percentage) {
                percentage = np;
                indicator.sprintf("%d%%", np);
                return TRUE;
            } else {
                return FALSE;
            }
        }
    }

    void styleChange(QStyle &old)
    {
        initFrame();
        QFrame::styleChange(old);
    }

private:
    void initFrame()
    {
        if (style() == MotifStyle) {
            setFrameStyle(QFrame::WinPanel | QFrame::Sunken);
            setLineWidth(2);
        } else {
            setFrameStyle(QFrame::NoFrame);
            setLineWidth(1);
        }
    }

    int total_steps;                /* +0xbc */
    int progress_val;               /* +0xc0 */
    int percentage;                 /* +0xc4 */
    QString progress_str;           /* +0xc8 */
    bool center_indicator;          /* +0xcc */
    bool auto_indicator;            /* +0xcd */
};

#endif

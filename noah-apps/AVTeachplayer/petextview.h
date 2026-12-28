#ifndef PETEXTVIEW_H
#define PETEXTVIEW_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>

class QFontMetrics;
class QScrollView;
class MyQTextView;
class QLabel;
class QVBoxLayout;

// Shows a text, with a picture on the right of its first lines.
class PETextView : public QWidget
{
    Q_OBJECT
public:
    // Lines beside the picture and their width, width of the other lines.
    PETextView(const QString &text, const QString &pic, int picLines, int picWidth, int width,
               QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~PETextView();

public slots:
    void setText(const QString &text, const QString &pic, int picLines, int picWidth, int width);
    void dealwithPic();

protected:
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    const QString &processStr();
#ifdef NOAH_HOST_RESIZE
    int m_extra;                // wider than the device's window by this
    int m_high;                 // the least height of the text, for a higher window
    QString m_given;            // the text without the line ends of processStr()
#endif

    int m_picLines;
    int m_picWidth;
    int m_width;
    QString m_text;
    QString m_picName;
    QFontMetrics *m_metrics;
    QScrollView *m_scroll;
    QWidget *m_page;
    MyQTextView *m_view;
    QLabel *m_label;            // the picture
    QVBoxLayout *m_pageLayout;
    QVBoxLayout *m_layout;
    bool m_loaded;
    QPixmap m_pixmap;
};

#endif

/*
 * nmmessagedialog.h: a modal message on a scaled frame picture that closes
 * itself after a timeout, 212 bytes.
 */
#ifndef NMMESSAGEDIALOG_H
#define NMMESSAGEDIALOG_H

#include <qdialog.h>
#include <qpixmap.h>
#include <qimage.h>

class QLabel;
class QTimer;
class QHBoxLayout;

class NMMessageDialog : public QDialog
{
    Q_OBJECT
public:
    NMMessageDialog(QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                    WFlags f = 0);
    ~NMMessageDialog();
    /* Shows text for msec milliseconds in a w x h frame centred on the
       screen, then deletes the dialog. The apps' header declares an int
       return; the vendor sets no return value. */
    static void information(QWidget *parent, const QString &text, int msec, int w, int h);

protected:
    void keyPressEvent(QKeyEvent *);
    void keyReleaseEvent(QKeyEvent *);
    void paintEvent(QPaintEvent *);
    void timerEvent(QTimerEvent *);

private slots:
    void procTimeout();
    void hide();

private:
    QLabel *m_label;                    /* +0xa8 */
    QTimer *m_timer;                    /* +0xac */
    QHBoxLayout *m_layout;              /* +0xb0 */
    QPixmap m_pixmap;                   /* +0xb4: never used */
    QImage m_frame;                     /* +0xc4 */
    int m_frameWidth;                   /* +0xc8 */
    int m_frameHeight;                  /* +0xcc */
    QString m_text;                     /* +0xd0 */
};

#endif

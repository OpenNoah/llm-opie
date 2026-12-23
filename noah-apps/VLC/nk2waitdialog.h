#ifndef NK2WAITDIALOG_H
#define NK2WAITDIALOG_H

#include <qlabel.h>
#include <qtimer.h>
#include <qevent.h>

class NK2WaitDialog : public QLabel
{
    Q_OBJECT
public:
    NK2WaitDialog(const QString& text, QWidget* parent = 0,
                  const char* name = 0);
    ~NK2WaitDialog();

    void start();

public slots:
    void stop();

protected slots:
    void procOneStep();

protected:
    void paintEvent(QPaintEvent*);

private:
    QString m_text;      /* +228 — the display text (the ctor's param 1) */
    int     m_step232;   /* +232 — procOneStep sets 3 (the step marker) */
    QTimer* m_timer50;   /* +236 — 50-ms one-shot → procOneStep */
    QTimer* m_timer180s; /* +240 — 180000-ms one-shot → stop */
};

#endif /* NK2WAITDIALOG_H */
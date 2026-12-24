/*
 * zjgsgrade.h: ZJGSGrade, the result of a group.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSGRADE_H
#define ZJGSGRADE_H

#include <qstring.h>
#include <nmqdialog.h>

class QLabel;
class QPushButton;

class ZJGSGrade : public NMQDialog
{
    Q_OBJECT
public:
    ZJGSGrade(int background, QWidget *parent = 0, const char *name = 0);
    ~ZJGSGrade();

    void initParams(int score, int count, int right, int queries);

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    QString buttonText(WindowDecorationInterface::Button b, const QString &text);   /* not used (vendor) */

signals:
    void singal_continueClick();
    void singal_exitClick();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);

protected slots:
    void continueClick();
    void exitClick();

private:
    void createWidget();
    void displayContext();
    QString getComment(int percent);

    QLabel *m_pText;                        /* +212 */
    QLabel *m_pTitle;                       /* +216 */
    QPushButton *m_pOk;                     /* +220 */
    QPushButton *m_pExit;                   /* +224 */
    int m_score;                            /* +228 */
    int m_right;                            /* +232 */
    int m_wrong;                            /* +236 */
    int m_queries;                          /* +240 */
    int m_full;                             /* +244 */
    int m_percent;                          /* +248 */
    QString m_unused;                       /* +252 */
    QLabel *m_pUnused;                      /* +256 */
};

#endif

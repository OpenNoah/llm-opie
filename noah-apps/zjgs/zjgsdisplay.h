/*
 * zjgsdisplay.h: ZJGSDisplay, shows the sentence, its translation or both.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSDISPLAY_H
#define ZJGSDISPLAY_H

#include <qstring.h>
#include <nmqdialog.h>

class QLabel;
class ZJGSWidget;

enum DY_TYPE { DY_CHS, DY_ENG, DY_BOTH };

class ZJGSDisplay : public NMQDialog
{
    Q_OBJECT
public:
    ZJGSDisplay(int background, bool unicode, const QString &eng, const QString &chs, DY_TYPE type,
                QWidget *parent = 0, const char *name = 0);
    ~ZJGSDisplay();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    QString buttonText(WindowDecorationInterface::Button b, const QString &text);   /* not used (vendor) */

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    void createSelectWidget();
    void createItemWidget();
    void setDisplay();

    ZJGSWidget *m_pUp;                      /* +212 */
    ZJGSWidget *m_pDown;                    /* +216 */
    QLabel *m_pUpText;                      /* +220 */
    QLabel *m_pDownText;                    /* +224 */
    DY_TYPE m_type;                         /* +228 */
    QString m_chs;                          /* +232 */
    QString m_eng;                          /* +236 */
    bool m_unicode;                         /* +240 FALSE: the texts are GBK bytes */
};

#endif

/*
 * zjgsselect.h: ZJGSSelect, the choice of grade and group.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSSELECT_H
#define ZJGSSELECT_H

#include <nmqwidget.h>

class QLabel;
class QComboBox;
class QPushButton;
class ZJGSMainWidget;

class ZJGSSelect : public NMQWidget
{
    Q_OBJECT
public:
    ZJGSSelect(int background, QWidget *parent = 0, const char *name = 0);
    ~ZJGSSelect();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    QString buttonText(WindowDecorationInterface::Button b, const QString &text);   /* not used (vendor) */

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void OkClick();

private:
    void createWidget();

    QComboBox *m_pGroup;                    /* +200 */
    QComboBox *m_pDegree;                   /* +204 */
    QLabel *m_pLabelDegree;                 /* +208 */
    QLabel *m_pLabelGroup;                  /* +212 */
    QPushButton *m_pOk;                     /* +216 */
    QPushButton *m_pCancel;                 /* +220 */
    ZJGSMainWidget *m_pMain;                /* +224 */
    int m_background;                       /* +228 */
};

#endif

/*
 * zjgsselectjzsx.h: ZJGSSelectJzsx, the choice of a group of the user's sentences.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSSELECTJZSX_H
#define ZJGSSELECTJZSX_H

#include <nmqwidget.h>

class QLabel;
class QComboBox;
class QPushButton;
class ZJGSMainWidget;

class ZJGSSelectJzsx : public NMQWidget
{
    Q_OBJECT
public:
    ZJGSSelectJzsx(int background, int count, int groups, QWidget *parent = 0, const char *name = 0);
    ~ZJGSSelectJzsx();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void OkClick();

private:
    void createWidget();

    QLabel *m_pSentenceInfo;                /* +200 */
    QLabel *m_pInfoLable;                   /* +204 */
    QComboBox *m_pGroup;                    /* +208 */
    QLabel *m_pLableGroup;                  /* +212 */
    QPushButton *m_pOk;                     /* +216 */
    QPushButton *m_pCancel;                 /* +220 */
    ZJGSMainWidget *m_pMain;                /* +224 */
    int m_background;                       /* +228 */
    int m_count;                            /* +232 */
    int m_groups;                           /* +236 */
};

#endif

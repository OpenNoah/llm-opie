/*
 * gradeentrywnd.h: GRADEEntryWnd, the start window of 分级词典 (gradedic):
 * the grid of level buttons (GRADEItembtn); choosing one opens the input
 * window for that level.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 236); names are ours.
 */
#ifndef GRADEENTRYWND_H
#define GRADEENTRYWND_H

#include <qmap.h>
#include <nmqwidget.h>
#include "gradefont.h"
#include "gradeglobal.h"

class GRADEItembtn;
class QGridLayout;
class NMWndFooter;

class GRADEEntryWnd : public NMQWidget
{
    Q_OBJECT
public:
    GRADEEntryWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GRADEEntryWnd();

    void initIconView();
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif

private slots:
    void selectLevel(int level);

public slots:
    void procIconViewItemClicked(int id);
    void keyPressEvent(QKeyEvent *e);
    void setCurrentItem(int id);

private:
    NMWndFooter *m_pFooter;         /* +0xc8 the key hint */
    int m_level;                    /* +0xcc the chosen level, 1..16 (vendor's printf
                                       calls it m_iCurrentIndex) */
    QMap<long, GRADEItembtn *> m_items; /* +0xd0 the 16 level buttons by index */
    int m_cur;                      /* +0xd4 the highlighted button */
    int m_prev;                     /* +0xd8 the button highlighted before */
    int m_col;                      /* +0xdc Up/Down: column of the highlight */
    int m_row;                      /* +0xe0 Up/Down: row of the highlight */
    QGridLayout *m_pLayout;         /* +0xe4 4x4 */
    QString m_picDir;               /* +0xe8 the picture directory */
};

#endif

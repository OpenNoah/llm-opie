#ifndef DMSTANGRAMDLG_H
#define DMSTANGRAMDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qdialog.h>

class DMSTangram;
class QKeyEvent;
class QWidget;

class DMSTangramDlg : public QDialog
{
    Q_OBJECT
public:
    DMSTangramDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSTangramDlg();
    virtual void keyPressEvent(QKeyEvent *);

    static DMSTangramDlg *currentObj;    // 4 bytes

public slots:
    void SelfKilled();

public:
    DMSTangram *            m_168;
};

#endif

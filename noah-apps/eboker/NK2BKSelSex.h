#ifndef NK2BKSELSEX_H
#define NK2BKSELSEX_H

#include <qbuttongroup.h>
#include "NK2BKDefine.h"

// vendor quirk: the signal has a long and "INT32" in its name, see NK2BKAMEdit.h
#ifdef __mips__
#define INT32 long
#else
#define INT32 int
#endif

class QHBoxLayout;
class QRadioButton;
class QVBoxLayout;

class NK2BKSelSex : public QButtonGroup
{
    Q_OBJECT
public:
    NK2BKSelSex(QWidget *parent = 0, const char *name = 0);
    ~NK2BKSelSex();

    bool edited() const;
    void setEdited(bool edited);

signals:
    void PE_ReturnPress(INT32 key);

private slots:
    void toSetFocus(int id);

protected:
    bool eventFilter(QObject *o, QEvent *e);

private:
    bool m_edited;
    QRadioButton *m_man;
    QRadioButton *m_woman;
    QHBoxLayout *m_btnLayout;
    QVBoxLayout *m_layout;
};

#endif

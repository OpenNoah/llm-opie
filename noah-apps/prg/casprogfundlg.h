#ifndef CASPROGFUNDLG_H
#define CASPROGFUNDLG_H

#include <qstring.h>

#include "nmqdialog.h"

class QFrame;

// Ten lists with the names of functions; the chosen one is m_text.
class CASProgFunDlg : public NMQDialog
{
    Q_OBJECT
public:
    CASProgFunDlg(QWidget *parent = 0, const char *name = 0, bool modal = true, int f = 0, bool hasTaskBar = false,
                  bool chinese = false);
    ~CASProgFunDlg();

    void initUI(bool chinese);

public slots:
    void InputClicked(QString);

private:
    QFrame *m_function;     // +212
public:
    QString m_text;         // +216
};

#endif // CASPROGFUNDLG_H

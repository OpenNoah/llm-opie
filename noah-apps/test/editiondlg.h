#ifndef EDITIONDLG_H
#define EDITIONDLG_H
#include "nmqdialog.h"
#include <qstring.h>

class QLabel;
class QGridLayout;
class QHBoxLayout;

class EditionDlg : public NMQDialog
{
    Q_OBJECT
public:
    EditionDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~EditionDlg();

protected:
    void readTestItems();

private:
    QString m_software;
    QString m_unused;           // RE: never set
    QString m_data;
    QLabel *m_softwareName;
    QLabel *m_softwareText;
    QLabel *m_dataName;
    QLabel *m_dataText;
    QGridLayout *m_grid;
    QHBoxLayout *m_layout;
};

#endif

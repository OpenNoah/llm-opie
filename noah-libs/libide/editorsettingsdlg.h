#ifndef EDITORSETTINGSDLG_H
#define EDITORSETTINGSDLG_H

#include <nmqdialog.h>
#include <qcombobox.h>

class EditorSettingsDlg : public NMQDialog
{
    Q_OBJECT
public:
    EditorSettingsDlg( QWidget *parent = 0, const char *name = 0 );
    int exec();

public slots:
    void verify();
public:
    QComboBox *m_fontSize;
};

#endif

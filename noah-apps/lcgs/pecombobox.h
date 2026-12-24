#ifndef PECOMBOBOX_H
#define PECOMBOBOX_H

#include <qcombobox.h>

// A choice of a record.
class PEComboBox : public QComboBox
{
    Q_OBJECT
public:
    PEComboBox(QWidget *parent = 0, const char *name = 0);      // not used
    PEComboBox(bool rw, QWidget *parent = 0, const char *name = 0);
    ~PEComboBox();

    void setEdited(bool edited);
    bool edited() const;

private slots:
    void toSetEdited();

signals:
    void PE_ReturnPress(INT32 key);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    bool m_edited;
};

#endif

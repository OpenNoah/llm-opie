#ifndef PELINEEDITPIC_H
#define PELINEEDITPIC_H

#include <qcombobox.h>

// The picture of a card: a choice between no picture and another one.
class PELineEditPic : public QComboBox
{
    Q_OBJECT
public:
    PELineEditPic(QWidget *parent = 0, const char *name = 0);       // not used
    PELineEditPic(bool rw, QWidget *parent = 0, const char *name = 0);
    ~PELineEditPic();

    void setEdited(bool edited);
    bool edited() const;

signals:
    void PE_ReturnPress(INT32 key);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    bool m_edited;
};

#endif

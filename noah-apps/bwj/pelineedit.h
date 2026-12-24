#ifndef PELINEEDIT_H
#define PELINEEDIT_H

#include <qlineedit.h>

// One line of a record.
class PELineEdit : public QLineEdit
{
    Q_OBJECT
public:
    PELineEdit(QWidget *parent = 0, const char *name = 0);
    PELineEdit(const QString &text, QWidget *parent = 0, const char *name = 0);     // not used
    ~PELineEdit();

    bool invalidedContent();
    void setInvalidedText(const QString &text);         // not used

public slots:
    void setInvalidedContent(bool b);
    void tosetInvalidedContent();

signals:
    void PE_ReturnPress(INT32 key);

protected:
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);

private:
    bool m_focus;
    bool m_invalid;         // shows m_hint, not a text of the user
    QString m_hint;         // always "" here
};

#endif

/*
 * NMLineEdit -- line edit of the NoMobile UI with a placeholder comment (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QLineEdit (no signals or slots: moc generates
 * only the class-name metadata) that shows its comment, wrapped in '<' and '>', as the text
 * while it is unfocused and empty. The comment string is at +0xcc and the shown flag at +0xd0.
 */
#ifndef NM_LINE_EDIT_H
#define NM_LINE_EDIT_H

#include <qlineedit.h>
#include <qstring.h>

class NMLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NMLineEdit( QWidget *parent, const char *name );
    ~NMLineEdit();

    QString comment() const;
    QString text() const;
    void setComment( const QString & );

protected:
    void mousePressEvent( QMouseEvent * );
    void focusInEvent( QFocusEvent * );
    void focusOutEvent( QFocusEvent * );

private:
    QString m_comment;      // +0xcc: the comment, wrapped as "<comment>"
    bool m_showComment;     // +0xd0: the comment is the displayed text
};

#endif // NM_LINE_EDIT_H

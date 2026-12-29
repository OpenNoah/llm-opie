#ifndef NSSFILLLINEEDIT_H
#define NSSFILLLINEEDIT_H

#include <qframe.h>
#include "NSSBaseLineEdit.h"

class NSSPushButton;

// A gap in the text: the word and a button that deletes a letter.
class NSSFillLineEdit : public QFrame
{
    Q_OBJECT
public:
    NSSFillLineEdit( QWidget *parent );
    ~NSSFillLineEdit();

    virtual void setEnabled( bool on );
    void setFocus( bool on );
    void setFrameColor( const QColor &color );
    void setTextColor( const QColor &color );
    void setText( const QString &text );
    QString text();
    void hideConnect();
    void showConnect();

    NSSBaseLineEdit *m_pEdit;
    NSSPushButton   *m_pDelete;

signals:
    void clicked();
    void lineClicked();
    void changeClicked();

public slots:
    void keyChanged( const QString &text );

private:
    void initUI();
};

#endif

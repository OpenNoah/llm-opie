// NSpinBox: a spin box that shows two digits.
// SpinBoxEdit: a line edit with an up and a down button, after Qt 2.3's QSpinBox.
#ifndef NSPINBOX_H
#define NSPINBOX_H

#include <qframe.h>
#include <qspinbox.h>

class QLineEdit;
class QPushButton;

class SpinBoxEdit : public QFrame
{
    Q_OBJECT
public:
    SpinBoxEdit( QWidget *parent = 0, char *name = 0 );
    ~SpinBoxEdit();
    QSize sizeHint() const;
    QSizePolicy sizePolicy() const;

signals:
    void UpOrDown( bool up );

protected:
    void resizeEvent( QResizeEvent *e );
    void styleChange( QStyle &old );

    QPushButton *m_up;
    QPushButton *m_down;
    QLineEdit *m_edit;

private slots:
    void UpActivated();
    void DownActivated();

private:
    void init();
    void arrangeWidgets();
    void updateButtonSymbols();
};

class NSpinBox : public QSpinBox
{
    Q_OBJECT
public:
    NSpinBox( QWidget *parent = 0, const char *name = 0 );
    NSpinBox( int min, int max, int step, QWidget *parent = 0, const char *name = 0 );
    ~NSpinBox();
    QLineEdit *LineEditor() const;

protected:
    QString mapValueToText( int value );
};

#endif

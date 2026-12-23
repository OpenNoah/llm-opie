/*
 * nmphoneticedit.h: libNMPhoneticEdit, an input line for phonetics with its
 * on-screen keyboard. The library is not reconstructed: declarations from
 * its symbols, sizes from the operator new calls in userdic (464 and 184
 * bytes). Parameter names and the members' layout are not known.
 */
#ifndef NMPHONETICEDIT_H
#define NMPHONETICEDIT_H

#include <qwidget.h>
#include <qlineedit.h>

/* The input line. Its phonetics are bytes 33..78, one per sign. */
class NMPhoneticInput : public QLineEdit
{
    Q_OBJECT
public:
    NMPhoneticInput(QWidget *parent, const char *name = 0);
    ~NMPhoneticInput();
    void initContent(const char *phonetics);
    QString getText();
    void delChar(int);

public slots:
    void receiveMessage(int);

signals:
    void getFocus();
    void loseFocus();

protected:
    bool event(QEvent *);

private:
    char m_data[260];
};

/* The keyboard. */
class NMPhoneDsp : public QWidget
{
    Q_OBJECT
public:
    NMPhoneDsp(QWidget *parent, const char *name = 0);
    ~NMPhoneDsp();
    QRect getRect(int);
    int position(int, int);

signals:
    void sendMessage(int);

protected:
    bool event(QEvent *);
    void showEvent(QShowEvent *);
    void paintEvent(QPaintEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);

private:
    char m_data[28];
};

#endif

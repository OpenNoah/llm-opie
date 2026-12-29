// The line where the user writes, with the button to send
#ifndef RTXINPUTPANEL_H
#define RTXINPUTPANEL_H

#include <qmultilineedit.h>
#include <qwidget.h>

class NK2StyleButton;

class RTXMultiLineEdit : public QMultiLineEdit
{
    Q_OBJECT
public:
    RTXMultiLineEdit(QWidget *parent = 0, const char *name = 0);

protected:
    void keyPressEvent(QKeyEvent *e);
};

class RTXInputPanel : public QWidget
{
    Q_OBJECT
public:
    RTXInputPanel(QWidget *parent = 0, const char *name = 0);
    ~RTXInputPanel();

    QString text();
    void clear();
#ifdef NOAH_HOST_PORT
    void send() { procSendClicked(); }
#endif

public slots:
    void insert(QString text);
    void setFontColor(int color);
    void setFontSize(int size);
    void setFontName(QString name);

signals:
    void sendMSG(QString text);

protected:
    void resizeEvent(QResizeEvent *e);

private slots:
    void procSendClicked();

private:
    void initUI();

    RTXMultiLineEdit *m_edit;
    NK2StyleButton *m_send;
};

#endif

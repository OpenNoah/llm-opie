#ifndef NK2RATESET_H
#define NK2RATESET_H

#include <nmqdialog.h>

class NK2RateSetWidget;
class QMessageBox;

extern int m_saveFalg;          // a rate was edited

// 汇率设置: the rates against the dollar.
class NK2RateSet : public NMQDialog
{
    Q_OBJECT
public:
    NK2RateSet(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~NK2RateSet();

public slots:
    void defaultExchangeRate();
    void saveExchangeRate();
    int ifSaveExchangeRate();
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    int GetButtonWidth(WindowDecorationInterface::Button b);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    void paintEvent(QPaintEvent *e);

signals:
    void sendSignalClearExchangeRate();

protected:
    void closeEvent(QCloseEvent *e);
    void timerEvent(QTimerEvent *e);

private:
    NK2RateSetWidget *m_widget;
    QMessageBox *m_message;
};

#endif

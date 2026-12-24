#ifndef NK2RATECONVERT_H
#define NK2RATECONVERT_H

#include <nmqmainwindow.h>

class NK2RateWidget;

// The window of 汇率换算.
class NK2RateConvert : public NMQMainWindow
{
    Q_OBJECT
public:
    NK2RateConvert(QWidget *parent = 0, const char *name = 0, WFlags f = WType_TopLevel, bool hasTaskBar = false);
    ~NK2RateConvert();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    int GetButtonWidth(WindowDecorationInterface::Button b);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

public slots:
    void setExchangeRate();
    void clearExchangeRate();

protected:
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    bool m_settings;            // always false
    NK2RateWidget *m_widget;
};

#endif

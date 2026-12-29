// Four buttons: font, faces, send a file, full screen
#ifndef RTXTOOLPANEL_H
#define RTXTOOLPANEL_H

#include <qwidget.h>

class NK2SkinButton;

class RTXToolPanel : public QWidget
{
    Q_OBJECT
public:
    RTXToolPanel(QWidget *parent = 0, const char *name = 0);
    ~RTXToolPanel();

    void setToolButton(int no, NK2SkinButton *button);

public slots:
    void procToolButtonClicked();

signals:
    void clicked(int no);

protected:
    void resizeEvent(QResizeEvent *e);

private:
    void initUI();
    void relayout();

    NK2SkinButton *m_buttons[4];
};

#endif

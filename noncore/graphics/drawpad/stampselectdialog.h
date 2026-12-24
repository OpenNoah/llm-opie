#ifndef STAMPSELECTDIALOG_H
#define STAMPSELECTDIALOG_H

// np1501: one of 18 stamps

#include <nmqdialog.h>

#include <qframe.h>
#include <qstring.h>

class QGridLayout;
class QPushButton;

class StampPanelButton : public QFrame
{
    Q_OBJECT

public:
    StampPanelButton(const QString& stamp, QWidget* parent = 0, const char* name = 0);
    ~StampPanelButton();

    void setActive(bool active);

signals:
    void selected(const QString& stamp);

protected:
    void enterEvent(QEvent* e);
    void leaveEvent(QEvent* e);
    void paintEvent(QPaintEvent* e);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);

private:
    QString m_stamp;
    bool m_active;
};

class StampSelectDialog : public NMQDialog
{
    Q_OBJECT

public:
    StampSelectDialog(QWidget* parent = 0, const char* name = 0);
    ~StampSelectDialog();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);

signals:
    void stampSelected(const QString& stamp);

protected slots:
    void buttonSelected(const QString& stamp);
    void enterBtnClicked();

private:
    void addStamp(const QString& stamp, int row, int col);

    QString m_stamp;
    QWidget* m_pStamps;
    QGridLayout* m_pGrid;
    QPushButton* m_pEnterBtn;
    QPushButton* m_pCancelBtn;
    StampPanelButton* m_pButton;
};

#endif // STAMPSELECTDIALOG_H

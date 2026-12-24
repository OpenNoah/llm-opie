// One password: its name and the buttons to set, delete or change it.
#ifndef ITEMWIDGET_H
#define ITEMWIDGET_H

#include <qwidget.h>

class NMPushButton;
class QHBoxLayout;
class QLabel;
class settingWidget;

class itemWidget : public QWidget
{
    Q_OBJECT
public:
    // type: 2 * kind + 1 if a password is set
    itemWidget( const char *title, int type, QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~itemWidget();
    // Not used. RE: the binary has no name for it
    void setTitle( const QString &title );

signals:
    void signalNewWidget( int );
    void signalProcessPsw( int, QString, QString, QString );

public slots:
    void slotnewEditWidget( int type );
    void slotDelClicked();
    void slotNewClicked();
    void slotModifyClicked();
    void slotProcessPsw( int type, QString old, QString password, QString password2 );

private:
    void initialize();

    NMPushButton *m_new;
    NMPushButton *m_delete;
    NMPushButton *m_modify;
    QString m_title;
    QLabel *m_label;
    QHBoxLayout *m_layout;
    int m_set;
    int m_kind;
    settingWidget *m_setting;
};

#endif

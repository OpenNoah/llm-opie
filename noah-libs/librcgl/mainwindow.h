// The main window of the diary.
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <nmqdialog.h>

class QComboBox;
class QHBoxLayout;
class QLabel;
class QVBoxLayout;
class RecordList;

class MainWindow : public NMQDialog
{
    Q_OBJECT
public:
    MainWindow( QWidget *parent = 0, const char *name = 0, bool modal = FALSE );
    ~MainWindow();

public slots:
    void toEditRecord();
    void toPreviewRecord();
    void deleteOneRecord();
    void addRecord();
    void listRecord( int mode );
    void findRecord();
    void deleteRecordRcgl();

protected:
    void keyPressEvent( QKeyEvent *e );
    QImage GetButtonImage( WindowDecorationInterface::Button b, int state ) const;
    void ButtonClicked( WindowDecorationInterface::Button b );
    QString GetButtonTip( WindowDecorationInterface::Button b );

private:
    void createChildWidget();
    void layoutChildWidget();
    void editRecord( bool edit );
    void setCurrentItem( long index );
    int createChildWindow( unsigned int id, bool edit, QString caption );

    QLabel *m_modeLabel;
    QComboBox *m_mode;
    QLabel *m_today;
    RecordList *m_list;
    QHBoxLayout *m_top;
    QVBoxLayout *m_layout;
    QLabel *m_deleting;
    bool m_busy;
};

#endif

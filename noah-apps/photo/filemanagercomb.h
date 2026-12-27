#ifndef FILEMANAGERCOMB_H
#define FILEMANAGERCOMB_H

#include <qcombobox.h>

class FileManagerBtn;
class QLabel;

/* The line with the directory */
class FileManagerComb : public QComboBox
{
    Q_OBJECT
public:
    FileManagerComb(QWidget *parent);
    ~FileManagerComb();


public slots:
    void openDirList();
    void dispText(QString text);

signals:
    void dispDirList(QString);

protected:
    void resizeEvent(QResizeEvent *);


private:
    QString convertDirText(QString text);

    FileManagerBtn *folder;
    FileManagerBtn *pulldown;
    QLabel *frame;
    QLabel *text;
    QString dir;
};

#endif

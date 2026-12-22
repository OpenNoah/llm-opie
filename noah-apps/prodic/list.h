/*
 * list.h: NETList, the start window of prodic (专业词典): the subject
 * dictionaries (*.dic files) on the device and the memory card. A tap opens
 * the query window on one.
 *
 * Reconstructed from the vendor binary (sizeof 0xd0); the member names are
 * ours.
 */
#ifndef LIST_H
#define LIST_H

#include <qevent.h>
#include <nmqwidget.h>

class QListBoxItem;
class MapStrListBox;
class NETQueryMain;

class NETList : public NMQWidget
{
    Q_OBJECT
public:
    NETList(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NETList();

    void SearchFilesRun(const char *dir);
    void showQueryMain(QString path, QString name);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString refresh) const;

    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;

public slots:
    void addFileToList(QString file);
    void procClicked(QListBoxItem *item);
    void slot_init();
    void updateList();
    void slot_close();

protected:
    bool event(QEvent *e);

private:
    MapStrListBox *m_pList;         /* +0xc8 */
    NETQueryMain *m_pQueryMain;     /* +0xcc */
};

#endif

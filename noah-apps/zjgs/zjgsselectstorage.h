/*
 * zjgsselectstorage.h: ZJGSSelectStorage, the first window: source of the sentences and background.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSSELECTSTORAGE_H
#define ZJGSSELECTSTORAGE_H

#include <qstring.h>
#include <nmqwidget.h>
#include <sqlite3.h>

class QLabel;
class QComboBox;
class QPushButton;
class ZJGSSelect;
class ZJGSSelectJzsx;

class ZJGSSelectStorage : public NMQWidget
{
    Q_OBJECT
public:
    ZJGSSelectStorage(QWidget *parent = 0, const char *name = 0);
    ~ZJGSSelectStorage();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void OkClick();

private:
    void createWidget();
    void initTTSEngine();
    void FinalTTSEngine();
    void openDB();
    QString readDataFromDB();
    QString &compareSentence(QString &all, const QString &s);
    void splitGroup(QString all);

    QComboBox *m_pBackground;               /* +200 */
    QComboBox *m_pStorage;                  /* +204 */
    QLabel *m_pLabelStorage;                /* +208 */
    QLabel *m_pLabelBackground;             /* +212 */
    QPushButton *m_pOk;                     /* +216 */
    QPushButton *m_pCancel;                 /* +220 */
    ZJGSSelect *m_pSelect;                  /* +224 */
    ZJGSSelectJzsx *m_pSelectJzsx;          /* +228 */
    sqlite3 *m_db;                          /* +232 */
    int m_groups;                           /* +236 */
    int m_count;                            /* +240 */
    bool m_ok;                              /* +244 FALSE: the user's sentences could not be read once (vendor: for good) */
};

#endif

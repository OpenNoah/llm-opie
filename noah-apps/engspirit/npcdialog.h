/*
 * npcdialog.h: NpcDialog, the speech bubble of a non-player character
 * (name, head picture and the NPC's words from /mnt/Data/pe/ini/npcs.ini,
 * paged four lines at a time). Vendor TU 0x611710..0x613ce8, moc TU
 * 0x6b1a40..0x6b2128.
 */
#ifndef NPCDIALOG_H
#define NPCDIALOG_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qdialog.h>
#include <qstring.h>
#include <qstringlist.h>

/* size 188 */
class NpcDialog : public QDialog
{
    Q_OBJECT
public:
    NpcDialog(int npc_id, QWidget *parent, const char *name);
    ~NpcDialog();
    void PaintUI();
protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
public slots:
    void btn_quit();
    void showNextIconsTimers();
private:
    QString npc_name;               /* +0xa8 */
    QStringList lines;              /* +0xac the words, wrapped */
    int top_line;                   /* +0xb0 first line shown */
    QString head_png;               /* +0xb4 head picture name */
    int tick;                       /* +0xb8 blinks the "next" button */
};

#endif

/* vlnmfilebrowser.h -- NMFileBrowser / NMFileItem (libnmui) as VLE
 * uses them. Only createTuPian calls them, so this is included by
 * vlecanvasview.cpp alone; putting it in vldeps.h perturbs codegen in
 * the other TUs (notes 16 §78). The full rmanager copy is in
 * noah-apps/rmanager.
 *
 * NMFileBrowser is 260 B (operator new(0x104)). NMFileItem keeps its
 * QFileInfo at +36, read through the inline getFilePath(). */
#ifndef VLNMFILEBROWSER_H
#define VLNMFILEBROWSER_H

#include <nmqdialog.h>
#include <qlistview.h>
#include <qfileinfo.h>

class NMFileBrowser : public NMQDialog
{
public:
    NMFileBrowser(QWidget* parent = 0, const char* name = 0,
                  bool modal = FALSE, WFlags f = 0);
    ~NMFileBrowser();
    void setMultiSelection(bool enable);
    void setNameFilter(const QString& nameFilter);
    QListViewItem* selectedItem() const;
    void setDir(const QString& dir);
    void changeCaption(const QString&);

private:
#if !defined(__LP64__) && !defined(_WIN64)
    int m_pad212[12];   /* +212..+259, libnmui's own members */
#else
    QString m_fileToCopy;
    void*   m_ptr216[9];
    bool    m_flags252[4];
    void*   m_cardChannel;
#endif
};

class NMFileItem : public QListViewItem
{
public:
    QString getFilePath() { return fileInfo.filePath(); }

private:
    QFileInfo fileInfo;   /* +36 */
};

#endif /* VLNMFILEBROWSER_H */

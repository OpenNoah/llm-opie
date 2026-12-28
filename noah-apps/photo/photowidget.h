#ifndef PHOTOWIDGET_H
#define PHOTOWIDGET_H

#include <qmap.h>
#include <qstringlist.h>
#include <nmqdialog.h>

class FileManagerComb;
class ImageMoreViewer;
class ImageSetDialog;
class ImageViewer;
class NMFileBrowser;
class PHOTOWaiting;
class PhotoScreen;
class QIconView;
class QIconViewItem;
class QScrollBar;
class QTimer;

/* The main window: six small pictures a page */
class PhotoWidget : public NMQDialog
{
    Q_OBJECT
public:
    PhotoWidget(const QString &dir);
    ~PhotoWidget();

    void ButtonClicked(WindowDecorationInterface::Button);
    QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button);

public slots:
    void AutoSearchFile();
    void DeleteAllLesson(const char *path);
    void deleteAllFile();
    void DeleteFile();
    void modifyInArtist();
    void PictureView(QIconViewItem *);
    void MorePictureView();
    void SetDestopBackGroundPixmap(int mode);
    void SetDestop();
    void procTimeOut();
    void procAddTimeOut();
    void setViewMode();
    void OpenImageFile(QString path);
    void endOpenFile();
    void StopPlayMp3();
    void procScrollBar(int value);
    void NewFileAdd();
    void refreshDirText();

protected:
    bool eventFilter(QObject *, QEvent *);
    void closeEvent(QCloseEvent *);
#ifdef NOAH_HOST_PORT
    void resizeEvent(QResizeEvent *);
#endif

private:
    void selectItem(int index);
    void removeTmpImages();
    void addIcon(const QString &name, const char *file);
    void StopPlaySliter(bool on);
    void SearchingLesson();
    QString analyzeImage(QString &path);
    void ClearTmpImage();
    void PlayMusicFile();
    void EffectPlaySlider();
    void AddPageIcon();

#ifdef NOAH_HOST_PORT
    int columns() const;                // as many small pictures as fit
    int perPage() const;
    void setPages();
    QPixmap thumbnail(const QString &path);
    QMap<QString, QPixmap> thumbnails;
    PhotoScreen *screen;
    int shownPerPage;
#endif
    bool viewing;                       // a picture is being opened
    int gradation;
    int effect;
    int unused;
    int timeSec;
    int bgMusic;
    QString musicFile;
    QStringList newFiles;
    int unused1;
    QIconView *icons;
    FileManagerComb *dirText;
    int unused2;
    ImageViewer *viewer;
    ImageMoreViewer *moreViewer;
    ImageSetDialog *setDialog;
    QMap<int, QString> *pictures;       // number: path
    NMFileBrowser *browser;
    QScrollBar *bar;
    PHOTOWaiting *waiting;
    int desktopMode;
    int mp3Ready;
    bool busy;
    bool playing;
    QTimer *playTimer;
    QTimer *addTimer;
    QString imageKey;
    QString filename;
    int first;                          // number of the first picture of the page
    unsigned char buffer[0x80000];      // the picture shown, 32 bits a pixel
    int unused3;
    QString current;
    int unused4;
};

#endif

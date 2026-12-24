#ifndef NK2ARTIST_H
#define NK2ARTIST_H

// np1501: the main window: title buttons, the tools on the left (NK2ArtistTool) and the drawing (DrawPad)

#include "nmqwidget.h"

#include <qcolor.h>
#include <qstring.h>

class DrawPad;
class NK2ArtistTool;
class NMFileBrowser;

class NK2Artist : public NMQWidget
{
    Q_OBJECT

public:
    NK2Artist(QWidget* parent = 0, const char* name = 0);
    NK2Artist(QString fileName, QWidget* parent = 0, const char* name = 0);
    ~NK2Artist();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

    bool eventFilter(QObject* o, QEvent* e);

public slots:
    void dispStampSelectDlg();
    void dispColorSelectDlg();
    void savefileDialog();
    void endSaveFileDialog(QString& name);
    void openFileDialog();
    void endOpenFileDialog();
    void setStampName(const QString& name);
    void reDispalyColor();

signals:
    void setPainterColor(const QColor& color);
    void sendPasteSignal();
    void sendCutSignal();
    void sendCopySignal();
    void sendSaveSignal(const QString& fileName);
    void sendNewSignal();
    void sendloadSignal(const QString& fileName);
    void sendStampSignal(const QString& name);
    void sendColorSignal(const QColor& color);

protected:
    void closeEvent(QCloseEvent* e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent* e);
#endif

private:
    void initUI();

    NK2ArtistTool* m_pTool;
    DrawPad* m_pDrawPad;
    QColor m_color;
    QString m_stampName;
    NMFileBrowser* m_pFileBrowser;
};

#endif // NK2ARTIST_H

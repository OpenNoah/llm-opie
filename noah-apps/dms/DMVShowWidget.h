// DMVShowWidget: a page of a package, an XML file with four texts (question, analysis,
// solution, how to operate) and the drawing or the table that belongs to them.
#ifndef DMVSHOWWIDGET_H
#define DMVSHOWWIDGET_H

#include "nmqwidget.h"
#include <qstring.h>
#include <qmap.h>
#include "dmspublic.h"

class QDomDocument;
class QPushButton;
class QTabWidget;
class QTextView;
class DMVParseISO9660;
class MainWindow;

class DMVShowWidget : public NMQWidget
{
    Q_OBJECT
public:
    // A page of a package: package, directory and XML file.
    DMVShowWidget(QString packageName, QString dir, QString xmlFile, QWidget *parent = 0,
                  const char *name = 0, WFlags f = 0);
    // A page in the current directory. The tags are not used.
    DMVShowWidget(QMap<QString, QString> &tags, QString xmlFile, QWidget *parent = 0,
                  const char *name = 0, WFlags f = 0);
    ~DMVShowWidget();
    void setXMLFile(QString xmlFile);

    // Left with the button or Escape, not with the window's close button.
    bool isBack() const { return m_back; }

public slots:
    void clickedSyncBtn();
    void clickedParseBtn();
    void clickedExtraBtn();
    void clickedOperBtn();
    void clickedEnterBtn();
    void loadWidgetUI();
    void loadWidgetListUI(QString packageName, QString dir);
    void closeDMSWindow();
    void setWidgetFocus(QWidget *page);

signals:
    void signalClose();

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void closeEvent(QCloseEvent *e);
    QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    void initUI();
    void loadXMLFile(QString xmlFile);
    QString getNodeText(QDomDocument &doc, QString tag);
    QString dealHtmlSubSup(QString html);
    QString string2img(QString text, QString dir, int sup);

    QPushButton *m_syncBtn;     // these four are never made
    QPushButton *m_parseBtn;
    QPushButton *m_extraBtn;
    QPushButton *m_operBtn;
    QPushButton *m_enterBtn;
    bool m_back;
    bool m_showEnterBtn;
    QString m_xmlFile;
    DMVParseISO9660 *m_parse;
    MainWindow *m_dmsWindow;
    QString m_rowId;
    QString m_dmsId;
    QString m_title;
    QString m_kp;
    QString m_question;
    QString m_analysis;
    QString m_solution;
    QString m_operation;
    QTabWidget *m_tab;
    QTextView *m_questionView;
    QTextView *m_analysisView;
    QTextView *m_solutionView;
    QTextView *m_operationView;
    QWidget *m_questionPage;
    QWidget *m_analysisPage;
    QWidget *m_solutionPage;
    QWidget *m_operationPage;
};

#endif

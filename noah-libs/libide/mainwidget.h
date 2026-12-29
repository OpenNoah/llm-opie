#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <stdlib.h>
#include <nmqdialog.h>
#include <qdir.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qpopupmenu.h>
#include "buildmgr.h"
#include "custtoolmgr.h"
#include "idedoc.h"
#include "idemain.h"
#include "ideproj.h"
#include "nmdialogs.h"
#include "ideglobal.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

class MainWidget : public NMQDialog
{
    Q_OBJECT
public:
    MainWidget( QWidget *parent = 0, const char *name = 0 );
    ~MainWidget();

    void showLastProj();
    int openProject( const QString &file );
    void fileOpen( const QString &file );

    QImage GetButtonImage( WindowDecorationInterface::Button, int state ) const;
    QString GetButtonTip( WindowDecorationInterface::Button );
    void ButtonClicked( WindowDecorationInterface::Button );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button );
    int GetButtonWidth( WindowDecorationInterface::Button );

protected:
    void closeEvent( QCloseEvent * );

private slots:
    void fileNewDlg();
    void fileOpenDlg();
    void fileSaveAsDlg();
    void projAddFileDlg();
    void projOpenDlg();
    void projNewCDlg();
    void projNewCPPDlg();
    void projNewCPP();
    void projNewC();

public slots:
    int fileNew();
    void fileOpen();
    void fileSave();
    void fileSaveAs();
    void fileClose();
    void fileSaveAll();
    void fileCloseAll();
    void newcFile();
    void newcppFile();
    void newhFile();
    void newFile( QString ext );
    void redo();
    void undo();
    void editUppercase();
    void editLowercase();
    void editGotoLine();
    void editFind();
    void viewBuildWnd();
    void viewHex();
    void viewBigEdit();
    void viewStatusBar();
    void viewNext();
    void viewPrev();
    void toolsCust1();
    void toolsCust2();
    void toolsCust3();
    void toolsCust4();
    void toolsCust5();
    void toolsCust6();
    void toolsCust7();
    void toolsCust8();
    void toolsKill();
    void projNew( QString lang );
    void projOpen();
    void projAddFile();
    void projAddNewFile();
    void projRemFile();
    void projSave();
    QString projSaveAs( QString &file );
    void projClose();
    void projBuild();
    void projSrcTar();
    void projIPKG();
    void projConfig();
    void cppCompile();
    void cppMake();
    void cppClean();
    void cppBiuld();
    void run();
    void oneKeyRun();
    void javaCompile();
    void javaExecute();
    void javaExecuteApplet();
    void javaDebug();
    void javaJNI();
    void settingEditor();
    void settingGlobal();
    void settingCustTools();
    void helpAbout();
    void srcSelChanged( QListViewItem *item );
    void docModified();
    void updateLine( int line, int col );
    void compileDone();
    void makeDone();
    void cmdDone();
    void onEnter();

private:
    void createPopupMenu();
    void showDoc();
    void fileSave( const QString &file );
    void getAbsPath( QString &file );
    int initCustTools();
    void toolsCust( uint n );
    QString getHPLinkData();
    void showBuildWnd( bool show );
    void enableBuildTools( bool enable );
    void enableCppTools( bool enable );
    void enableJavaTools( bool enable );
    void enableProjectTools( bool enable );
    void enableFileTools( bool enable );
    void enableEditTools( bool enable );
    void enableCustTools( bool enable );
    void setTitle( QString name );
    void setTitle();
    void makeSureOtherCfg();

    // What the rest of the class needs of the menus and dialogs
    class MainWidgetData
    {
    public:
        MainWidgetData()
        {
            m_fileMenu = 0;
            m_projMenu = 0;
            m_editMenu = 0;
            m_cppMenu = 0;
            m_setMenu = 0;
            m_save = 0;
            m_open = 0;
            m_reserved = 0;
            m_addToProj = false;
        }
        bool makeSureWorkDir()
        {
#ifdef NOAH_HOST_PORT
            return noahMakeDirs( g_ide_work_path ) != 0 || noahMakeDirs( g_ide_cfg_path + "conf/" ) != 0;
#else
            QDir dir = QDir::root();
            if ( system( GBK->fromUnicode( "mkdir -p " + g_ide_work_path ) ) != 0 )
                system( GBK->fromUnicode( "mkdir -p " + g_ide_work_path + "tmp/" ) );
            return system( GBK->fromUnicode( "mkdir -p " + g_ide_cfg_path + "conf" + "/" ) ) != 0;
#endif
        }

        QPopupMenu *m_fileMenu;
        QPopupMenu *m_projMenu;
        QPopupMenu *m_editMenu;
        QPopupMenu *m_cppMenu;
        QPopupMenu *m_setMenu;
        QString m_file;
        NMFileBrowser *m_open;
        NMSaveFileDialog *m_save;
        QWidget *m_reserved;
        bool m_addToProj;       // the new file goes into the project
    };

    QString m_ideDir;
    uint m_toolCount;
    QPopupMenu *m_projectMenu;  // these two are never set
    QWidget *m_reserved;
    IdeMain *m_main;
    bool m_docOpen;
    bool m_projOpen;
    IdeDoc m_doc;               // the file in the editor
    IdeDocList *m_docs;
    BuildMgr *m_builder;
    IdeProj m_proj;
    QString m_tool;             // the command that runs
    QLabel *m_lineLabel;        // no widget has these two
    QLabel *m_colLabel;
    QWidget *m_reserved2[2];
    CustToolMgr m_custTools;
    QPopupMenu *m_toolMenu;
    MainWidgetData *m_data;
};

#endif

#include <stdlib.h>
#include <string.h>
#include <fstream>
#include <nmmessagedialog.h>
#include <qapplication.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpe/resource.h>
#include "aboutdlg.h"
#include "confmgr.h"
#include "custtooldlg.h"
#include "editorsettingsdlg.h"
#include "finddlg.h"
#include "globalsettingsdlg.h"
#include "gotolinedlg.h"
#include "hexview.h"
#include "ideglobal.h"
#include "inputcompileoptdlg.h"
#include "mainwidget.h"
#include "makemgr.h"
#include "projconfdlg.h"
#include "removefiledlg.h"
#include "srcgen.h"
#ifdef NOAH_HOST_PORT
#include "hostide.h"
#endif

using namespace std;

// The ten own buttons of the title bar, from WindowDecorationInterface::Button 4
static const int s_buttonInterval[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const int s_buttonWidth[10] = { 20, 20, 20, 20, 20, 31, 31, 31, 31, 31 };
static const char *const s_buttonTip[10] = { "Message Window", "Compile", "redo",    "undo", "Save",
                                             "Settings",       "Run",     "Edit",    "Project", "File" };

// Below its button: the title buttons keep their distance to the right edge
#ifdef NOAH_HOST_PORT
// A new file of a project goes into its folder
#define IDE_NEW_DIR ( m_projOpen ? m_proj.getPath() : g_ide_work_path )
#define IDE_OPTIONS_TITLE GBK->toUnicode( "编译参数" )
#define IDE_MENU_POS( x ) mapToGlobal( QPoint( width() - 320 + ( x ), 0 ) )
#else
#define IDE_NEW_DIR g_ide_work_path
#define IDE_OPTIONS_TITLE "Compiler Options"
#define IDE_MENU_POS( x ) QPoint( x, 26 )
#endif

MainWidget::MainWidget( QWidget *parent, const char *name )
    : NMQDialog( parent, name, true, 0, true )
{
    QFont f( font() );
    f.setPixelSize( 12 );
    setFont( f );
    m_docOpen = false;
    m_projOpen = false;
    m_tool = "";
    m_ideDir = g_ide_work_path;
    m_main = 0;
    m_builder = 0;
    m_docs = 0;
    m_reserved = 0;
    m_lineLabel = 0;
    m_projectMenu = 0;
    m_toolMenu = 0;
    m_toolCount = 0;
    m_data = new MainWidgetData;
    m_data->makeSureWorkDir();
    createPopupMenu();

    EditorConfMgr conf;
    if ( !conf.load() ) {
        conf.m_fontSize.setNum( 12 );
        conf.save();
    }
    makeSureOtherCfg();
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "vbox" );
    m_main = new IdeMain( this, "idemain", conf.m_fontSize.toInt() );
    layout->addWidget( m_main );
    showBuildWnd( false );
    m_builder = new BuildMgr( m_main->getBuild() );

    connect( m_main->m_docs, SIGNAL( clicked(QListViewItem*) ), this, SLOT( srcSelChanged(QListViewItem*) ) );
    connect( m_main->m_docs, SIGNAL( selectionChanged(QListViewItem*) ), this,
             SLOT( srcSelChanged(QListViewItem*) ) );
    connect( m_main->m_editor, SIGNAL( textChanged() ), this, SLOT( docModified() ) );
    connect( m_main->m_editor, SIGNAL( returnPressed() ), this, SLOT( onEnter() ) );
    connect( m_builder, SIGNAL( compileDone() ), this, SLOT( compileDone() ) );
    connect( m_builder, SIGNAL( makeDone() ), this, SLOT( makeDone() ) );
    connect( m_builder, SIGNAL( cmdDone() ), this, SLOT( cmdDone() ) );
    m_docs = new IdeDocList;
    enableProjectTools( false );
    enableBuildTools( false );
    enableFileTools( false );
    enableEditTools( false );
    SetCustomButtons( 11 );
}

void MainWidget::settingEditor()
{
    EditorSettingsDlg dlg( this, "ideeditorsetting" );
    if ( dlg.exec() == QDialog::Accepted ) {
        EditorConfMgr conf;
        conf.load();
        m_main->m_editor->setFontSize( conf.m_fontSize.toInt() );
    }
}

void MainWidget::ButtonClicked( WindowDecorationInterface::Button b )
{
    if ( b < 4 ) {
        NMTitleButtonsInterface::ButtonClicked( b );
        return;
    }
    switch ( (int)b ) {
    case 4:
        viewBigEdit();
        break;
    case 5:
        oneKeyRun();
        break;
    case 6:
        undo();
        break;
    case 7:
        redo();
        break;
    case 8:
        fileSaveAll();
        break;
    case 9:
        m_data->m_setMenu->exec( IDE_MENU_POS( 128 ) );
        break;
    case 10:
        m_data->m_cppMenu->exec( IDE_MENU_POS( 96 ) );
        break;
    case 11:
        m_data->m_editMenu->exec( IDE_MENU_POS( 64 ) );
        break;
    case 12:
        m_data->m_projMenu->exec( IDE_MENU_POS( 32 ) );
        break;
    case 13:
        m_data->m_fileMenu->exec( IDE_MENU_POS( 0 ) );
        break;
    default:
        NMTitleButtonsInterface::ButtonClicked( b );
        break;
    }
}

// "rm -rf" on the name of the source without its extension, in the directory of the source. The shell gets
// both without quotes. The name is empty for a file like ".c" ("rm -rf ;"); a space in it names other files,
// and if "cd" fails (space in the path) the command works in the directory of the program.
void MainWidget::oneKeyRun()
{
    if ( !m_docOpen && !m_projOpen )
        return;
    fileSaveAll();
    QString args( "" );
    InputCompileOptDlg dlg( tr( "Run parameters" ), this, "ideinputcompileopt" );
    if ( dlg.exec() != QDialog::Accepted )
        return;
    args = dlg.getOptions();
    QString command( "" );
    if ( m_projOpen ) {
        MakeMgr make;
        if ( m_proj.isAutoMake() ) {
            if ( !make.create( &m_proj ) ) {
                QMessageBox::warning( this, "Noah-IDE", tr( "Unable to generate makefile." ) );
                return;
            }
        }
        if ( !m_builder->hasMakefile( m_proj.getPath() ) ) {
            m_main->setBuildOutput( tr( "Unable to locate a makefile." ), false );
            return;
        }
#ifdef NOAH_HOST_PORT
        if ( !ideTerminal( m_proj.getPath(), "make clean && make && " + ideQuote( "./" + m_proj.getName() ) + " " + args ) )
            QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create command thread." ) );
        return;
#endif
        command = "cd " + m_proj.getPath() + "; embeddedkonsole \"make clean && make &&./" + m_proj.getName() + " " +
                  args + "\"";
    } else {
        QFileInfo info;
        info.setFile( m_doc.getPath() );
        QString ext = info.extension( false );
        QString compiler( "" );
        if ( ext == "cpp" || ext == "cc" || ext == "cxx" )
            compiler = "g++";
        else if ( ext == "c" )
            compiler = "gcc";
        else {
            QMessageBox::warning( this, "Noah-IDE", m_doc.getName() + tr( " is not compilable C or C++." ) );
            return;
        }
#ifdef NOAH_HOST_PORT
        // The compiler puts its result in the place of the old one. -lm: many of the examples calculate.
        const QString prog = ideQuote( "./" + info.baseName() );
        compiler += ideIsGbk( m_doc.getPath() ) ? " -finput-charset=GBK " : " ";
        if ( !ideTerminal( info.dirPath( true ), compiler + ideQuote( "./" + info.fileName() ) + " -o " + prog +
                                                     " -lm && " + prog + " " + args ) )
            QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create command thread." ) );
        return;
#endif
        command = "cd " + info.dirPath( true ) + "; embeddedkonsole \"rm -rf " + info.baseName() + ";" + compiler + " " +
                  m_doc.getPath() + " -o " + info.baseName() + ";./" + info.baseName() + " " + args + "\"";
    }
    if ( !m_builder->cmd( command ) ) {
        QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create command thread." ) );
        return;
    }
}

void MainWidget::javaCompile()
{
    QFileInfo info;
    if ( m_docOpen ) {
        info.setFile( m_doc.getPath() );
        if ( !( info.extension( false ) == "java" ) )
            QMessageBox::warning( this, "Noah-IDE", m_doc.getName() + tr( " is not compilable Java." ) );
        else {
            m_tool = "javac";
            showBuildWnd( true );
            m_main->setBuildOutput( tr( "Compiling " ) + m_doc.getName() + "...", false );
            if ( !m_builder->compile( m_doc.getPath(), "",
                                     QString( "-classpath " ) + "\"" + info.dirPath( true ) + "\"", IDE_JAVA ) )
                QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create compilation thread." ) );
            else {
                enableBuildTools( false );
                return;
            }
        }
    }
}

void MainWidget::javaDebug()
{
    QString command( "" );
    QString name( "" );
    QFileInfo info;
    command = "xterm -hold -e jdb -classpath ";
    m_tool = "jdb";
    if ( m_projOpen ) {
        command += m_proj.getPath() + " " + m_proj.getName();
        name = m_proj.getName();
    } else {
        info.setFile( m_doc.getPath() );
        command += info.dirPath( true ) + " " + info.baseName();
        info.baseName();
    }
    if ( !m_builder->cmd( command ) ) {
        QMessageBox::warning( this, "Noah-IDE", tr( "Unable to spawn Java debugging thread." ) );
    } else {
        showBuildWnd( true );
        m_main->setBuildOutput( tr( "Debugging " ) + name + "...", false );
        enableBuildTools( false );
        return;
    }
}

void MainWidget::projBuild()
{
    if ( m_docOpen )
        fileSaveAll();
    if ( m_proj.getLang() == "C" || m_proj.getLang() == "C++" )
        cppMake();
    else if ( m_proj.getLang() == "Java" ) {
        JMakeMgr make;
        make.create( &m_proj );
        m_tool = "javac";
        showBuildWnd( true );
        m_main->setBuildOutput( tr( "Building " ) + m_proj.getName() + "...", false );
        if ( m_builder->make( m_proj.getPath(), m_proj.getCopt(), IDE_JAVA ) )
            enableBuildTools( false );
        else
            QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create build thread." ) );
    }
}

void MainWidget::javaExecuteApplet()
{
    QString command( "" );
    QString html( "" );
    QString dir( "" );
    QString name( "" );
    QFileInfo info;
    command = "cd ";
    if ( m_projOpen ) {
        dir = m_proj.getPath();
        command += dir;
        name = m_proj.getName();
    } else {
        info.setFile( m_doc.getPath() );
        dir = info.dirPath( true );
        command += dir;
        name = info.baseName();
    }
    m_tool = "appletviewer";
    command += QString( "; xterm -e appletviewer " ) + name + ".html";
    html = QString( "<html>\n" ) + "<body>\n" + "<applet code=\"" + name +
           ".class\" width=\"500\" height=\"500\"></applet>\n" + "</body>\n" + "</html>\n";
    QString file = dir + "/" + name + ".html";
    SrcGen gen;
    gen.create( GBK->fromUnicode( file ), GBK->fromUnicode( html ) );
    if ( !m_builder->cmd( command ) ) {
        QMessageBox::warning( this, "Noah-IDE", tr( "Unable to spawn Java applet execution thread." ) );
        return;
    }
    showBuildWnd( true );
    m_main->setBuildOutput( tr( "Executing " ) + name + "...", false );
    enableBuildTools( false );
}

void MainWidget::cppCompile()
{
    QFileInfo info;
    QString ext( "" );
    if ( m_docOpen ) {
        QString options( "" );
        InputCompileOptDlg dlg( IDE_OPTIONS_TITLE, this, "ideinputcompileopt" );
        if ( dlg.exec() != QDialog::Accepted )
            return;
        uint type;
        options = dlg.getOptions();
        info.setFile( m_doc.getPath() );
        ext = info.extension( false );
        if ( ext == "cpp" || ext == "cc" || ext == "cxx" )
            type = IDE_CPP;
        else if ( ext == "c" )
            type = IDE_C;
        else {
            QMessageBox::warning( this, "Noah-IDE", m_doc.getName() + tr( " is not compilable C or C++." ) );
            return;
        }
        m_tool = "gcc";
        showBuildWnd( true );
        m_main->setBuildOutput( tr( "Compiling " ) + m_doc.getName() + "...", false );
        if ( !m_builder->compile( m_doc.getPath(), "", options, type ) ) {
            QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create compilation thread." ) );
            return;
        }
        enableBuildTools( false );
    }
}

void MainWidget::javaExecute()
{
    QString command( "" );
    QString name( "" );
    QFileInfo info;
    command = "xterm -hold -e java -classpath ";
    m_tool = "java";
    if ( m_projOpen ) {
        command += m_proj.getPath() + " " + m_proj.getName();
        name = m_proj.getName();
    } else {
        info.setFile( m_doc.getPath() );
        command += info.dirPath( true ) + " " + info.baseName();
        info.baseName();
    }
    if ( !m_builder->cmd( command ) ) {
        QMessageBox::warning( this, "Noah-IDE", tr( "Unable to spawn Java execution thread." ) );
    } else {
        showBuildWnd( true );
        m_main->setBuildOutput( tr( "Executing " ) + name + "...", false );
        enableBuildTools( false );
        return;
    }
}

// The labels it writes to are never made; nothing calls it
void MainWidget::updateLine( int line, int col )
{
    QString lineText( "" );
    QString colText( "" );
    lineText.setNum( line + 1 );
    colText.setNum( col + 1 );
    lineText = QString( "Line: " ) + lineText;
    colText = QString( "Col: " ) + colText;
    m_lineLabel->setText( lineText );
    m_colLabel->setText( colText );
}

void MainWidget::run()
{
    if ( m_docOpen ) {
        QString args( "" );
        InputCompileOptDlg dlg( tr( "Run parameters" ), this, "ideinputcompileopt" );
        if ( dlg.exec() == QDialog::Accepted ) {
            args = dlg.getOptions();
#ifdef NOAH_HOST_PORT
            QFileInfo source( m_doc.getPath() );
            const QString prog = m_projOpen ? m_proj.getPath() + "/" + m_proj.getName()
                                            : source.dirPath( true ) + "/" + source.baseName();
            if ( !QFileInfo( prog ).isFile() || !QFileInfo( prog ).isExecutable() ) {
                ideWarn( this, GBK->toUnicode( "程序还没有编译。" ) );
                return;
            }
#endif
            m_main->setBuildOutput( tr( "running " ) + m_proj.getName() + "...", false );
            if ( m_projOpen )
                m_builder->run( m_proj.getPath(), m_proj.getName(), args, IDE_C );
            else {
                QFileInfo info;
                info.setFile( m_doc.getPath() );
                m_builder->run( info.dirPath( true ), info.baseName(), args, IDE_C );
            }
        }
    }
}

void MainWidget::cppMake()
{
    if ( !m_docOpen && !m_projOpen )
        return;
    if ( m_proj.isReadOnly() ) {
        NMMessageDialog::warning( this, tr( "this is readonly project, can't make" ), QString::null, QString::null,
                                  QString::null );
        return;
    }
    fileSaveAll();
    if ( !m_projOpen ) {
        cppBiuld();
        return;
    }
    QFileInfo info;
    QString dir( "" );
    MakeMgr make;
    if ( m_projOpen ) {
        if ( m_proj.isAutoMake() && !make.create( &m_proj ) ) {
            QMessageBox::warning( this, "Noah-IDE", tr( "Unable to generate makefile." ) );
            return;
        }
        info.setFile( m_proj.getPath() );
        dir = info.absFilePath();
    } else {
        info.setFile( m_doc.getPath() );
        dir = info.dirPath( true );
    }
    if ( !m_builder->hasMakefile( dir ) )
        m_main->setBuildOutput( tr( "Unable to locate a makefile." ), false );
    else {
        m_tool = "make";
        showBuildWnd( true );
        if ( !m_builder->make( dir, "", 0 ) )
            QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create make thread." ) );
    }
}

void MainWidget::cppBiuld()
{
    if ( m_proj.isReadOnly() ) {
        NMMessageDialog::warning( this, tr( "this is readonly project, can't biuld" ), QString::null, QString::null,
                                  QString::null );
        return;
    }
    QFileInfo info;
    QString ext( "" );
    if ( m_docOpen ) {
        QString options( "" );
        InputCompileOptDlg dlg( IDE_OPTIONS_TITLE, this, "ideinputcompileopt" );
        if ( dlg.exec() == QDialog::Accepted ) {
            uint type;
            options = dlg.getOptions();
            info.setFile( m_doc.getPath() );
            ext = info.extension( false );
            if ( ext == "cpp" || ext == "cc" || ext == "cxx" )
                type = IDE_CPP;
            else if ( ext == "c" )
                type = IDE_C;
            else {
                QMessageBox::warning( this, "Noah-IDE", m_doc.getName() + tr( " is not compilable C or C++." ) );
                return;
            }
            m_tool = "gcc";
            showBuildWnd( true );
            m_main->setBuildOutput( tr( "Building " ) + m_doc.getName() + "...", false );
            if ( !m_builder->biuld( m_doc.getPath(), "", options, type ) ) {
                QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create compilation thread." ) );
                return;
            }
        }
    }
}

void MainWidget::toolsCust1()
{
    toolsCust( 0 );
}

void MainWidget::toolsCust2()
{
    toolsCust( 1 );
}

void MainWidget::toolsCust3()
{
    toolsCust( 2 );
}

void MainWidget::toolsCust4()
{
    toolsCust( 3 );
}

void MainWidget::toolsCust5()
{
    toolsCust( 4 );
}

void MainWidget::toolsCust6()
{
    toolsCust( 5 );
}

void MainWidget::toolsCust7()
{
    toolsCust( 6 );
}

void MainWidget::toolsCust8()
{
    toolsCust( 7 );
}

// Asks for the parameters of the tool and then does nothing with them
void MainWidget::toolsCust( uint n )
{
    QString tool( "" );
    if ( !m_docOpen )
        return;
    for ( uint i = 0; i < m_custTools.m_tools.count(); i++ ) {
        if ( i == n ) {
            tool = m_custTools.m_tools[n];
            break;
        }
    }
    if ( tool == "" )
        return;
    m_tool = tool;
    QString options( "" );
    InputCompileOptDlg dlg( tr( "tools cust" ), this, "ideinputcompileopt" );
    if ( dlg.exec() == QDialog::Accepted )
        options = dlg.getOptions();
}

void MainWidget::showLastProj()
{
    GlobalConfMgr conf;
    if ( !conf.load() ) {
        conf.m_openLastProj = false;
        conf.save();
    }
#ifdef NOAH_HOST_PORT           // kept in GBK
    conf.m_lastProj = GBK->toUnicode( conf.m_lastProj.latin1() );
#endif
    if ( conf.m_openLastProj ) {
        if ( QFile::exists( conf.getLastProj() ) )
            openProject( conf.getLastProj() );
    }
}

void MainWidget::projOpen()
{
    if ( m_data->m_open->result() == QDialog::Accepted ) {
        m_data->m_file = ( (NMFileItem *)m_data->m_open->selectedItem() )->getFilePath();
        if ( !m_data->m_file.isEmpty() )
            openProject( m_data->m_file );
    }
}

int MainWidget::openProject( const QString &name )
{
    QString file = name;
    QFileInfo info;
    info.setFile( file );
#ifdef NOAH_HOST_PORT
    if ( !info.exists() ) {
        ideWarn( this, GBK->toUnicode( "找不到工程文件：" ) + "\n" + info.fileName() );
        return 0;
    }
    if ( ideReadOnly( file ) ) {
#else
    if ( !info.permission( QFileInfo::WriteUser | QFileInfo::ReadGroup ) ) {
#endif
        switch ( QMessageBox::information( this, tr( "Noah-IDE" ),
                                           tr( "The project is readonly.\nDoes another store?" ), tr( "&Yes" ),
                                           tr( "&No" ), 0, 1 ) ) {
        case 0:
            file = projSaveAs( file );
            if ( file == "" )
                return 0;
            break;
        case 1:
            break;
        default:
            return 0;
        }
    }
    if ( m_projOpen )
        projClose();
    if ( !m_proj.load( file ) )
        return 0;
    IdeProj &proj = m_proj;
    uint count = proj.m_files.count();
    QString source( "" );
    for ( uint i = 0; i < count; i++ ) {
        source = proj.m_files[i];
        fileOpen( source );
    }
    enableProjectTools( true );
    m_projOpen = true;
    m_main->m_docs->setSelected( 0, true );
    GlobalConfMgr conf;
    conf.load();
    QString last = m_proj.getPath() + "/" + m_proj.getName() + ".bdp";
    conf.m_lastProj = (const char *)GBK->fromUnicode( last );
    conf.save();
    return 1;
}

void MainWidget::projNewC()
{
    projNew( "C" );
}

void MainWidget::projNewCPP()
{
    projNew( "C++" );
}

void MainWidget::projNew( QString lang )
{
    QString source( "" );
    if ( m_data->m_save->result() == QDialog::Accepted ) {
        m_data->m_file = m_data->m_save->GetSaveFileName();
        if ( !m_data->m_file.isEmpty() ) {
            if ( m_projOpen )
                projClose();
            QString name = m_data->m_file.mid( m_data->m_file.findRev( '/' ) + 1 );
            QString path = m_data->m_file.left( m_data->m_file.findRev( '/' ) );
#ifdef NOAH_HOST_PORT
            if ( !m_proj.create( name, path, lang ) ) {
                m_proj.reset();
                ideWarn( this, GBK->toUnicode( "工程已经存在：" ) + name );
                return;
            }
            m_projOpen = true;
#else
            m_proj.create( name, path, lang );
#endif
            m_proj.setAutoMake( true );
            m_proj.save();
            if ( !g_bEmptyPrj ) {
                if ( m_proj.getLang() == "C" ) {
                    source = m_proj.getPath() + "/" + "main.c";
                    CGen gen;
                    gen.createMainImp( GBK->fromUnicode( source ), GBK->fromUnicode( m_proj.getName() ),
                                       GBK->fromUnicode( m_proj.getAuth() ) );
                } else if ( m_proj.getLang() == "C++" ) {
                    source = m_proj.getPath() + "/" + "main.cpp";
                    CPPGen gen;
                    gen.createMainImp( GBK->fromUnicode( source ), GBK->fromUnicode( m_proj.getName() ),
                                       GBK->fromUnicode( m_proj.getAuth() ) );
                }
                m_proj.addFile( source );
                m_proj.save();
                fileOpen( source );
                m_projOpen = true;      // not for an empty project
            }
            enableProjectTools( true );
        }
    }
}

void MainWidget::projClose()
{
    m_proj.save();
    m_proj.reset();
    fileCloseAll();
    enableProjectTools( false );
    m_projOpen = false;
    m_main->setBuildOutput( "", false );
}

void MainWidget::fileCloseAll()
{
#ifdef NOAH_HOST_PORT           // one that cannot be saved stays open
    for ( uint left = m_docs->count(); m_docOpen; left = m_docs->count() ) {
        fileClose();
        if ( m_docOpen && m_docs->count() == left )
            return;
    }
#else
    while ( m_docOpen )
        fileClose();
#endif
}

void MainWidget::fileClose()
{
    if ( !m_docOpen )
        return;
    if ( m_doc.isModified() ) {
        QString question = tr( "Save the modifications made to " ) + m_doc.getName() + "?";
        if ( QMessageBox::warning( this, "Noah-IDE", question, QMessageBox::Yes, QMessageBox::No, 0 ) ==
             QMessageBox::Yes ) {
            m_doc.setContent( m_main->getContent() );
            fileSave( m_doc.getPath() );
#ifdef NOAH_HOST_PORT
            if ( m_doc.isModified() )
                return;
#endif
            m_doc.setModified( false );
        }
    }
    m_main->removeDoc( m_doc );
    m_main->m_editor->setText( "" );
    m_doc.setModified( false );
    if ( m_docs->remove( m_doc ) ) {
        if ( m_docs->count() == 0 ) {
            m_doc.set( "", "", "" );
            m_docOpen = false;
            enableBuildTools( false );
            enableFileTools( false );
            enableEditTools( false );
        } else {
            QListView *view = m_main->m_docs;
            QListViewItem *item = view->firstChild();
            int n = 0;
            while ( item ) {
                if ( ++n == view->childCount() ) {
                    m_doc = m_docs->getByPath( item->text( 6 ) );
                    enableBuildTools( false );
                    showDoc();
                    setTitle( m_doc.getName() );
                    return;
                }
                item = item->itemBelow();
            }
        }
    }
}

void MainWidget::newcFile()
{
    newFile( "c" );
}

void MainWidget::newcppFile()
{
    newFile( "cpp" );
}

void MainWidget::newhFile()
{
    newFile( "h" );
}

void MainWidget::newFile( QString ext )
{
    SrcGen gen;
    m_data->m_file = "";
    if ( m_data->m_save ) {
        delete m_data->m_save;
        m_data->m_save = 0;
    }
    m_data->m_save = new NMSaveFileDialog( this, "filenewdlg", true );
    m_data->m_save->setDir( IDE_NEW_DIR );
    m_data->m_save->changeCaption( tr( "New file dialog" ) );
    m_data->m_save->setNameFilter( "*." + ext );
    if ( m_data->m_save->exec( true ) != QDialog::Accepted )
        return;
    m_data->m_file = m_data->m_save->GetSaveFileName();
    if ( m_data->m_file.isEmpty() )
        return;
    int dot = m_data->m_file.findRev( '.' );
    if ( dot == -1 )
        m_data->m_file.append( "." + ext );
    else if ( m_data->m_file.right( m_data->m_file.length() - dot - 1 ) != ext )
        m_data->m_file.append( "." + ext );
    QFileInfo info;
    info.setFile( m_data->m_file );
    if ( m_projOpen ) {
        if ( info.extension( false ) == "c" || info.extension( false ) == "h" ) {
            CGen c;
            c.create( GBK->fromUnicode( info.absFilePath() ), GBK->fromUnicode( m_proj.getName() ),
                      GBK->fromUnicode( m_proj.getAuth() ) );
        } else if ( info.extension( false ) == "cpp" || info.extension( false ) == "cc" ||
                    info.extension( false ) == "cxx" || info.extension( false ) == "h" ||
                    info.extension( false ) == "hpp" || info.extension( false ) == "hxx" ) {
            CPPGen cpp;
            cpp.create( GBK->fromUnicode( info.absFilePath() ), GBK->fromUnicode( m_proj.getName() ),
                        GBK->fromUnicode( m_proj.getAuth() ) );
        } else if ( info.extension( false ) == "java" ) {
            JavaGen java;
            java.create( GBK->fromUnicode( info.absFilePath() ), GBK->fromUnicode( m_proj.getName() ),
                         GBK->fromUnicode( m_proj.getAuth() ) );
        } else
            gen.create( GBK->fromUnicode( info.absFilePath() ) );
    } else
        gen.create( GBK->fromUnicode( info.absFilePath() ) );
    fileOpen( info.absFilePath() );
}

int MainWidget::fileNew()
{
    QFileInfo info;
    SrcGen gen;
    if ( m_data->m_save->result() != QDialog::Accepted )
        return 0;
    m_data->m_file = m_data->m_save->GetSaveFileName();
    if ( m_data->m_file.isEmpty() )
        return 0;
    info.setFile( m_data->m_file );
    if ( m_projOpen ) {
        if ( info.extension( false ) == "c" || info.extension( false ) == "h" ) {
            CGen c;
            c.create( GBK->fromUnicode( info.absFilePath() ), GBK->fromUnicode( m_proj.getName() ),
                      GBK->fromUnicode( m_proj.getAuth() ) );
        } else if ( info.extension( false ) == "cpp" || info.extension( false ) == "cc" ||
                    info.extension( false ) == "cxx" || info.extension( false ) == "h" ||
                    info.extension( false ) == "hpp" || info.extension( false ) == "hxx" ) {
            CPPGen cpp;
            cpp.create( GBK->fromUnicode( info.absFilePath() ), GBK->fromUnicode( m_proj.getName() ),
                        GBK->fromUnicode( m_proj.getAuth() ) );
        } else if ( info.extension( false ) == "java" ) {
            JavaGen java;
            java.create( GBK->fromUnicode( info.absFilePath() ), GBK->fromUnicode( m_proj.getName() ),
                         GBK->fromUnicode( m_proj.getAuth() ) );
        } else
            gen.create( GBK->fromUnicode( info.absFilePath() ) );
    } else
        gen.create( GBK->fromUnicode( info.absFilePath() ) );
    fileOpen( info.absFilePath() );
    if ( m_data->m_addToProj ) {
        m_proj.addFile( m_doc.getPath() );
        m_proj.save();
        m_data->m_addToProj = false;
    }
    return 1;
}

void MainWidget::fileOpen()
{
    if ( m_data->m_open->result() == QDialog::Accepted ) {
        m_data->m_file = ( (NMFileItem *)m_data->m_open->selectedItem() )->getFilePath();
        if ( !m_data->m_file.isEmpty() ) {
            fileOpen( m_data->m_file );
            if ( m_doc.isReadOnly() ) {
                switch ( QMessageBox::information( this, tr( "Noah-IDE" ),
                                                   tr( "The file is readonly.\nDoes another store?" ), tr( "&Yes" ),
                                                   tr( "&No" ), 0, 1 ) ) {
                case 0:
                    fileSaveAsDlg();
                    break;
                }
            }
        }
    }
}

void MainWidget::projAddFile()
{
    if ( m_data->m_open->result() == QDialog::Accepted ) {
        m_data->m_file = ( (NMFileItem *)m_data->m_open->selectedItem() )->getFilePath();
        m_proj.addFile( m_data->m_file );
        m_proj.save();
        fileOpen( m_data->m_file );
    }
}

void MainWidget::fileOpen( const QString &name )
{
    QString file = name;
    getAbsPath( file );
    QString text( "" );
    QFileInfo info;
#ifdef NOAH_HOST_PORT
    info.setFile( file );
    if ( !ideRead( file, text ) ) {
        ideWarn( this, GBK->toUnicode( "不能作为文本打开：" ) + "\n" + info.fileName() );
        return;
    }
#else
    ifstream in( GBK->fromUnicode( file ) );
    if ( in.fail() )
        return;
    info.setFile( file );
    uint size = info.size();
    if ( size ) {
        char *data = new char[size + 1];
        if ( !data )
            return;
        memset( data, 0, size + 1 );
        in.read( data, size );
        text = GBK->toUnicode( data );
        delete[] data;
    }
    in.close();
#endif
    IdeDoc old = m_doc;
    if ( m_docOpen ) {
        m_doc.setContent( m_main->getContent() );
        m_docs->update( m_doc );
    } else
        enableFileTools( true );
    m_doc.set( file, info.fileName(), text );
    m_doc.setModified( false );
    if ( !m_docs->add( m_doc ) ) {
        m_doc = old;
        return;
    }
    showDoc();
    m_main->addDoc( m_doc );
    m_docOpen = true;
}

void MainWidget::getAbsPath( QString &file )
{
    if ( file.left( 1 ) == "/" )
        return;
    QString path( "" );
    QString rest = file;
    QDir dir;
    dir.setPath( m_proj.getPath() );
    while ( !dir.isRoot() ) {
        if ( rest.left( 2 ) == "./" )
            rest = rest.right( rest.length() - 2 );
        if ( rest.left( 3 ) == "../" ) {
            dir.cdUp();
            rest = rest.right( rest.length() - 3 );
        } else
            break;
    }
    if ( !dir.isRoot() )
        file = dir.absPath() + "/" + rest;
}

void MainWidget::srcSelChanged( QListViewItem *item )
{
    if ( item ) {
#ifdef NOAH_HOST_PORT           // a click on the list: on with the editor
        if ( item->text( 6 ) == m_doc.getPath() )
            m_main->m_editor->setFocus();
#endif
        if ( item->text( 6 ) == m_doc.getPath() )
            return;
        m_doc.setContent( m_main->getContent() );
        m_docs->update( m_doc );
        m_doc = m_docs->getByPath( item->text( 6 ) );
        showDoc();
        if ( !m_doc.isModified() )
            setTitle( m_doc.getName() );
        else
            setTitle( m_doc.getName() + "*" );
    }
}

void MainWidget::showDoc()
{
    QString line( "" );
    QString ext( "" );
    bool modified = m_doc.isModified();
    QFileInfo info;
    m_main->setContent( m_doc );
    m_doc.setModified( modified );
#ifdef NOAH_HOST_PORT           // showing it has marked it as changed in the list
    m_docs->update( m_doc );
    m_main->m_editor->setFocus();
#endif
    line.setNum( m_main->getCurLineNum() );
    line = QString( "Line: " ) + line;
    if ( m_tool != "" )
        ;   // a command runs
    else {
        enableBuildTools( false );
        info.setFile( m_doc.getPath() );
        ext = info.extension( false );
        if ( ext == "c" || ext == "h" || ext == "cpp" || ext == "cc" || ext == "cxx" || ext == "h" ||
                 ext == "hpp" || ext == "hxx" )
            enableCppTools( true );
        else if ( ext == "java" )
            enableJavaTools( true );
        enableEditTools( true );
        m_main->m_editor->setCursorPosition( 0, 0 );
        m_main->m_docs->currentItem();
        return;
    }
}

// "rm" (without -r and -f) on the name of the source without its extension, or "make clean". The path is not
// quoted; if "cd" fails the command works in the directory of the program.
void MainWidget::cppClean()
{
    if ( m_proj.isReadOnly() ) {
        NMMessageDialog::warning( this, tr( "this is readonly project, can't clean" ), QString::null, QString::null,
                                  QString::null );
        return;
    }
    QFileInfo info;
    QString command( "" );
    QString dir( "" );
    if ( !m_docOpen && !m_projOpen )
        return;
    if ( m_projOpen ) {
        info.setFile( m_proj.getPath() );
        dir = info.absFilePath();
        if ( !m_builder->hasMakefile( dir ) ) {
            m_main->setBuildOutput( tr( "Unable to locate a makefile." ), false );
            return;
        }
        m_tool = "make clean";
#ifdef NOAH_HOST_PORT
        showBuildWnd( true );
        m_builder->make( dir, "clean", 0 );
        m_tool = "";
        return;
#endif
    } else {
        info.setFile( m_doc.getPath() );
        dir = info.dirPath( true );
#ifdef NOAH_HOST_PORT           // the program made of it, never a folder or the source itself
        const QString prog = dir + "/" + info.baseName();
        showBuildWnd( true );
        if ( info.fileName() != info.baseName() && QFileInfo( prog ).isFile() && QFile::remove( prog ) )
            m_main->setBuildOutput( GBK->toUnicode( "已删除 " ) + info.baseName(), false );
        else
            m_main->setBuildOutput( GBK->toUnicode( "没有可清除的文件。" ), false );
        return;
#endif
        m_tool = "rm " + info.baseName();
    }
    command = "cd " + dir + "; " + m_tool;
    showBuildWnd( true );
    m_main->setBuildOutput( tr( "Cleaning..." ), false );
    if ( !m_builder->cmd( command ) )
        QMessageBox::warning( this, "Noah-IDE", tr( "Unable to create command thread." ) );
}

QString MainWidget::projSaveAs( QString &file )
{
    m_data->m_file = "";
    if ( m_data->m_save ) {
        delete m_data->m_save;
        m_data->m_save = 0;
    }
    m_data->m_save = new NMSaveFileDialog( this, "projnewdlg", true );
    m_data->m_save->setDir( g_ide_work_path );
    m_data->m_save->changeCaption( tr( "Save as project dialog" ) );
    IdeProj proj;
    proj.load( file );
    m_data->m_save->setFileName( proj.getName() );
    if ( m_data->m_save->exec( true ) == QDialog::Accepted ) {
        QString path = m_data->m_save->GetSaveFileName();
#ifdef NOAH_HOST_PORT
        if ( path.isEmpty() || !proj.saveAs( path ) ) {
            ideCannotSave( this, path );
            return "";
        }
#else
        proj.saveAs( path );
#endif
        return path + "/" + proj.getName() + ".bdp";
    }
    return "";
}

void MainWidget::toolsKill()
{
    if ( m_docOpen ) {
        QFileInfo info( m_doc.getPath() );
        QString ext = info.extension( false );
        if ( ext == "c" || ext == "h" || ext == "cpp" || ext == "cc" || ext == "cxx" || ext == "h" ||
                 ext == "hpp" || ext == "hxx" )
            enableCppTools( true );
        else if ( ext == "java" )
            enableJavaTools( true );
    }
    if ( m_projOpen )
        m_projectMenu->setItemEnabled( 105, true );
    m_main->setBuildOutput( QString( m_tool ) + tr( " killed." ), false );
    m_tool = "";
}

void MainWidget::javaJNI()
{
    QString command( "" );
    QFileInfo info;
    info.setFile( m_doc.getPath() );
    command = "cd " + info.dirPath( true ) + "; javah -jni " + info.baseName();
    m_tool = "javah";
    if ( !m_builder->cmd( command ) ) {
        QMessageBox::warning( this, "Noah-IDE", tr( "Unable to spawn Java JNI header thread." ) );
    } else {
        showBuildWnd( true );
        m_main->setBuildOutput( tr( "Creating JNI C Header from " ) + m_doc.getName() + "...", false );
        enableBuildTools( false );
        return;
    }
}

MainWidget::~MainWidget()
{
    if ( m_data->m_open ) {
        delete m_data->m_open;
        m_data->m_open = 0;
    }
    if ( m_data->m_save ) {
        delete m_data->m_save;
        m_data->m_save = 0;
    }
    if ( m_docs ) {
        delete m_docs;
        m_docs = 0;
    }
    if ( m_builder ) {
        delete m_builder;
        m_builder = 0;
    }
}

void MainWidget::projSrcTar()
{
    if ( m_projOpen ) {
        showBuildWnd( true );
        m_main->setBuildOutput( tr( "package source file ..." ), false );
        m_builder->tar( m_proj );
    }
}

void MainWidget::projIPKG()
{
    if ( m_projOpen ) {
        showBuildWnd( true );
        m_main->setBuildOutput( tr( "package bin file ..." ), false );
        m_builder->ipkg( m_proj );
    }
}

void MainWidget::createPopupMenu()
{
    QFont f( font() );
    f.setPixelSize( 12 );

    m_data->m_fileMenu = new QPopupMenu( this, "menu_file" );
    m_data->m_fileMenu->setFont( f );
    QPopupMenu *newFileMenu = new QPopupMenu( this, tr( "&New.." ).latin1() );
    newFileMenu->setFont( f );
    newFileMenu->insertItem( tr( "new file(*.c)" ), this, SLOT( newcFile() ), 0, 0 );
    newFileMenu->insertItem( tr( "new file(*.cpp)" ), this, SLOT( newcppFile() ), 0, 1 );
    newFileMenu->insertItem( tr( "new file(*.h)" ), this, SLOT( newhFile() ), 0, 2 );
    m_data->m_fileMenu->insertItem( tr( "&New.." ), newFileMenu, 0, 1 ),
    m_data->m_fileMenu->insertItem( tr( "&Open" ), this, SLOT( fileOpenDlg() ), 0, 2 );
    m_data->m_fileMenu->insertSeparator();
    m_data->m_fileMenu->insertItem( tr( "&Save" ), this, SLOT( fileSave() ), 0, 3 );
    m_data->m_fileMenu->insertItem( tr( "Save &As..." ), this, SLOT( fileSaveAsDlg() ), 0, 4 );
    m_data->m_fileMenu->insertItem( tr( "Save All" ), this, SLOT( fileSaveAll() ), 0, 5 );
    m_data->m_fileMenu->insertSeparator();
    m_data->m_fileMenu->insertItem( tr( "&Close" ), this, SLOT( fileClose() ), 0, 6 );
    m_data->m_fileMenu->insertItem( tr( "Close All" ), this, SLOT( fileCloseAll() ), 0, 7 );
    m_data->m_fileMenu->insertSeparator();
    m_data->m_fileMenu->insertItem( tr( "Quit" ),
#ifdef NOAH_HOST_PORT           // back to the program it was started from, and with the files saved
                                    this, SLOT( close() ),
#else
                                    qApp, SLOT( quit() ),
#endif
                                    0, 8 );

    m_data->m_projMenu = new QPopupMenu( this, "menu_project" );
    m_data->m_projMenu->setFont( f );
    QPopupMenu *newProjMenu = new QPopupMenu( this, tr( "&New project" ).latin1() );
    newProjMenu->setFont( f );
    newProjMenu->insertItem( tr( "New c project" ), this, SLOT( projNewCDlg() ), 0, 0 );
    newProjMenu->insertItem( tr( "New c++ project" ), this, SLOT( projNewCPPDlg() ), 0, 1 );
    m_data->m_projMenu->insertItem( tr( "&New project" ), newProjMenu, 0, 101 ),
    m_data->m_projMenu->insertItem( tr( "&Open project" ), this, SLOT( projOpenDlg() ), 0, 102 );
    m_data->m_projMenu->insertItem( tr( "&Save" ), this, SLOT( projSave() ), 0, 103 );
    m_data->m_projMenu->insertItem( tr( "&Close" ), this, SLOT( projClose() ), 0, 104 );
    m_data->m_projMenu->insertSeparator();
    m_data->m_projMenu->insertItem( tr( "&Add File..." ), this, SLOT( projAddFileDlg() ), 0, 107 );
    m_data->m_projMenu->insertItem( tr( "Add New F&ile..." ), this, SLOT( projAddNewFile() ), 0, 108 );
    m_data->m_projMenu->insertItem( tr( "&Remove File..." ), this, SLOT( projRemFile() ), 0, 109 );
    m_data->m_projMenu->insertSeparator();
    m_data->m_projMenu->insertItem( tr( "Tar" ), this, SLOT( projSrcTar() ), 0, 112 );
    m_data->m_projMenu->insertItem( tr( "IPKG" ), this, SLOT( projIPKG() ), 0, 111 );

    m_data->m_editMenu = new QPopupMenu( this, "menu_edit" );
    m_data->m_editMenu->setFont( f );
    m_data->m_editMenu->insertItem( tr( "Undo" ), this, SLOT( undo() ), 0, 505 );
    m_data->m_editMenu->insertItem( tr( "Redo" ), this, SLOT( redo() ), 0, 506 );
    m_data->m_editMenu->insertSeparator();
    m_data->m_editMenu->insertItem( tr( "&Goto Line..." ), this, SLOT( editGotoLine() ), 0, 503 );

    m_data->m_cppMenu = new QPopupMenu( this, "menu_cpp" );
    m_data->m_cppMenu->setFont( f );
    m_data->m_cppMenu->insertItem( tr( "&One Key Run" ), this, SLOT( oneKeyRun() ), 0, 201 );
    m_data->m_cppMenu->insertItem( tr( "&Make" ), this, SLOT( cppMake() ), 0, 202 );
    m_data->m_cppMenu->insertItem( tr( "&Run" ), this, SLOT( run() ), 0, 204 );
    m_data->m_cppMenu->insertSeparator();
    m_data->m_cppMenu->insertItem( tr( "C&lean" ), this, SLOT( cppClean() ), 0, 203 );

    m_data->m_setMenu = new QPopupMenu( this, "menu_settings" );
    m_data->m_setMenu->setFont( f );
    m_data->m_setMenu->insertItem( tr( "&Build Window" ), this, SLOT( viewBuildWnd() ), 0, 601 );
    m_data->m_setMenu->insertItem( tr( "Big &Edit Mode" ), this, SLOT( viewBigEdit() ), 0, 603 );
    m_data->m_setMenu->setCheckable( true );
    m_data->m_setMenu->insertSeparator();
    m_data->m_setMenu->insertItem( tr( "&Editor..." ), this, SLOT( settingEditor() ), 0, 402 );
    m_data->m_setMenu->insertItem( tr( "&Global..." ), this, SLOT( settingGlobal() ), 0, 401 );
}

void MainWidget::projAddNewFile()
{
    if ( m_proj.isReadOnly() ) {
        NMMessageDialog::warning( this, tr( "this is readonly project, can't add new file" ), QString::null, QString::null,
                                  QString::null );
        return;
    }
    m_data->m_addToProj = true;
    fileNewDlg();
}

void MainWidget::fileNewDlg()
{
    m_data->m_file = "";
    if ( m_data->m_save ) {
        delete m_data->m_save;
        m_data->m_save = 0;
    }
    m_data->m_save = new NMSaveFileDialog( this, "filenewdlg", true );
    connect( m_data->m_save, SIGNAL( lostFocus() ), this, SLOT( fileNew() ) );
    m_data->m_save->setDir( IDE_NEW_DIR );
    m_data->m_save->changeCaption( tr( "New file dialog" ) );
    m_data->m_save->setNameFilter( "*.*" );
    m_data->m_save->showMaximized();
}

void MainWidget::fileOpenDlg()
{
    m_data->m_file = "";
    if ( m_data->m_open ) {
        delete m_data->m_open;
        m_data->m_open = 0;
    }
    m_data->m_open = new NMFileBrowser( this, "openfiledlg", true );
    connect( m_data->m_open, SIGNAL( lostFocus() ), this, SLOT( fileOpen() ) );
    m_data->m_open->setDir( g_ide_work_path );
    m_data->m_open->changeCaption( tr( "Open file dialog" ) );
    m_data->m_open->showMaximized();
}

void MainWidget::fileSave()
{
    if ( m_docOpen )
        fileSave( m_doc.getPath() );
    else
        fileSaveAsDlg();
}

void MainWidget::fileSaveAsDlg()
{
    m_data->m_file = "";
    if ( m_data->m_save ) {
        delete m_data->m_save;
        m_data->m_save = 0;
    }
    m_data->m_save = new NMSaveFileDialog( this, "filesaveasdlg", true );
    connect( m_data->m_save, SIGNAL( lostFocus() ), this, SLOT( fileSaveAs() ) );
    m_data->m_save->setDir( g_ide_work_path );
    m_data->m_save->changeCaption( tr( "File save as dialog" ) );
    m_data->m_save->setNameFilter( "*.*" );
    m_data->m_save->showMaximized();
}

void MainWidget::fileSaveAs()
{
    QFileInfo info;
    QString text( "" );
    if ( m_data->m_save->result() == QDialog::Accepted ) {
        m_data->m_file = m_data->m_save->GetSaveFileName();
        if ( m_data->m_file.isEmpty() )
            return;
        info.setFile( m_data->m_file );
        m_doc.setContent( m_main->getContent() );
        QString content = m_doc.getContent();
        m_docs->remove( m_doc );
        m_main->removeDoc( m_doc );
        m_doc.set( info.filePath(), info.fileName(), content );
        m_doc.setModified( true );
#ifdef NOAH_HOST_PORT           // under its new name first
        m_docs->add( m_doc );
        fileSave( m_doc.getPath() );
#else
        fileSave( m_doc.getPath() );
        m_docs->add( m_doc );
#endif
        m_main->addDoc( m_doc );
        m_main->setContent( m_doc );
        m_docOpen = true;
        setTitle( m_doc.getName() );
    }
}

void MainWidget::editGotoLine()
{
    GotoLineDlg dlg( this, "idegotosetting" );
    if ( dlg.exec() == QDialog::Accepted ) {
        m_main->m_editor->setFocus();
        m_main->m_editor->moveToLine( dlg.m_line->text().toUInt() );
    }
}

void MainWidget::viewHex()
{
    HexView view( this, 0, m_doc.getName().latin1(), m_main->getContent().latin1() );
    view.exec();
}

void MainWidget::projNewCDlg()
{
    m_data->m_file = "";
    if ( m_data->m_save ) {
        delete m_data->m_save;
        m_data->m_save = 0;
    }
    m_data->m_save = new NMSaveFileDialog( this, "projnewdlg", true );
    connect( m_data->m_save, SIGNAL( lostFocus() ), this, SLOT( projNewC() ) );
    m_data->m_save->setDir( g_ide_work_path );
    m_data->m_save->changeCaption( tr( "New C project dialog" ) );
    m_data->m_save->setNameFilter( "*.bdp" );
    m_data->m_save->showMaximized();
}

void MainWidget::projNewCPPDlg()
{
    m_data->m_file = "";
    if ( m_data->m_save ) {
        delete m_data->m_save;
        m_data->m_save = 0;
    }
    m_data->m_save = new NMSaveFileDialog( this, "projnewdlg", true );
    connect( m_data->m_save, SIGNAL( lostFocus() ), this, SLOT( projNewCPP() ) );
    m_data->m_save->setDir( g_ide_work_path );
    m_data->m_save->changeCaption( tr( "New C++ project dialog" ) );
    m_data->m_save->setNameFilter( "*.bdp" );
    m_data->m_save->showMaximized();
}

void MainWidget::projOpenDlg()
{
    m_data->m_file = "";
    if ( m_data->m_open ) {
        delete m_data->m_open;
        m_data->m_open = 0;
    }
    m_data->m_open = new NMFileBrowser( this, "projopendlg", true );
    connect( m_data->m_open, SIGNAL( lostFocus() ), this, SLOT( projOpen() ) );
    m_data->m_open->setDir( g_ide_work_path );
    m_data->m_open->changeCaption( tr( "Open project dialog" ) );
    m_data->m_open->setNameFilter( "*.bdp" );
    m_data->m_open->exec( true );
}

void MainWidget::projSave()
{
    if ( m_proj.isReadOnly() )
        NMMessageDialog::warning( this, tr( "this is readonly project, can't save" ), QString::null, QString::null,
                                  QString::null );
    else
        m_proj.save();
}

void MainWidget::projAddFileDlg()
{
    if ( m_proj.isReadOnly() ) {
        NMMessageDialog::warning( this, tr( "this is readonly project, can't add file" ), QString::null, QString::null,
                                  QString::null );
        return;
    }
    m_data->m_file = "";
    if ( m_data->m_open ) {
        delete m_data->m_open;
        m_data->m_open = 0;
    }
    m_data->m_open = new NMFileBrowser( this, "addfile", true );
    connect( m_data->m_open, SIGNAL( lostFocus() ), this, SLOT( projAddFile() ) );
    m_data->m_open->setDir( IDE_NEW_DIR );
    m_data->m_open->changeCaption( tr( "add file to project dialog" ) );
    m_data->m_open->setNameFilter( "*.*" );
    m_data->m_open->showMaximized();
}

void MainWidget::projRemFile()
{
    if ( m_proj.isReadOnly() ) {
        NMMessageDialog::warning( this, tr( "this is readonly project, can't remove file" ), QString::null, QString::null,
                                  QString::null );
        return;
    }
    RemoveFileDlg dlg( this, &m_proj, "ideremovefile" );
    dlg.exec();
}

void MainWidget::projConfig()
{
    if ( m_proj.isReadOnly() ) {
        NMMessageDialog::warning( this, tr( "this is readonly project, can't change config" ), QString::null, QString::null,
                                  QString::null );
        return;
    }
    ProjConfDlg dlg( this, &m_proj );
    bool c = m_proj.getLang() == "C" || m_proj.getLang() == "C++";
    dlg.m_copt->setText( m_proj.getCopt() );
    if ( c ) {
        dlg.m_bopt->setText( m_proj.getBopt() );
        dlg.m_autoMake->setChecked( m_proj.isAutoMake() );
    }
    if ( dlg.exec() == QDialog::Accepted ) {
        m_proj.setCopt( dlg.m_copt->text() );
        if ( c ) {
            m_proj.setBopt( dlg.m_bopt->text() );
            m_proj.setAutoMake( dlg.m_autoMake->isChecked() );
        }
        m_proj.save();
    }
}

void MainWidget::docModified()
{
    if ( m_docOpen ) {
        m_doc.setModified( true );
        m_doc.setContent( m_main->getContent() );
        m_docs->update( m_doc );
        setTitle( m_doc.getName() + "*" );
    }
}

void MainWidget::fileSave( const QString &file )
{
    QFileInfo info;
    QString size;
    ofstream out;
    if ( !m_doc.isModified() )
        return;
#ifdef NOAH_HOST_PORT
    m_doc.setContent( m_main->getContent() );
    m_docs->update( m_doc );
    if ( !ideWrite( file, m_doc.getContent() ) ) {
        ideCannotSave( this, file );
        return;
    }
    m_doc.setModified( false );
    m_docs->update( m_doc );
    setTitle( m_doc.getName() );
    return;
#endif
    out.open( GBK->fromUnicode( file ) );
    if ( out.fail() )
        return;
    m_doc.setContent( m_main->getContent() );
    m_doc.setModified( false );
    m_docs->update( m_doc );
    out << GBK->fromUnicode( m_doc.getContent() );
    out.close();
    setTitle( m_doc.getName() );
    info.setFile( m_doc.getPath() );
    size.setNum( info.size() );
}

QString MainWidget::getHPLinkData()
{
    char line[2056];
    QString text( "" );
    QString file( "" );
    ifstream in;
    if ( m_ideDir == "" ) {
        text = tr( "IDEPATH environment variable has not been set." );
        QMessageBox::warning( this, "Noah-IDE", text );
        return "";
    }
    file = m_ideDir + "/" + "tmp" + "/" + "hplink.tmp";
    in.open( file.latin1() );
    if ( in.fail() )
        return "";
    while ( !in.eof() ) {
        in.getline( line, sizeof line );
        if ( in.eof() )
            break;
        text += GBK->toUnicode( line ) + "\n";
    }
    in.close();
    return text;
}

void MainWidget::settingCustTools()
{
    CustToolDlg dlg( this, &m_custTools );
    dlg.exec();
    initCustTools();
}

// The menu is never shown. With more than eight tools m_toolCount is not set.
int MainWidget::initCustTools()
{
    if ( m_toolMenu )
        m_toolMenu->clear();
    else
        m_toolMenu = new QPopupMenu( this, "tools_menu" );
    QString file( "" );
    if ( m_ideDir == "" ) {
        QMessageBox::warning( this, "Noah-IDE", tr( "Missing IDEPATH environment variable." ) );
        return 0;
    }
    file = g_ide_cfg_path + "conf" + "/" + "custtools";
    if ( !m_custTools.load( file.latin1() ) )
        return 0;
    uint i;
    for ( i = 0; i < m_custTools.m_aliases.count(); i++ ) {
        switch ( i ) {
        case 0:
            m_toolMenu->insertItem( m_custTools.m_aliases[0], this, SLOT( toolsCust1() ), 0, 1024 );
            break;
        case 1:
            m_toolMenu->insertItem( m_custTools.m_aliases[1], this, SLOT( toolsCust2() ), 0, 1025 );
            break;
        case 2:
            m_toolMenu->insertItem( m_custTools.m_aliases[2], this, SLOT( toolsCust3() ), 0, 1026 );
            break;
        case 3:
            m_toolMenu->insertItem( m_custTools.m_aliases[3], this, SLOT( toolsCust4() ), 0, 1027 );
            break;
        case 4:
            m_toolMenu->insertItem( m_custTools.m_aliases[4], this, SLOT( toolsCust5() ), 0, 1028 );
            break;
        case 5:
            m_toolMenu->insertItem( m_custTools.m_aliases[5], this, SLOT( toolsCust6() ), 0, 1029 );
            break;
        case 6:
            m_toolMenu->insertItem( m_custTools.m_aliases[6], this, SLOT( toolsCust7() ), 0, 1030 );
            break;
        case 7:
            m_toolMenu->insertItem( m_custTools.m_aliases[7], this, SLOT( toolsCust8() ), 0, 1031 );
            break;
        default:
            return 1;
        }
    }
    m_toolCount = i;
    return 1;
}

void MainWidget::closeEvent( QCloseEvent *e )
{
    fileSaveAll();
#ifdef NOAH_HOST_PORT
    bool saved = true;
    for ( uint i = 0; i < m_docs->count(); i++ )
        saved = saved && !m_docs->getByPath( m_docs->pathAt( i ) ).isModified();
    if ( !saved && QMessageBox::warning( this, "Noah-IDE", GBK->toUnicode( "有文件没有保存。仍然退出吗？" ), QMessageBox::Yes,
                                         QMessageBox::No, 0 ) != QMessageBox::Yes ) {
        e->ignore();
        return;
    }
#endif
    QDialog::closeEvent( e );
}

// The list gets m_doc back instead of the file just written, so its files stay marked as changed and are written
// again each time
void MainWidget::fileSaveAll()
{
    QStringList files;
    IdeDoc doc;
    ofstream out;
    if ( !m_docOpen )
        return;
    m_doc.setContent( m_main->getContent() );
    m_docs->update( m_doc );
    files = m_docs->m_paths;
    for ( uint i = 0; i < files.count(); i++ ) {
        doc = m_docs->getByPath( files[i] );
#ifdef NOAH_HOST_PORT
        if ( doc.isModified() ) {
            if ( ideWrite( doc.getPath(), doc.getContent() ) ) {
                doc.setModified( false );
                m_docs->update( doc );
            } else
                ideCannotSave( this, doc.getPath() );
        }
        continue;
#endif
        if ( doc.isModified() ) {
            out.open( GBK->fromUnicode( doc.getPath() ) );
            if ( out ) {
                out << GBK->fromUnicode( doc.getContent() );
                out.close();
            }
            doc.setModified( false );
            m_docs->update( m_doc );
        }
    }
    setTitle( m_doc.getName() );
#ifdef NOAH_HOST_PORT
    m_doc.setModified( m_docs->getByPath( m_doc.getPath() ).isModified() );
#else
    m_doc.setModified( false );
#endif
}

void MainWidget::compileDone()
{
    QFileInfo info;
    QString ext( "" );
    if ( m_docOpen ) {
        info.setFile( m_doc.getPath() );
        ext = info.extension( false );
        if ( m_tool == "gcc" || m_tool == "g++" ) {
            if ( ext == "c" || ext == "h" || ext == "cpp" || ext == "cc" || ext == "cxx" || ext == "h" ||
                     ext == "hpp" || ext == "hxx" )
                enableCppTools( true );
        } else if ( m_tool == "javac" ) {
            if ( ext == "java" )
                enableJavaTools( true );
        }
    }
    m_tool = "";
}

void MainWidget::makeDone()
{
    QFileInfo info;
    QString ext( "" );
    m_tool = "";
    if ( m_docOpen ) {
        info.setFile( m_doc.getPath() );
        ext = info.extension( false );
        if ( ext == "c" || ext == "h" || ext == "cpp" || ext == "cc" || ext == "cxx" || ext == "h" ||
                 ext == "hpp" || ext == "hxx" )
            enableCppTools( true );
        else if ( ext == "java" )
            enableJavaTools( true );
    }
}

void MainWidget::cmdDone()
{
    QFileInfo info;
    QString ext( "" );
    if ( m_docOpen ) {
        info.setFile( m_doc.getPath() );
        ext = info.extension( false );
        if ( ext == "c" || ext == "h" || ext == "cpp" || ext == "cc" || ext == "cxx" || ext == "h" ||
                 ext == "hpp" || ext == "hxx" )
            enableCppTools( true );
        else if ( ext == "java" )
            enableJavaTools( true );
    }
    m_tool = "";
}

QImage MainWidget::GetButtonImage( WindowDecorationInterface::Button b, int state ) const
{
    if ( b < 4 )
        return NMTitleButtonsInterface::GetButtonImage( b, state );
    QString file( "" );
    bool down = ( state & 1 ) && ( state & 2 );
    switch ( (int)b ) {
    case 4:
        if ( down )
            file = "np1000/ide/menu_msg_win_clk";
        else
            file = "np1000/ide/menu_msg_win";
        break;
    case 5:
        if ( down )
            file = "np1000/ide/menu_compile_clk";
        else
            file = "np1000/ide/menu_compile";
        break;
    case 6:
        if ( down )
            file = "np1000/ide/menu_undo_clk";
        else
            file = "np1000/ide/menu_undo";
        break;
    case 7:
        if ( down )
            file = "np1000/ide/menu_redo_clk";
        else
            file = "np1000/ide/menu_redo";
        break;
    case 8:
        if ( down )
            file = "np1000/ide/menu_save_clk";
        else
            file = "np1000/ide/menu_save";
        break;
    case 9:
        if ( down )
            file = "np1000/ide/menu_settings_clk";
        else
            file = "np1000/ide/menu_settings";
        break;
    case 10:
        if ( down )
            file = "np1000/ide/menu_cpp_clk";
        else
            file = "np1000/ide/menu_cpp";
        break;
    case 11:
        if ( down )
            file = "np1000/ide/menu_edit_clk";
        else
            file = "np1000/ide/menu_edit";
        break;
    case 12:
        if ( down )
            file = "np1000/ide/menu_project_clk";
        else
            file = "np1000/ide/menu_project";
        break;
    case 13:
        if ( down )
            file = "np1000/ide/menu_file_clk";
        else
            file = "np1000/ide/menu_file";
        break;
    default:
        file = "";
        break;
    }
    if ( file.isEmpty() )
        return 0;
    return Resource::loadImage( file );
}

void MainWidget::editFind()
{
    FindDlg dlg( this );
    dlg.exec();
}

void MainWidget::settingGlobal()
{
    GlobalSettingsDlg dlg( this, "ideglobalsetting" );
    dlg.exec();
}

void MainWidget::helpAbout()
{
    AboutDlg dlg( this );
    dlg.exec();
}

void MainWidget::undo()
{
    m_main->m_editor->undo();
}

void MainWidget::redo()
{
    m_main->m_editor->redo();
}

void MainWidget::viewBigEdit()
{
    QListView *view = m_main->m_docs;
    if ( view->isVisible() ) {
        view->hide();
        m_main->m_build->hide();
        m_data->m_setMenu->setItemChecked( 603, true );
        m_data->m_setMenu->setItemChecked( 601, false );
        m_data->m_setMenu->setItemChecked( 604, false );
    } else {
        view->show();
        m_data->m_setMenu->setItemChecked( 603, false );
        m_data->m_setMenu->setItemChecked( 604, true );
    }
}

void MainWidget::enableBuildTools( bool enable )
{
    enableCppTools( enable );
    enableJavaTools( enable );
    enableCustTools( enable );
}

void MainWidget::enableCppTools( bool enable )
{
    m_data->m_cppMenu->setItemEnabled( 201, enable );
    m_data->m_cppMenu->setItemEnabled( 202, enable );
    m_data->m_cppMenu->setItemEnabled( 204, enable );
    m_data->m_cppMenu->setItemEnabled( 203, enable );
}

void MainWidget::enableProjectTools( bool enable )
{
    m_data->m_projMenu->setItemEnabled( 103, enable );
    m_data->m_projMenu->setItemEnabled( 104, enable );
    m_data->m_projMenu->setItemEnabled( 105, enable );
    m_data->m_projMenu->setItemEnabled( 106, enable );
    m_data->m_projMenu->setItemEnabled( 107, enable );
    m_data->m_projMenu->setItemEnabled( 108, enable );
    m_data->m_projMenu->setItemEnabled( 109, enable );
}

void MainWidget::enableFileTools( bool enable )
{
    m_data->m_fileMenu->setItemEnabled( 3, enable );
    m_data->m_fileMenu->setItemEnabled( 4, enable );
    m_data->m_fileMenu->setItemEnabled( 5, enable );
    m_data->m_fileMenu->setItemEnabled( 6, enable );
    m_data->m_fileMenu->setItemEnabled( 7, enable );
}

void MainWidget::enableEditTools( bool enable )
{
    m_data->m_editMenu->setItemEnabled( 501, enable );
    m_data->m_editMenu->setItemEnabled( 502, enable );
    m_data->m_editMenu->setItemEnabled( 503, enable );
    m_data->m_editMenu->setItemEnabled( 504, enable );
    m_data->m_editMenu->setItemEnabled( 602, enable );
    m_data->m_editMenu->setItemEnabled( 605, enable );
    m_data->m_editMenu->setItemEnabled( 606, enable );
}

QString MainWidget::GetButtonTip( WindowDecorationInterface::Button b )
{
    if ( b < 4 )
        return NMTitleButtonsInterface::GetButtonTip( b );
    return tr( s_buttonTip[b - 4] );
}

int MainWidget::GetButtonWidth( WindowDecorationInterface::Button b )
{
    if ( b < 4 )
        return NMTitleButtonsInterface::GetButtonWidth( b );
    return s_buttonWidth[b - 4];
}

int MainWidget::GetButtonIntervalWidth( WindowDecorationInterface::Button b )
{
    if ( b < 4 )
        return NMTitleButtonsInterface::GetButtonIntervalWidth( b );
    return s_buttonInterval[b - 4];
}

void MainWidget::viewBuildWnd()
{
    if ( m_main->m_build->isVisible() )
        showBuildWnd( false );
    else
        showBuildWnd( true );
}

void MainWidget::showBuildWnd( bool show )
{
    if ( show )
        m_main->m_build->show();
    else
        m_main->m_build->hide();
}

void MainWidget::onEnter()
{
}

void MainWidget::viewPrev()
{
}

void MainWidget::viewNext()
{
}

void MainWidget::viewStatusBar()
{
}

void MainWidget::editLowercase()
{
}

void MainWidget::editUppercase()
{
}

void MainWidget::enableCustTools( bool enable )
{
}

void MainWidget::enableJavaTools( bool enable )
{
}

void MainWidget::setTitle( QString name )
{
}

void MainWidget::setTitle()
{
}

void MainWidget::makeSureOtherCfg()
{
}

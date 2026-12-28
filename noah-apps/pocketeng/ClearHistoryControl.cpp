#include "ClearHistoryControl.h"

#include <qstring.h>
#include <qtextcodec.h>

#include "ClearHistoryUI.h"
#include "NMMessageBoxUI.h"
#include "PLObject.h"

ClearHistoryControl::ClearHistoryControl()
    : m_ui(0)
{
    m_ui = new ClearHistoryUI(this);
    m_message = new NMMessageBoxUI;
}

// Vendor bug: m_message is not deleted
ClearHistoryControl::~ClearHistoryControl()
{
    if (m_ui)
        delete m_ui;
}

void ClearHistoryControl::showView()
{
    m_ui->exec(false);
}

void ClearHistoryControl::closeView()
{
    m_ui->close();
}

void ClearHistoryControl::clearHistory(int what)
{
    ExerciseDAO *exercise = gDAOFactory->createProductExerciseDAO();
    StampDAO *stamp = gDAOFactory->createProductStampDAO();
    TestDAO *test = gDAOFactory->createProductTestDAO();
    QString path = "";
    if (what & 1)
        exercise->clearRecords(gCurrentAccount);
    if (what & 2)
        stamp->clearHistories(gCurrentAccount);
    if (what & 4)
        test->clearGroupTestLevel(gCurrentAccount);
    if (what & 8) {
        ResourceDAO *resource = gDAOFactory->createProductResourceDAO();
        List<Package> *packages = resource->getPackages();
        QString dir = QTextCodec::codecForName("gb2312")->toUnicode("/mnt/UsrDisk/学习/口袋英语");
        m_message->show();
        for (Package *p = packages->list->first(); p; p = packages->list->next()) {
            path = p->getPath();
            // The packages that came with the device stay
            if (path.contains(dir, FALSE))
                continue;
            resource->removePackage(p);
        }
        m_message->close();
        delete resource;
    }
    if (exercise)
        delete exercise;
    if (stamp)
        delete stamp;
    if (test)
        delete test;
    closeView();
}

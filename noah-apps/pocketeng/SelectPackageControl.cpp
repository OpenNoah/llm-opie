#include "SelectPackageControl.h"

#include <qpe/config.h>
#include <qpe/global.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "PLEngine.h"
#include "SelectPackageUI.h"
#include <qpe/noahrootfs.h>

SelectPackageControl::SelectPackageControl(List<Package> *packages, E_PL_FunctionMode mode)
    : m_ui(0), m_packages(packages), m_found(0), m_mode(mode), m_searching(false)
{
    m_ui = new SelectPackageUI(packages, this, mode);
}

SelectPackageControl::~SelectPackageControl()
{
    if (m_ui)
        delete m_ui;
    if (m_found)
        delete m_found;
    m_found = 0;
}

void SelectPackageControl::showView()
{
    m_ui->exec(false);
}

void SelectPackageControl::closeView()
{
    if (m_searching)
        return;
    m_ui->close();
}

void SelectPackageControl::searchPackage()
{
    if (m_searching)
        return;
    printf("00000000 %s,LINE %d \n", __PRETTY_FUNCTION__, 126);
    m_searching = true;
    PackageManagerImpl manager;
    manager.renewPackages();
    printf("00000000 %s,LINE %d ::end of renewPackages\n", __PRETTY_FUNCTION__, 130);
    if (m_found)
        delete m_found;
    m_found = 0;
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    m_found = dao->getPackages();
    delete dao;
    m_ui->updateView(m_found);
    m_searching = false;
}

// RE: not used
void SelectPackageControl::searchNFlash()
{
    if (m_searching)
        return;
    PackageManagerImpl manager;
    manager.renewNFlashFileList();
}

void SelectPackageControl::select(int index)
{
    if (m_searching)
        return;
    Package *package = 0;
    int i;
    // The files of the synchronous lessons (id -1) are not in the list
    if (m_found) {
        i = 0;
        for (Package *p = m_found->list->first(); p; p = m_found->list->next()) {
            if (p->getMID() == -1) {
                index++;
                i++;
                continue;
            }
            if (i == index) {
                package = p;
                break;
            }
            i++;
        }
    } else {
        i = 0;
        for (Package *p = m_packages->list->first(); p; p = m_packages->list->next()) {
            if (p->getMID() == -1) {
                index++;
                i++;
                continue;
            }
            if (i == index) {
                package = p;
                break;
            }
            i++;
        }
    }
    Config cfg("pocketeng");
    cfg.setGroup("defaultPkg");
    if (package) {
        cfg.writeEntry("uuid", package->getMID());
        cfg.write();
        closeView();
    }
}

void SelectPackageControl::openPkgHelp(int index)
{
    if (m_searching)
        return;
    printf("openPkgHelp:%d\n", index);
    Package *package = 0;
    int i;
    if (m_found) {
        i = 0;
        Package *p = m_found->list->first();
        while ( true ) {
            if ( !p )
                break;
            if (p->getMID() == -1) {
                index++;
                i++;
            } else {
                if (i == index) {
                    package = p;
                    break;
                }
                i++;
            }
            p = m_found->list->next();
        }
    } else {
        i = 0;
        for (Package *p = m_packages->list->first(); p; p = m_packages->list->next()) {
            if (p->getMID() == -1) {
                index++;
                i++;
            } else {
                if (i == index) {
                    package = p;
                    break;
                }
                i++;
            }
        }
    }
    if (package == 0)
        return;
    if (package->getMID() == -1)
        return;
    QString path = package->getPath();
    if (PL_EngineInit(path.local8Bit()) != 0) {
        printf("oops, PL_EngineInit error!\n");
        return;
    }
    char *buf = (char *)malloc(10240);
    if (buf != 0) {
        memset(buf, 0, 10240);
        PL_GetPackageHelp(10240, buf);
        FILE *fp = fopen(NOAH_PATH_C("/tmp/pl_1234_help_pkg.html"), "wb+");
        if (fp == 0) {
            free(buf);
            PL_EngineFinal();
            return;
        }
        fwrite("<qt bgcolor=\"#FFFFFF\" text=\"#000000\">\n", 1, 38, fp);
        fwrite("<font color=\"#000000\">\n", 1, 23, fp);
        int len = strlen(buf);
        if (len > 3 && buf[0] == '\xEF' && buf[1] == '\xBB' && buf[2] == '\xBF')
            fwrite(buf + 3, 1, len - 3, fp);
        else
            fwrite(buf, 1, len, fp);
        fwrite("\n</font></qt>", 1, 13, fp);
        fclose(fp);
        free(buf);
        PL_EngineFinal();
        Global::execute("helpbrowser", "/tmp/pl_1234_help_pkg.html");
    } else {
        PL_EngineFinal();
        return;
    }
}

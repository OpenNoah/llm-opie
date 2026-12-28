/* libPLEngine.so: reads one package file. RE: only the functions this program calls. */
#ifndef PLENGINE_H
#define PLENGINE_H

#ifdef __cplusplus
extern "C" {
#endif

int PL_EngineInit(const char *path);
void PL_EngineFinal(void);
int PL_GetPackageHelp(int size, char *buf);
int PL_GetCategoryHelp(int category, int size, char *buf);

#ifdef __cplusplus
}
#endif

#endif

// Host builds: the directory for CLucene's lock files, $NOAH_ROOTFS/tmp (libSearchEngine has the
// function), not the /tmp of the host.
#ifdef __cplusplus
const char *noahLockDir();
#define LUCENE_LOCK_DIR noahLockDir()
#endif

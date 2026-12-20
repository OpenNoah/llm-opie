/*
 * cwjlheadinfo.cpp: CWJL dictionary, the header dump and CWJLReadHeadInfo (vendor object
 * 0x67e8d0..0x67f010).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <queue>
#include "cwjldict.h"

int CWJLReadHeadInfo(_CWJLDictFileHead *head)
{
    if (!ReadNBytes(0, sizeof(_CWJLDictFileHead), CWJLGetGlobalFp(), head))
        return 0x80;
    DumpHeadInfo(head);
    return 0;
}

void DumpHeadInfo(_CWJLDictFileHead *head)
{
    int i;
    printf("NOAH标志: ");
    for (i = 0; i < 4; i++)
        putchar(head->noahFlag[i]);
    putchar('\n');
    printf("NP880标志: ");
    for (i = 0; i < 6; i++)
        putchar(head->np880Flag[i]);
    putchar('\n');
    printf("版本标识: ");
    for (i = 0; i < 2; i++)
        putchar(head->versionFlag[i]);
    putchar('\n');
    printf("文件类型标志: ");
    for (i = 0; i < 4; i++)
        putchar(head->typeFlag[i]);
    putchar('\n');
    printf("文件创建时间: %d月%d日%d年%d点\n",
           head->createDate[0], head->createDate[1],
           head->createDate[2], head->createDate[3]);
    printf("文件ID: %x\n", head->fileId);
    printf("文件长度: %x\n", head->fileLength);
    printf("主库目录表地址: %x\n", head->dirTableAddr);
    printf("主库目录表长度: %x\n", head->dirTableLength);
    printf("主库az索引表地址: %x\n", head->azIndexAddr);
    printf("主库序号索引表地址: %x\n", head->seqIndexAddr);
    printf("主库索引单词个数: %d\n", head->indexWordCount);
    printf("主库中最后一个单词地址: %x\n", head->lastWordAddr);
    printf("主库地址: %x\n", head->mainLibAddr);
    printf("主库长度: %x\n", head->mainLibLength);
    printf("例证库地址: %x\n", head->exampleLibAddr);
    printf("例证库长度: %x\n", head->exampleLibLength);
    printf("图片库地址: %x\n", head->picLibAddr);
    printf("图片库长度: %x\n", head->picLibLength);
    printf("句型库地址: %x\n", head->sentenceLibAddr);
    printf("句型库长度: %x\n", head->sentenceLibLength);
    printf("用法库地址: %x\n", head->usageLibAddr);
    printf("用法库长度: %x\n", head->usageLibLength);
}

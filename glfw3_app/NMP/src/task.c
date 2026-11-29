//=========================================================================//
/*! @file
	@brief  タスク管理とその周辺
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include <stdio.h>
#include "saturn.h"
#include "cdfs.h"
#include "etc.h"
#include "pinball.h"
#include "top.h"
#include "task.h"

#define TASK_MAX	8

static void (*taskAdr[TASK_MAX])(void);
static void (*taskGo[TASK_MAX])(void);

const uint8_t *resIndex;
const uint8_t *resImage;

/*----------------------------------------------/
/
/	Service Task Routine
/
/----------------------------------------------*/
void DoMainGameOnly(int no)
{
	InitNECRONOMICON();
	ReadBackupSystem();
	ResetTask();
	if(no==0) CreateTask(EntryLogo);
	else if(no==1 || no > 5) CreateTask(EntryTitle);
	else ServiceRealmsMode(no);
///	while(1) ServiceTask();
}

void ServiceTask(void)
{
	for(int i = 0; i < TASK_MAX; ++i) taskGo[i] = taskAdr[i];
	for(int i = 0; i < TASK_MAX; ++i) if(taskGo[i]!=NULL) (*taskGo[i])();
}

void CreateTask(void (*task)(void))
{
	int i;
	for(i = 0; i < TASK_MAX; ++i) if(taskAdr[i]==NULL) break;
	taskAdr[i] = task;
}

void KillTask(void (*task)(void))
{
	int	i, j;

	for(i = 0; i < TASK_MAX; ++i) if(taskAdr[i] == task) break;
	for(j = i; j < (TASK_MAX - 1); ++j) taskAdr[j] = taskAdr[j + 1];
	taskAdr[TASK_MAX - 1] = NULL;
}

void KillAllTask(void)
{
	for(int i = 0; i < TASK_MAX; ++i) taskAdr[i] = NULL;
}

void ResetTask(void)
{
	KillAllTask();
	// ジョブ内で、閉じたループを排除する為、メインループの先頭で、独自に呼ぶ
///	CreateTask(SyncBlanking);
}

/*----------------------------------------------/
/												/
/	Resource Functions							/
/												/
/----------------------------------------------*/
void InitResource(void)
{
	const uint8_t *p;

	resIndex = get_SATURN_DRAM_TOP();
	p = resIndex;
	while(*p != 0xff) p += 4;
	resImage = p + 4;
}

int TakeResourcePage(const char *name)
{
	const uint8_t *src = GetResourcePtr(name);
	int i = 0;
	int j = 0;
	while((j = *src) <= 0x20) {
		src += 4;
		i++;
	}
	return i;
}

uint32_t TakeInt(const uint8_t *ptr)
{
	uint32_t v;

	v  = *ptr++; v <<= 8;
	v += *ptr++; v <<= 8;
	v += *ptr++; v <<= 8;
	v += *ptr;
	return v;
}

uint32_t TakeMiddle(const uint8_t *ptr)
{
	uint32_t v;

	v  = *ptr++; v <<= 8;
	v += *ptr++; v <<= 8;
	v += *ptr++;
	return v;
}

uint32_t TakeShort(const uint8_t *ptr)
{
	uint32_t v;

	v  = *ptr++; v <<= 8;
	v += *ptr;
	return v;
}

const uint8_t *GetResourcePtr(const char *name)
{
	uint32_t a = TakeInt((const uint8_t *)name);
	const uint8_t *src = resIndex;
	uint8_t c;
	int idx = 0;
	while((c = *src) != 0xff) {
		if(c >= 0x20) {
			uint32_t b = TakeInt(src);
			src += 4;
			if(a == b) {
#ifdef REPORT
				printf("Resource ID(%2d): '%s'\n", idx, name);
				fflush(stdout);
#endif
				return src;
			}
			++idx;
		} else {
			src += 4;
		}
	}
	printf("GetResourcePtr: Can't find resource ID at '%s'.\n", name);
	fflush(stdout);
	//	sprintf(errMsg, "Stop.\nFalse !\nCan't find resource ID at '%s'.\n", name);
//	LaunchDebugger(errMsg);
	return NULL;
}

const uint8_t *GetResource(const char *name, int no)
{
	const uint8_t *src = GetResourcePtr(name);
	if(src == NULL) {
		printf("GetResource: NULL\n");
		return NULL;
	}
	return (resImage + TakeMiddle(src + 1 + (no << 2)));
}

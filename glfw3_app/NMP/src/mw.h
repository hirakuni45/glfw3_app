#pragma once
//=========================================================================//
/*! @file
	@brief  Micro Window Header / Necronomicon
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include <stdint.h>

void MxBaseInit(void);
void MountKanjiFont(void);
void MxInit(void);
void MxRefreshWindow(void);
void ServiceMouse(void);
void ServiceScreenSaver(void);

void DrawImageForWindow(WINDOW *, char *, int, int);

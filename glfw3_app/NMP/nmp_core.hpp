#pragma once
//=========================================================================//
/*! @file
	@brief  NMP core
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//

extern "C" {
	void EntryVsync(uint32_t padbits);
	void ExitVsync(void);
	void main_nmp(int no);
	void ServiceTask(void);
	const uint32_t *GetCLUT();
	uint8_t *get_VDP1_VRAM_TOP();
	uint8_t *get_VDP2_VRAM_TOP();
	void get_BG_POSITION(int *x, int *y);
};

struct MOBJ {
	uint16_t	mode;
	uint16_t	flip;
	int16_t		x, y;
	uint16_t	h, v;
	uint16_t	color;
	uint16_t	chaptr;
	uint16_t	chasiz;
	uint16_t	cx;
};

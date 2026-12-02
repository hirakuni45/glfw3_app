#pragma once
//=========================================================================//
/*! @file
	@brief  SEGA SATURN Motion Object Service / Necronomicon header
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include <stdint.h>

/// #define	VDP1_VRAM_TOP		0x25C00000
/// #define	VDP2_VRAM_TOP		0x25E00000

#define CLUT_MODE_VDP1		0
#define CLUT_MODE_VDP2		1

#define SPR_WIDTH			640
#define SPR_HEIGHT			448
#define SPR_HEIGHT_PAL		480

#if 0
#define VDP1_CMD_SYS_CLIP	0x0009
#define VDP1_CMD_USR_CLIP	0x0008
#define VDP1_CMD_REL_POS	0x000a
#define VDP1_CMD_MOBJ_NORM	0x0000
#define VDP1_CMD_MOBJ_FLEX	0x0001
#define VDP1_CMD_END		0x8000
#endif

#define VDP1_CMD_H_FLIP		0x0010
#define VDP1_CMD_V_FLIP		0x0020

#define EMU_CLIP_Y440		0x0100
#define EMU_TYPE_MASK		0x0003
#define EMU_TYPE_MOBJ		0x0000
#define EMU_TYPE_RESIZE		0x0001
#define EMU_TYPE_LINE		0x0002
#define EMU_TYPE_MESH		0x0003

#define VDP1_MODE_BANK16	0x0000
#define VDP1_MODE_CLUT16	0x0008
#define VDP1_MODE_BANK64	0x0010
#define VDP1_MODE_BANK128	0x0018
#define VDP1_MODE_BANK256	0x0020
#define VDP1_MODE_RGB		0x0028

#define VDP1_MODE_ECD_OFF	0x0080
#define VDP1_MODE_SP_OFF	0x0040

#define ANIME_POS_SHIFT		8
#define ANIME_MAX			64
#define MOBJ_MAX			(512+1)
#define MOBJ_COMMAND_MAX	512
#define CLUT_MAX			512

typedef struct {
	short	x, y;
} POINT;

typedef struct {
	short	xt, yt, xb, yb;
} CLIP;

#if 0
typedef struct {
	short	ctrl;
	short	link;
	short	mode;
	short	color;
	short	chaptr;
	short	chasiz;
	short	ax, ay;
	short	bx, by;
	short	cx, cy;
	short	dx, dy;
	short	grsptr;
	short	dummy;
} VDP1_CMD;
#endif

typedef struct {
	uint16_t	mode;
	uint16_t	flip;
	int16_t		x, y;
	int16_t		h, v;
	uint16_t	color;
	uint16_t	chaptr;
	uint16_t	chasiz;
	int16_t 	cx;
} MOBJ;

typedef struct {
	MOBJ	*mobj;
	short	speed;
	short	anime;
	short	count;
	short	x, y;
	uint32_t	mobjNum;
} ANIME;

typedef struct {
	const uint8_t	*top;
	uint32_t		bitpos;
	int				old;
} BIT_FILE;

uint8_t *get_VDP1_VRAM_TOP();
uint8_t *get_VDP2_VRAM_TOP();

/* assembler routines */
int InputBit(BIT_FILE *bit);
int Input5Bits(BIT_FILE *bit);
int InputBits(BIT_FILE *bit, int count);

void ResetMotionObject(void);
void ResetBackground(void);
void OpenMotionObject(int ox, int oy);
void SetupUsrClip(CLIP *clip);
void SetupRelativePosition(POINT *pos);
void InstallCLUT(const uint8_t *, int);
void InstallMotionObjectDouble(const char *name, ANIME *);
void InstallMotionObject(const char *name, ANIME *);
void SetupObject(const MOBJ *mobj);
void SetupObjectLine(int x0, int y0, int x1, int y1, int c);
void SetupObjectLineWithMesh(int x0, int y0, int x1, int y1, int c);
void SetupObjectBox(int x0, int y0, int x1, int y1, int c);
void SetupObjectFrame(int, int, int, int, int);
void SetupObjectPolyline(POINT *, int);
void SetupObjectPolygon(POINT *, int);
void SetupResizeObject(MOBJ *obj, int xs, int ys);

void CloseMotionObject(void);
void DoAnime(ANIME *anime);

void ExtractResource(const uint8_t *src, uint8_t *out);
void ExtractBitImage(const char *src, int, int);
void CopyImage(const uint8_t *img, int x, int y, int w, int h);
void DissolveCopyImage(const uint8_t *img, int x, int y, int w, int h, int lv);
MOBJ *PresetBitMapImage(const uint8_t *, int, int, int);
void ExtractBitImageOfs(const uint8_t *src, int x, int y, int o, int t);

void ExtractBitFrame(int *in);
void Install16ColorObject(ANIME *anm);

extern int clutIdxMOBJ, clutTopMOBJ;

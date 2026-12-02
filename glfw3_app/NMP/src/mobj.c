//=========================================================================//
/*! @file
	@brief  SEGA SATURN Motion Object Service / Necronomicon
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include <stdio.h>
#include "saturn.h"
#include "mobj.h"
#include "top.h"
#include "task.h"

static uint8_t vdp1_vram_top_[1024 * 512];
uint8_t *get_VDP1_VRAM_TOP() { return vdp1_vram_top_; }
static uint8_t vdp2_vram_top_[1024 * 512];
uint8_t *get_VDP2_VRAM_TOP() { return vdp2_vram_top_; }

static void PresetImage(const uint8_t *ptr);
static void PresetImageSub(int x, int y, int p);
static void ExtractForVDP1(const uint8_t *, uint16_t *);
static void ExtractForVDP2(const uint8_t *, uint8_t *);
static void BitMapForVDP2(const uint8_t *, uint8_t *);
static void PlaneForVDP2(const uint8_t *, uint8_t *);
static int ExtractFLAT(BIT_FILE *inp, uint8_t *out, int s, int p);
static int CreateRand(void);
static void ExtractOffsetForVDP2(const uint8_t *image, uint8_t *out, int ofs, int t);

int clutIdxMOBJ, clutTopMOBJ;

#if 0
static VDP1_CMD *cmdPtr, cmdBuff[MOBJ_COMMAND_MAX+1];
#endif
static MOBJ *mobjPtr = NULL, mobjBuff[MOBJ_MAX];
static uint16_t *imagePtr;
static int clutIdxBG, clutTopBG;
static uint16_t randSeed, randBase;
static char installMode;
static uint8_t lineBuff[1024 + 512 + 128 + 1024];
static const uint8_t bitTbl[] = { 0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };

// Motion Object 外部参照 API (nmp.hpp から参照)
// MOBJ 構造体の定義は外部ソースで行う事
extern void start_motion_object(void);
extern void setup_motion_object(const void* mobj);
extern void end_motion_object(void);

void ResetMotionObject(void)
{
	clutTopMOBJ = clutIdxMOBJ = 256;
	mobjPtr = &mobjBuff[0];
	imagePtr = (uint16_t *)(get_VDP1_VRAM_TOP() + MOBJ_COMMAND_MAX * 32);
}

void ResetBackground(void)
{
	clutTopBG = clutIdxBG = 0;
}

void OpenMotionObject(int ox, int oy)
{
	start_motion_object();
#if 0
	cmdPtr = &cmdBuff[0];

	cmdPtr->ctrl = VDP1_CMD_SYS_CLIP;
	cmdPtr->link = 0;
	cmdPtr->cx = SPR_WIDTH - 1;
	cmdPtr->cy = SPR_HEIGHT - 1;
	cmdPtr++;

	cmdPtr->ctrl = VDP1_CMD_REL_POS;
	cmdPtr->link = 0;
	cmdPtr->ax = ox;
	cmdPtr->ay = oy;
	cmdPtr++;
#endif
}

void SetupUsrClip(CLIP *clip)
{
#if 0
	cmdPtr->ctrl = VDP1_CMD_USR_CLIP;
	cmdPtr->link = 0;
	cmdPtr->ax = clip->xt;
	cmdPtr->ay = clip->yt;
	cmdPtr->cx = clip->xb - 1;
	cmdPtr->cy = clip->yb - 1;
	cmdPtr++;
#endif
}

void SetupRelativePosition(POINT *pos)
{
#if 0
	cmdPtr->ctrl = VDP1_CMD_REL_POS;
	cmdPtr->link = 0;
	cmdPtr->ax = pos->x;
	cmdPtr->ay = pos->y;
	cmdPtr++;
#endif
}

void InstallCLUT(const uint8_t *ptr, int type)
{
	if(type==CLUT_MODE_VDP1) {
		if(clutIdxMOBJ >= 512) return;
		int j = *ptr++;
		j++;
// printf("  clut VDP1: %d, %d\n", clutIdxMOBJ, j);
		clutTopMOBJ = clutIdxMOBJ;
		SetCLUTs(clutIdxMOBJ, j, ptr);
		if(j <= 16) clutIdxMOBJ += 16;
		else if(j <= 64) clutIdxMOBJ += 64;
		else clutIdxMOBJ += j;
		if(clutIdxMOBJ & 0xf) { clutIdxMOBJ |= 0xf; clutIdxMOBJ++; }
	} else {
		if(clutIdxBG >= 256) return;
		int j = *ptr++;
// printf("  clut VDP2: %d, %d\n", clutIdxMOBJ, j);
		j++;
		clutTopBG = clutIdxBG;
		SetCLUTs(clutIdxBG, j, ptr);
		clutIdxBG += j;
	}
}

void InstallMotionObjectDouble(const char *name, ANIME *anm)
{
	installMode = 1;
	InstallMotionObject(name, anm);
	installMode = 0;
}

void InstallMotionObject(const char *name, ANIME *anm)
{
	uint32_t n = mobjPtr - mobjBuff;
	if(n >= MOBJ_MAX) {
		printf("MOBJ buffer empty: '%s'\n", name);
		return;
	}

	anm->mobj = mobjPtr;
	anm->anime = anm->speed = 0;
	if(name == NULL) {
		printf("InstallMotionObject NULL name\n");
		anm->mobj = mobjPtr;
		clutTopMOBJ = clutIdxMOBJ;
		PresetImageSub(anm->x, anm->y, anm->count);
		anm->count = 1 << ANIME_POS_SHIFT;
		anm->mobjNum = 0;
		return;
	}

	MOBJ *mobjOrg = mobjPtr;
	const uint8_t *src = GetResourcePtr(name);
	int i = 0;
	uint32_t a;
	while((a = TakeInt(src)) < 0x20000000) {
		uint32_t c = a >> 24;
		const uint8_t *img = resImage + (a & 0xffffff);
		if(c == RESOURCE_FLAT_ID) {
			PresetImage(img);
			++i;
		} else if(c == RESOURCE_CLUT_ID) {
			InstallCLUT(img, CLUT_MODE_VDP1);
			++i;
		} else {
			printf("InstallMotionObject: error ID: %d\n", c);
		}
		src += 4;
	}
	if(i == 0) {
		char res[5];
		for(int j = 0; j < 4; ++j) res[j] = name[j];
		res[4] = 0;
		printf("Stop.\nFalse !\nCan't install MOBJs at '%s'.\n", res);
///		sprintf(errMsg, "Stop.\nFalse !\nCan't install MOBJs at '%s'.\n", res);
///		LaunchDebugger(errMsg);
	}
	anm->count = i << ANIME_POS_SHIFT;
	anm->mobjNum =  mobjPtr - mobjOrg;
}

void SetupObject(const MOBJ *obj)
{
	if(obj == NULL) return;

	MOBJ tmp;

	tmp.mode = obj->mode;
	tmp.flip = obj->flip | EMU_TYPE_MOBJ;
	tmp.x = obj->x;
	tmp.y = obj->y;
	tmp.h = obj->h;
	tmp.v = obj->v;
	tmp.color = obj->color;
	tmp.chaptr = obj->chaptr;
	tmp.chasiz = obj->chasiz;
	tmp.cx = obj->h;
	setup_motion_object(&tmp);
//	printf("MOBJ: %d, %d, (%d), %04X\n", obj->x, obj->y, obj->chasiz, obj->chaptr);
#if 0
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = obj->flip;
	cmdPtr->link = 0;
	cmdPtr->mode = obj->mode | VDP1_MODE_ECD_OFF;
	cmdPtr->color = obj->color;
	cmdPtr->chaptr = obj->chaptr;
	cmdPtr->chasiz = obj->chasiz;
	cmdPtr->ax = obj->x;
	cmdPtr->ay = obj->y;
	cmdPtr->grsptr = 0;
	cmdPtr++;
#endif
}

void SetupObjectLine(int x0, int y0, int x1, int y1, int c)
{
	MOBJ tmp;

	tmp.mode = 0;
	tmp.flip = EMU_TYPE_LINE;
	tmp.x = x0;
	tmp.y = y0;
	tmp.h = x1;
	tmp.v = y1;
	tmp.color = c;
	tmp.chaptr = 0;
	tmp.chasiz = 0;
	tmp.cx = 0;
	setup_motion_object(&tmp);
#if 0
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = 0x0006;
	cmdPtr->link = 0;
	cmdPtr->mode = 0x08c0;
	cmdPtr->color = c;
	cmdPtr->ax = x0;
	cmdPtr->ay = y0;
	cmdPtr->bx = x1;
	cmdPtr->by = y1;
	cmdPtr++;
#endif
}

void SetupObjectLineWithMesh(int x0, int y0, int x1, int y1, int c)
{
	MOBJ tmp;

	tmp.mode = 0;
	tmp.flip = EMU_TYPE_MESH;
	tmp.x = x0;
	tmp.y = y0;
	tmp.h = x1;
	tmp.v = y1;
	tmp.color = c;
	tmp.chaptr = 0;
	tmp.chasiz = 0;
	tmp.cx = 0;
	setup_motion_object(&tmp);
#if 0
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = 0x0006;
	cmdPtr->link = 0;
	cmdPtr->mode = 0x09c0;
	cmdPtr->color = c;
	cmdPtr->ax = x0;
	cmdPtr->ay = y0;
	cmdPtr->bx = x1;
	cmdPtr->by = y1;
	cmdPtr++;
#endif
}

#if 0
void SetupObjectFrame(int x0, int y0, int x1, int y1, int c)
{
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = 0x0005;
	cmdPtr->link = 0;
	cmdPtr->mode = 0x08c0;
	cmdPtr->color = c;
	cmdPtr->ax = x0; cmdPtr->ay = y0;
	cmdPtr->bx = x1; cmdPtr->by = y0;
	cmdPtr->cx = x1; cmdPtr->cy = y1;
	cmdPtr->dx = x0; cmdPtr->dy = y1;
	cmdPtr++;
}
#endif

void SetupObjectBox(int x0, int y0, int x1, int y1, int c)
{
#if 0
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = 0x0004;
	cmdPtr->link = 0;
	cmdPtr->mode = 0x08c0;
	cmdPtr->color = c;
	cmdPtr->ax = x0; cmdPtr->ay = y0;
	cmdPtr->bx = x1; cmdPtr->by = y0;
	cmdPtr->cx = x1; cmdPtr->cy = y1;
	cmdPtr->dx = x0; cmdPtr->dy = y1;
	cmdPtr++;
#endif
}

void SetupObjectPolyline(POINT *pt, int c)
{
#if 0
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = 0x0005;
	cmdPtr->link = 0;
	cmdPtr->mode = 0x08c0;
	cmdPtr->color = c;
	cmdPtr->ax = pt->x; cmdPtr->ay = pt->y; pt++;
	cmdPtr->bx = pt->x; cmdPtr->by = pt->y; pt++;
	cmdPtr->cx = pt->x; cmdPtr->cy = pt->y; pt++;
	cmdPtr->dx = pt->x; cmdPtr->dy = pt->y;
	cmdPtr++;
#endif
}

void SetupObjectPolygon(POINT *pt, int c)
{
#if 0
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = 0x0004;
	cmdPtr->link = 0;
	cmdPtr->mode = 0x08c0;
	cmdPtr->color = c;
	cmdPtr->ax = pt->x; cmdPtr->ay = pt->y; pt++;
	cmdPtr->bx = pt->x; cmdPtr->by = pt->y; pt++;
	cmdPtr->cx = pt->x; cmdPtr->cy = pt->y; pt++;
	cmdPtr->dx = pt->x; cmdPtr->dy = pt->y;
	cmdPtr++;
#endif
}

void SetupResizeObject(MOBJ *obj, int xs, int ys)
{
	if(obj == NULL) return;
	if(xs <= 0 || ys <= 0) return;

	MOBJ tmp;

	tmp.mode = obj->mode;
	tmp.flip = obj->flip | EMU_TYPE_RESIZE;
	tmp.x = obj->x;
	tmp.y = obj->y;
	tmp.h = xs + 1;
	tmp.v = ys + 1;
	tmp.color = obj->color;
	tmp.chaptr = obj->chaptr;
	tmp.chasiz = obj->chasiz;  // 0x00ff -> obj->v
	tmp.cx = obj->h;
	setup_motion_object(&tmp);
#if 0
	if(cmdPtr >= &cmdBuff[MOBJ_COMMAND_MAX]) return;

	cmdPtr->ctrl = obj->flip | 0x0001;
	cmdPtr->link = 0;
	cmdPtr->mode = obj->mode | VDP1_MODE_ECD_OFF;
	cmdPtr->color = obj->color;
	cmdPtr->chaptr = obj->chaptr;
	cmdPtr->chasiz = obj->chasiz;
	cmdPtr->ax = obj->x;
	cmdPtr->ay = obj->y;
	cmdPtr->cx = obj->x + xs;
	cmdPtr->cy = obj->y + ys;
	cmdPtr->grsptr = 0;
	cmdPtr++;
#endif
}

void CloseMotionObject(void)
{
	end_motion_object();
#if 0
	int	i;
	unsigned short *dst, *src;

	cmdPtr->ctrl = VDP1_CMD_END;
	cmdPtr++;
	dst = (unsigned short *)VDP1_VRAM_TOP;
	src = (unsigned short *)&cmdBuff[0];
	i = cmdPtr - &cmdBuff[0];
	i <<= 4;
SPR_WaitDrawEnd();
	do { *dst++ = *src++; } while(i--) ;
#endif
}

void DoAnime(ANIME *anime)
{
	anime->anime += anime->speed;
	if(anime->anime >= anime->count) anime->anime -= anime->count;
	anime->mobj->x = anime->x;
	anime->mobj->y = anime->y;
}

static void PresetImage(const uint8_t *ptr)
{
	ExtractForVDP1(ptr, imagePtr);
	int x = TakeShort(ptr);
	int y = TakeShort(ptr + 2);
	int i = *(ptr + 4);
// printf("  img: %d, %d, %d\n", x, y, i);
	if(installMode == 0) {
		PresetImageSub(x, y, i);
	} else if(installMode == 1) {
		installMode++;
	} else if(installMode == 2) {
		PresetImageSub(x, y, i);
		installMode = 1;
	}
}

static void PresetImageSub(int x, int y, int p)
{
	if(p <= 4) mobjPtr->mode = VDP1_MODE_BANK16;
	else if(p <= 6) mobjPtr->mode = VDP1_MODE_BANK64;
	else if(p <= 7) mobjPtr->mode = VDP1_MODE_BANK128;
	else mobjPtr->mode = VDP1_MODE_BANK256;

	mobjPtr->x = mobjPtr->y = mobjPtr->flip = 0;
	mobjPtr->h = x;
	mobjPtr->v = y;
	mobjPtr->chaptr = ((imagePtr - (uint16_t *)get_VDP1_VRAM_TOP()) >> 2) & 0xfffc;
	int	i;
	if(x & 7) i = 1; else i = 0;
	x >>= 3;
	x += i;
	mobjPtr->chasiz = (x << 8) + (y & 0xff);
	mobjPtr->color = clutTopMOBJ;
	mobjPtr++;
	x <<= 3;
	if(p <= 4) imagePtr += (x * y) >> 2;
	else imagePtr += (x * y) >> 1;

	i = (char *)imagePtr - (char *)get_VDP1_VRAM_TOP();
	if(i & 31) {
		imagePtr = (uint16_t *)(get_VDP1_VRAM_TOP() + (i & 0x7ffe0) + 32);
	}
}

void ExtractResource(const uint8_t *image, uint8_t *out)
{
	int h = TakeShort(image); image += 2;
	int v = TakeShort(image); image += 2;
	int p  = *image++;

	BIT_FILE bf;
	bf.top = image;
	bf.bitpos = 0;
	ExtractFLAT(&bf, out, h * v, p);
}

static void ExtractForVDP1(const uint8_t *image, uint16_t *vdp)
{
	int h = TakeShort(image); image += 2;
	int v = TakeShort(image); image += 2;
	int p = *image++;

	int cm;
	if(p <= 4) cm = 1; else cm = 0;
// printf("EX-VDP1: %d, %d, %d\n", h, v, p);
// printf("  instalMode: %d\n", installMode);
	BIT_FILE bf;
	bf.top = image;
	bf.bitpos = 0;
	int s = h * v;
	int w = 1024;
	int o = 0;
	while(s > 0)
	{
// printf("  lb-ofs: %d\n", o);
		int j = ExtractFLAT(&bf, &lineBuff[o], w - o, p);
		int k;
		if(cm)	{
			const uint8_t *src;
			uint8_t *dst;
			src = dst = &lineBuff[0];
			for(int i = 0; i < 512; ++i) {
				o = *src++;
				o <<= 4;
				o |= *src++;
				*dst++ = o;
			}
			k = 256;
		} else {
			k = 512;
		}

		const uint16_t *in = (const uint16_t *)&lineBuff[0];
		if(installMode == 1) {
			for(int i = 0; i < k; ++i) { *vdp++ = ( *in++ ) << 2; }
		} else if(installMode == 2) {
			for(int i = 0; i < k; ++i) { *vdp |= *in; vdp++; in++; }
		} else {
			for(int i = 0; i < k; ++i) { *vdp++ = *in++; }
		}

		s -= w;
		if(j < 0) {
			j = -j;
			for(int i = 0; i < j; ++i) lineBuff[i] = lineBuff[w + i];
			o = j;
		} else {
			o = 0;
		}
	}
}

void ExtractBitImage(const char *name, int x, int y)
{
	const uint8_t *ptr = GetResourcePtr(name);
	for(int i = 0; i < 2; ++i)
	{
		int k = *ptr++;
		const uint8_t *cmd = resImage + TakeMiddle(ptr); ptr += 3;
		switch(k) {
		case 0:
		case 2:
		case 3:
			{
				int l = TakeShort(cmd);
				if(x < 0) x = (640 - l) >> 1;
				l = TakeShort(cmd + 2);
				if(y < 0) y = (448 - l) >> 1; 
				uint8_t	*out = get_VDP2_VRAM_TOP() + x + (y << 10);
				if(k == 0) {
					ExtractForVDP2(cmd, out);
				} else if(k == 2) {
					BitMapForVDP2(cmd, out);
				} else {
					PlaneForVDP2(cmd, out);
				}
			}
			break;
		case 1:
			InstallCLUT(cmd, CLUT_MODE_VDP2);
			break;
		default:
			printf("ExtractBitImage ID Error: %d\n", k);
			break;
		}
	}
}

static void ExtractForVDP2(const uint8_t *image, uint8_t *out)
{
	int	w, h, i, j, s, p;
	const uint8_t	*in;
	BIT_FILE bf;

	w = TakeShort(image); image += 2;
	h = TakeShort(image); image += 2;
	p = *image++;

	bf.top = image;
	bf.bitpos = 0;

	s = w * h;
	j = 0;
	while(s > 0)
	{ 
	j = ExtractFLAT(&bf, &lineBuff[j], (w - j), p);
	in = lineBuff;
	i = w;
	while(i) { *out++ = *in++; i--; }
	out += 1024 - w;
	s -= w;
	if(j < 0)
		{ j = -j;
		in = &lineBuff[w];
		for(i=0; i<j; ++i) lineBuff[i] = *in++;
		}
	}
}

static void BitMapForVDP2(const uint8_t *image, uint8_t *out)
{
	int	w, h, x, y, p;
	BIT_FILE bf;

	w = TakeShort(image); image += 2;
	h = TakeShort(image); image += 2;
	p = *image++;

	bf.top = image;
	bf.bitpos = 0;

	for(y=0; y<h; ++y)
	{
	for(x=0; x<w; ++x) *out++ = InputBits(&bf, p);
	out += 1024 - w;
	}
}

static void PlaneForVDP2(const uint8_t *image, uint8_t *out)
{
	int	w, h, x, y, p;

	w = TakeShort(image); image += 2;
	h = TakeShort(image); image += 2;
	p = *image++;

	for(y=0; y<h; ++y)
	{
	for(x=0; x<w; ++x) *out++ = *image++;
	out += 1024 - w;
	}
}

static int ExtractFLAT(BIT_FILE *inp, uint8_t *out, int s, int p)
{
	int	i, j;

	if(inp->bitpos==0) {
		*out++ = i = InputBits(inp, p);
		s--;
	} else {
		i = inp->old;
	}
	while(s > 0) {
		if(InputBit(inp)) {
			*out++ = i = InputBits(inp, p);
			s--;
		} else {
			if(InputBit(inp)) {
				j = Input5Bits(inp) + 3;
				s -= j;
				while(j) {
					*out++ = i;
					j--;
				}
			} else {
				*out++ = i;
				s--;
			}
		}
	}
	inp->old = i;
	return s;
}

void CopyImage(const uint8_t *img, int x, int y, int w, int h)
{
	int	i, j, k;
	uint8_t *out, *dst;

	out = get_VDP2_VRAM_TOP() + x + y * 1024;
	for(i=0; i<h; ++i)
	{
	dst = out;
	for(j=0; j<w; ++j) *dst++ = *img++;
	out += 1024;
	}
}

void DissolveCopyImage(const uint8_t *img, int x, int y, int w, int h, int lv)
{
	int	i, j, k, b, l, m;
	uint8_t *out, *dst;

	l = 0;
	m = (w * h) / 951;
	out = get_VDP2_VRAM_TOP() + x + y * 1024;
	for(i=0; i<h; ++i)
	{
	dst = out;
	for(j=0; j<w; ++j)
		{
		if(l) l--;
		else { b = CreateRand();
			l = CreateRand(); l %= m; l += m >> 1; }
		if(b < lv) *dst++ = *img++;
		else { dst++; img++; }
		}
	out += 1024;
	}
}

static int CreateRand(void)
{
	if((randBase & 0x4008)==0) randBase += randBase + 1;
	else if((randBase & 0x4008)==0x4008) randBase += randBase + 1;
	else randBase += randBase;
	randSeed += (randSeed << 2) + 1;
	randSeed ^= randBase;
	return randSeed;
}

MOBJ *PresetBitMapImage(const uint8_t *top, int w, int h, int ic)
{
	MOBJ *mobj = mobjPtr;
	uint16_t *vdp = imagePtr;
	for(int y = 0; y < h; ++y) {
		const uint8_t *img = top;
		int i = 0;
		int c = 0;
		for(int x = 0; x < w; x++) {
			if((x & 7) == 0) c = *img++;
			i <<= 4;
			if(c & 0x80) { i |= ic & 15; }
			c += c;
			if((x & 3) == 3) { *vdp++ = i; i = 0; }
		}
		top += w / 8;
	}
	PresetImageSub(w, h, 4);
	return mobj;
}

int Input5Bits(BIT_FILE *bit)
{
	int	val;
	const uint8_t *top;

	top = bit->top + (bit->bitpos >> 3);
	val = *(unsigned char *)top++;
	switch(bit->bitpos & 7)
	{
	case 0:	val >>= 3; break;
	case 1: val >>= 2; val &= 0x1f; break;
	case 2: val >>= 1; val &= 0x1f; break;
	case 3: val &= 0x1f; break;
	case 4: val <<= 1; val &= 0x1e; val |= (*top >> 7) & 0x01; break;
	case 5: val <<= 2; val &= 0x1c; val |= (*top >> 6) & 0x03; break;
	case 6: val <<= 3; val &= 0x18; val |= (*top >> 5) & 0x07; break;
	case 7: val <<= 4; val &= 0x10; val |= (*top >> 4) & 0x0f; break;
	}
	bit->bitpos += 5;
	return val;
}

int InputBits(BIT_FILE *bit, int count)
{
	int val = 0;
	for(int i = 0; i < count; ++i) {
		val += val;
		if(*(bit->top + (bit->bitpos >> 3)) & bitTbl[bit->bitpos & 7]) val++;
		bit->bitpos++;
	}
	return val;
}

int InputBit(BIT_FILE *bit)
{
	return InputBits(bit, 1);
}

static void ExtractOffsetForVDP2(const uint8_t *image, uint8_t *out, int ofs, int t)
{
	uint32_t w = TakeShort(image); image += 2;
	uint32_t h = TakeShort(image); image += 2;
	uint32_t p = *image++;

	BIT_FILE bf;
	bf.top = image;
	bf.bitpos = 0;

	int s = w * h;
	int j = 0;
	while(s > 0) { 
		j = ExtractFLAT(&bf, &lineBuff[j], (w - j), p);
		const uint8_t *in = &lineBuff[0];
		uint32_t i = w;
		while(i != 0) {
			int c = *in++;
			if(c != t) *out = c + ofs;
			out++;
			i--;
		}
		out += 1024 - w;
		s -= w;
		if(j < 0) {
			j = -j;
			in = &lineBuff[w];
			for(i=0; i<j; ++i) lineBuff[i] = *in++;
		}
	}
}

void ExtractBitImageOfs(const uint8_t *ptr, int x, int y, int o, int t)
{
	int l = TakeShort(ptr);
	if(x < 0) x = (640 - l) >> 1;
	l = TakeShort(ptr + 2);
	if(y < 0) y = (448 - l) >> 1; 
	uint8_t *out = get_VDP2_VRAM_TOP() + x + (y << 10); 
	ExtractOffsetForVDP2(ptr, out, o, t);
}

#pragma once
//=========================================================================//
/*! @file
	@brief  CD Audio Header / Necronomicon
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
/*----------------------------------------------/
/	NECRONOMICON CD-Audio			/
/----------------------------------------------*/
#define CDA_MENU		2

#define CDA_ARK_SINGLE_START	3
#define CDA_ARK_SINGLE_PLAY	4
#define CDA_ARK_MULTI_READY	5
#define CDA_ARK_MULTI_START	6
#define CDA_ARK_MULTI_PLAY	7
#define CDA_ARK_ASYLUM_START	8
#define CDA_ARK_ASYLUM_PLAY	9
#define CDA_ARK_CEMETERY_START	10
#define CDA_ARK_CEMETERY_PLAY	11
#define CDA_ARK_DEATH_START	12
#define CDA_ARK_DEATH_PLAY	13
#define CDA_ARK_CREATION_START	14
#define CDA_ARK_CREATION_PLAY	15
#define CDA_ARK_SOUL_START	16
#define CDA_ARK_SOUL_PLAY	17

#define CDA_BLD_SINGLE_START	18
#define CDA_BLD_SINGLE_PLAY	19
#define CDA_BLD_MULTI_READY	20
#define CDA_BLD_MULTI_START	21
#define CDA_BLD_MULTI_PLAY	22
#define CDA_BLD_MACHINE_START	23
#define CDA_BLD_MACHINE_PLAY	24
#define CDA_BLD_ECLIPSE_START	25
#define CDA_BLD_ECLIPSE_PLAY	26
#define CDA_BLD_ANGEL_START	27
#define CDA_BLD_ANGEL_PLAY	28
#define CDA_BLD_GOD_START	29
#define CDA_BLD_GOD_PLAY	30
#define CDA_BLD_SOUL_START	31
#define CDA_BLD_SOUL_PLAY	32

#define CDA_DRM_SINGLE_START	33
#define CDA_DRM_SINGLE_PLAY	34
#define CDA_DRM_MULTI_READY	35
#define CDA_DRM_MULTI_START	36
#define CDA_DRM_MULTI_PLAY	37
#define CDA_DRM_GATE_START	38
#define CDA_DRM_GATE_PLAY	39
#define CDA_DRM_WOOD_START	40
#define CDA_DRM_WOOD_PLAY	41
#define CDA_DRM_MOON_START	42
#define CDA_DRM_MOON_PLAY	43
#define CDA_DRM_NECRO_START	44
#define CDA_DRM_NECRO_PLAY	45
#define CDA_DRM_SOUL_START	46
#define CDA_DRM_SOUL_PLAY	47

/*----------------------------------------------/
/	NECRONOMICON general			/
/----------------------------------------------*/
#define SG_A			0
#define SG_B			1
#define SG_C			2
#define SG_D			3
#define SG_E			4
#define SG_F			5
#define SG_G			6
#define SG_H			7

#define SFX_FLIPPER		0
#define SFX_SLINGSHOT		1
#define	SFX_BALL_HIT		2
#define SFX_BALL_LOAD		3
#define SFX_BALL_LOCK		4
#define SFX_BALL_EJECT		5
#define SFX_PLUNGER_SHOT	6
#define SFX_VUK			7
#define SFX_JET_BUMPER		8
#define SFX_SUPER_JET_BUMPER	9
#define SFX_JET_BUMPER_AMBIENT	10
#define SFX_SACRIFICIAL_DRUMS	11
#define SFX_PSYCHO_SAVE		12
#define SFX_TIME_BACK		13
#define SFX_TOP_LANE		14
#define SFX_SPOT_TARGET		15
#define SFX_DROP_TARGET		16
#define SFX_DROP_TARGET_RESET	17
#define SFX_DEATHWATCH_AWARD	18
#define SFX_MAZE_AWARD		19
#define SFX_KICKBACK		20
#define SFX_KICKBACK_COMEBACK	21
#define SFX_ROUND_JACKPOT	22
#define SFX_SOUL_AWARD		23
#define SFX_EXTRABALL_LIT	24
#define SFX_EXTRABALL_AWARD	25
#define SFX_OUT_LANE		26
#define SFX_FLIPPER_DOWN	27
#define SFX_JACKPOT		28
#define SFX_MILLION_GRAIL	29

#define SFX_RAMP		32
#define SFX_ARK_RAMP		32
#define SFX_ARK_NOP_0		33
#define SFX_ARK_ROUND_START	34
#define SFX_ARK_LANE		35
#define SFX_ARK_NOP_1		36
#define SFX_ARK_WITCHCRAFT_LIT	37
#define SFX_ARK_WITCHCRAFT_AWD	38
#define SFX_ARK_BUMPER		39
#define SFX_ARK_SLINGSHOT	40
#define SFX_ARK_NOP_4		41
#define SFX_ARK_NOP_5		42
#define SFX_ARK_JACKPOT		43
#define SFX_ARK_SUPER_JACKPOT	44
#define SFX_ARK_SPIRITS_JACKPOT	45
#define SFX_ARK_DARK_JACKPOT	46
#define SFX_ARK_GATE_OPEN	47
#define SFX_ARK_NOP_6		48
#define SFX_ARK_NOP_7		49
#define SFX_ARK_NOP_8		50
#define SFX_ARK_NOP_9		51
#define SFX_ARK_ASYLUM_AWARD	52
#define SFX_ARK_CEME_YES_AWARD	53
#define SFX_ARK_CEME_NO_AWARD	54
#define SFX_ARK_DEATH_AWARD	55
#define SFX_ARK_CREATION_AWARD	56
#define SFX_ARK_CREATION_RESTA	57

#define SFX_CLT_RAMP		32
#define SFX_CLT_NOP_0		33
#define SFX_CLT_ROUND_START	34
#define SFX_CLT_LANE		35
#define SFX_CLT_NOP_1		36
#define SFX_CLT_ANCIENT_LIT	37
#define SFX_CLT_ANCIENT_AWARD	38
#define SFX_CLT_BUMPER		39
#define SFX_CLT_SLINGSHOT	40
#define SFX_CLT_NOP_4		41
#define SFX_CLT_NOP_5		42
#define SFX_CLT_JACKPOT		43
#define SFX_CLT_SUPER_JACKPOT	44
#define SFX_CLT_POWER_JACKPOT	45
#define SFX_CLT_MACHINE_JACKPOT	46
#define SFX_CLT_FULL_CHARGE	47
#define SFX_CLT_NOP_6		48
#define SFX_CLT_NOP_7		49
#define SFX_CLT_NOP_8		50
#define SFX_CLT_NOP_9		51
#define SFX_CLT_LUNAR_AWARD	52
#define SFX_CLT_SOLAR_AWARD	53
#define SFX_CLT_ECLIPSE_AWARD	54
#define SFX_CLT_ANGELS_AWARD	55
#define SFX_CLT_DESTR_AWARD	56
#define SFX_CLT_DESTR_ADD_AWARD	57

#define SFX_DRM_RAMP		32
#define SFX_DRM_NOP_0		33
#define SFX_DRM_ROUND_START	34
#define SFX_DRM_LANE		35
#define SFX_DRM_NOP_1		36
#define SFX_DRM_DREAMER_LIT	37
#define SFX_DRM_DREAMER_AWARD	38
#define SFX_DRM_BUMPER		39
#define SFX_DRM_SLINGSHOT	40
#define SFX_DRM_NOP_4		41
#define SFX_DRM_NOP_5		42
#define SFX_DRM_JACKPOT		43
#define SFX_DRM_NIGHT_JACKPOT	44
#define SFX_DRM_NIGHT_AWARD	45
#define SFX_DRM_NIGHT_LOCK_RDY	46
#define SFX_DRM_NIGHT_LOCKED	47
#define SFX_DRM_NOP_6		48
#define SFX_DRM_NOP_7		49
#define SFX_DRM_NOP_8		50
#define SFX_DRM_NOP_9		51
#define SFX_DRM_MOON_AWARD	52
#define SFX_DRM_SILVER_AWARD	53
#define SFX_DRM_WOOD_AWARD	54
#define SFX_DRM_NECRO_AWARD	55
#define SFX_DRM_NECRO_ADD_AWARD	56
#define SFX_DRM_NOP_10		57
#define SFX_DRM_FIRE		58
#define SFX_DRM_MAGNA_LOCK	59

#define SFX_MENU_SELECT		32
#define SFX_MENU_ARKHAM		33
#define SFX_MENU_BLOODY		34
#define SFX_MENU_DLANDS		35

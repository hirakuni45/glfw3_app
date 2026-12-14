# -*- tab-width : 4 -*-
#=========================================================================
#   @file
#	@brief  SH-2 DisAssembler
#	@author 平松邦仁 (hira@rvf-rc45.net)
#	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
#				Released under the MIT license @n
#				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
#=========================================================================
TARGET		=	sh2dis

# 'debug' or 'release'
BUILD		=	release

VPATH		=	../common

CSOURCES	=

PSOURCES	=	main.cpp \
				$(VPATH)/core/device.cpp

# C++ version
CPP_VER		=	-std=c++20

# C++ include path for application
PINC_APP	=	. ../common
# C include path for application
CINC_APP	=	. ../common

# User include path
INC_USR		=
# User(optional) link library
LIBS_USR	=
# User library path 
LIB_DIR_USR	=
# cmpiler flags (-Dxxx)
CFLAGS		=
PFLAGS		=

RUN_PARA	=	-2 TMOTION.SH2 > list.txt

-include $(VPATH)/makefile

-include $(DEPENDS)

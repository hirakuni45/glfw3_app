#pragma once
//=========================================================================//
/*! @file
	@brief  SH-1/2/DSP DisAssembler
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <format>
#include <unordered_map>
#include <set>

namespace SH {

// SH-1/SH-2/SH-DSP ソフトウェアーマニュアル、５．命令セット表から抜粋
// して、変換したもの・・・
//
// 命令（オペランド）
// 命令（アドレッシング）
// 動作概略
// 命令コード
// ステート
// T ビット
// (適用命令) SH-1
// (適用命令) SH-2
// (適用命令) SH-DSP
static const char* table_MOV[] = {
#include "sh_mov.h"
nullptr
};
static const char* table_CALC[] = {
#include "sh_calc.h"
nullptr
};
static const char* table_MOD[] = {
#include "sh_mod.h"
nullptr
};
static const char* table_SHIFT[] = {
#include "sh_shift.h"
nullptr
};
static const char* table_BRANCH[] = {
#include "sh_branch.h"
nullptr
};
static const char* table_SYS1[] = {
#include "sh_sys1.h"
nullptr
};
static const char* table_SYS2[] = {
#include "sh_sys2.h"
nullptr
};

	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	/*!
		@brief	DisAsm クラス
	*/
	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	class disasm {
	public:

		static constexpr int FIRST_SPACE = 8;
		static constexpr int OPERAND_SPACE = 8;
		static constexpr int COMMENT_SPACE = 16;
		static constexpr int ASCII_MAX_NUM = 16;

		//-----------------------------------------------------------------//
		/*!
			@brief  CPU 種別
		*/
		//-----------------------------------------------------------------//
		enum class CPU_TYPE {
			SH_1,	/// SH-1
			SH_2,	/// SH-2
			SH_DSP	/// SH-DSP
		};


		//-----------------------------------------------------------------//
		/*!
			@brief  領域種別
		*/
		//-----------------------------------------------------------------//
		enum class AREA_TYPE {
			BYTE,	/// byte area
			WORD,	/// word(2 bytes) area
			LONG,	/// long(4 bytes) area
			ASCII,	/// ascii area
			SKIP,	/// skip area
		};


		//-----------------------------------------------------------------//
		/*!
			@brief  領域クラス
		*/
		//-----------------------------------------------------------------//
		struct AREA {
			AREA_TYPE	type;
			uint32_t	org;
			uint32_t	end;
			AREA() noexcept :
				type(AREA_TYPE::BYTE), org(0), end(0) { }
		};


		//-----------------------------------------------------------------//
		/*!
			@brief  出力ルールクラス
		*/
		//-----------------------------------------------------------------//
		struct OUT_RULE {
			int			ver_y;		/// version year
			int			ver_m;		/// version month
			int			ver_d;		/// version day
			std::string	filename;	/// ファイル名
			int			tab_num;	/// TAB 数
			bool		tab_space;	/// TAB 制御コードをスペースに変換
			bool		code_dump;	/// コードの値をコメントとしてダンプする場合
			int			opr_pos;	/// オペランド表示位置
			int			adr_pos;	/// アドレッシング表示位置(オペランド表示位置から)
			int			cmt_pos;	/// コメント表示位置（アドレッシング表示位置から）
			uint32_t	org;		/// 開始アドレス
			typedef std::vector<AREA> AREAS;
			AREAS		areas;

			OUT_RULE() noexcept :
				ver_y(0), ver_m(0), ver_d(0),
				filename(), tab_num(4),
				tab_space(false), code_dump(true),
				opr_pos(FIRST_SPACE), adr_pos(OPERAND_SPACE), cmt_pos(COMMENT_SPACE),
				org(0),
				areas()
				{ }
		};

	private:
		enum class Tbit {
			none,
			carry,
		};

		enum class ADRS_MODE {
			NONE,			/// 無し
			Simm_Rn,		/// #imm,Rn
			Idisp_PC_Rn,	/// @(disp,PC),Rn
			Rm_Rn,			/// Rm,Rn
			Rm_IRn,			/// Rm,@Rn
			IRm_Rn,			/// @Rm,Rn
			Rm_IMRn,		/// Rm,@-Rn
			IRmP_Rn,		/// @Rm+,Rn
			R0_Idisp_Rn,	/// R0,@(disp,Rn)
			Rm_Idisp_Rn,	/// Rm,@(disp,Rn)
			Idisp_Rm_R0,	/// @(disp,Rm),R0
			Idisp_Rm_Rn,	/// @(disp,Rm),Rn
			Rm_IR0_Rn,		/// Rm,@(R0,Rn)
			IR0_Rm_Rn,		/// @(R0,Rm),Rn
			R0_Idisp_GBR,	/// R0,@(disp,GBR)
			Idisp_GBR_R0,	/// @(disp,GBR),R0
			Idisp_PC_R0,	/// @(disp,PC),R0
			Rn,				/// Rn
			Simm_R0,		/// #imm,R0
			IRmP_IRnP,		/// @Rm+,@Rn+
			Simm_IR0_GBR,	/// #imm,@(R0,GBR)
			Rm,				/// Rm
			IRn,			/// @Rn
			label,			/// label
			IRm,			/// @Rm
			Rm_SR,			/// Rm,SR
			Rm_GBR,			/// Rm,GBR
			Rm_VBR,			/// Rm,VBR
			Rm_MOD,			/// Rm,MOD
			Rm_RE,			/// Rm,RE
			Rm_RS,			/// Rm,RS
			IRmP_SR,		/// @Rm+,SR
			IRmP_GBR,		/// @Rm+,GBR
			IRmP_VBR,		/// @Rm+,VBR
			IRmP_MOD,		/// @Rm+,MOD
			IRmP_RE,		/// @Rm+,RE
			IRmP_RS,		/// @Rm+,RS
			Idisp_PC,		/// @(disp,PC)
			Rm_MACH,		/// Rm,MACH
			Rm_MACL,		/// Rm,MACL
			Rm_PR,			/// Rm,PR
			Rm_DSR,			/// Rm,DSR
			Rm_A0,			/// Rm,A0
			Rm_X0,			/// Rm,X0
			Rm_X1,			/// Rm,X1
			Rm_Y0,			/// Rm,Y0
			Rm_Y1,			/// Rm,Y1
			IRmP_MACH,		/// @Rm+,MACH
			IRmP_MACL,		/// @Rm+,MACL
			IRmP_PR,		/// @Rm+,PR
			IRmP_DSR,		/// @Rm+,DSR
			IRmP_A0,		/// @Rm+,A0
			IRmP_X0,		/// @Rm+,X0
			IRmP_X1,		/// @Rm+,X1
			IRmP_Y0,		/// @Rm+,Y0
			IRmP_Y1,		/// @Rm+,Y1
			Simm,			/// #imm
			SR_Rn,			/// SR,Rn
			GBR_Rn,			/// GBR,Rn
			VBR_Rn,			/// VBR,Rn
			MOD_Rn,			/// MOD,Rn
			RE_Rn,			/// RE,Rn
			RS_Rn,			/// RS,Rn
			SR_IMRn,		/// SR,@-Rn
			GBR_IMRn,		/// GBR,@-Rn
			VBR_IMRn,		/// VBR,@-Rn
			NOD_IMRn,		/// MOD,@-Rn
			RE_IMRn,		/// RE,@-Rn
			RS_IMRn,		/// RS,@-Rn
			MACH_Rn,		/// MACH,Rn
			MACL_Rn,		/// MACL,Rn
			PR_Rn,			/// PR,Rn
			DSR_Rn,			/// DSR,Rn
			A0_Rn,			/// A0,Rn
			X0_Rn,			/// X0,Rn
			X1_Rn,			/// X1,Rn
			Y0_Rn,			/// Y0,Rn
			Y1_Rn,			/// Y1,Rn
			MACH_IMRn,		/// MACH,@-Rn
			MACL_IMRn,		/// MACL,@-Rn
			PR_IMRn,		/// PR,@-Rn
			DSR_IMRn,		/// DSR,@-Rn
			A0_IMRn,		/// A0,@-Rn
			X0_IMRn,		/// X0,@-Rn
			X1_IMRn,		/// X1,@-Rn
			Y0_IMRn,		/// Y0,@-Rn
			Y1_IMRn,		/// Y1,@-Rn
		};

		struct dis_table {
			std::string		opr;	// 命令
			std::string		adr;	// アドレッシング
			std::string		code;	// 命令コード
			uint16_t		code_mask;
			uint16_t		code_bits;
			uint16_t		i_mask;
			uint16_t		i_ris;
			uint16_t		d_mask;
			uint16_t		d_ris;
			uint16_t		n_mask;
			uint16_t		n_ris;
			uint16_t		m_mask;
			uint16_t		m_ris;
			uint16_t		cycle;	// ステート（命令サイクル）
			Tbit			tbit;	// T ビット
			bool			SH_1;	// SH-1
			bool			SH_2;	// SH-2
			bool			SH_DSP;	// SH-DSP
			bool			zero_exp;
			ADRS_MODE		adrs_mode;
			uint32_t		access_size;

			dis_table() : opr(), adr(),
				code(), code_mask(0), code_bits(0),
				i_mask(0), i_ris(0),
				d_mask(0), d_ris(0),
				n_mask(0), n_ris(0),
				m_mask(0), m_ris(0),
				cycle(0),
				tbit(Tbit::none),
				SH_1(false), SH_2(false), SH_DSP(false),
				zero_exp(false),
				adrs_mode(ADRS_MODE::NONE), access_size(0)
				{ }
		};
		typedef std::vector<dis_table> DIS_TABLES;
		DIS_TABLES	dis_tables_;

		typedef std::unordered_map<uint16_t, uint32_t> CODE_MAP;
		typedef std::unordered_map<uint16_t, CODE_MAP> MASK_MAP;
		MASK_MAP	mask_map_;

		typedef std::set<uint32_t> ADRS_SET;
		ADRS_SET	adrs_set_;

		OUT_RULE	out_rule_;

		uint32_t		prog_ofs_;
		const uint8_t*	prog_org_;
		uint32_t		prog_max_;


		int decimal_(const char* str) noexcept
		{
			int v = 0;
			char c;
			while((c = *str++) != 0) {
				v *= 10;
				if(c >= '0' && c <= '9') v += c - '0';
				else break;
			}
			return v;
		}

		int count_shift_(uint16_t mask) noexcept
		{
			if(mask == 0) return 0;

			int i = 0;
			while((mask & 1) == 0) {
				++i;
				mask >>= 1;
			}
			return i;
		}

		void build_code_(const char* code, dis_table& dst) noexcept
		{
			char c;
			while((c = *code++) != 0) {
				dst.code_mask <<= 1;
				dst.code_bits <<= 1;
				dst.i_mask <<= 1;
				dst.d_mask <<= 1;
				dst.n_mask <<= 1;
				dst.m_mask <<= 1;
				if(c == '0' || c == '1') {
					dst.code_mask |= 1;
					dst.code_bits |= c - '0';
				} else if(c == 'i') {
					dst.i_mask |= 1;
				} else if(c == 'd') {
					dst.d_mask |= 1;
				} else if(c == 'n') {
					dst.n_mask |= 1;
				} else if(c == 'm') {
					dst.m_mask |= 1;
				}
			}
			dst.i_ris = count_shift_(dst.i_mask);
			dst.d_ris = count_shift_(dst.d_mask);
			dst.n_ris = count_shift_(dst.n_mask);
			dst.m_ris = count_shift_(dst.m_mask);
		}

		ADRS_MODE scan_addressing_(const std::string& adrs) noexcept
		{
			ADRS_MODE am = ADRS_MODE::NONE;

			if(adrs.empty()) ;
			else if(adrs == "#imm,Rn") am = ADRS_MODE::Simm_Rn;
			else if(adrs == "@(disp,PC),Rn") am = ADRS_MODE::Idisp_PC_Rn;
			else if(adrs == "Rm,Rn") am = ADRS_MODE::Rm_Rn;
			else if(adrs == "Rm,@Rn") am = ADRS_MODE::Rm_IRn;
			else if(adrs == "@Rm,Rn") am = ADRS_MODE::IRm_Rn;
			else if(adrs == "Rm,@-Rn") am = ADRS_MODE::Rm_IMRn;
			else if(adrs == "@Rm+,Rn") am = ADRS_MODE::IRmP_Rn;
			else if(adrs == "R0,@(disp,Rn)") am = ADRS_MODE::R0_Idisp_Rn;
			else if(adrs == "Rm,@(disp,Rn)") am = ADRS_MODE::Rm_Idisp_Rn;
			else if(adrs == "@(disp,Rm),R0") am = ADRS_MODE::Idisp_Rm_R0;
			else if(adrs == "@(disp,Rm),Rn") am = ADRS_MODE::Idisp_Rm_Rn;
			else if(adrs == "Rm,@(R0,Rn)") am = ADRS_MODE::Rm_IR0_Rn;
			else if(adrs == "@(R0,Rm),Rn") am = ADRS_MODE::IR0_Rm_Rn;
			else if(adrs == "R0,@(disp,GBR)") am = ADRS_MODE::R0_Idisp_GBR;
			else if(adrs == "@(disp,GBR),R0") am = ADRS_MODE::Idisp_GBR_R0;
			else if(adrs == "@(disp,PC),R0") am = ADRS_MODE::Idisp_PC_R0;
			else if(adrs == "Rn") am = ADRS_MODE::Rn;
			else if(adrs == "#imm,R0") am = ADRS_MODE::Simm_R0;
			else if(adrs == "@Rm+,@Rn+") am = ADRS_MODE::IRmP_IRnP;
			else if(adrs == "#imm,@(R0,GBR)") am = ADRS_MODE::Simm_IR0_GBR;
			else if(adrs == "Rm") am = ADRS_MODE::Rm;
			else if(adrs == "@Rn") am = ADRS_MODE::IRn;
			else if(adrs == "label") am = ADRS_MODE::label;
			else if(adrs == "@Rm") am = ADRS_MODE::IRm;
			else if(adrs == "Rm,SR") am = ADRS_MODE::Rm_SR;
			else if(adrs == "Rm,GBR") am = ADRS_MODE::Rm_GBR;
			else if(adrs == "Rm,VBR") am = ADRS_MODE::Rm_VBR;
			else if(adrs == "Rm,MOD") am = ADRS_MODE::Rm_MOD;
			else if(adrs == "Rm,RE") am = ADRS_MODE::Rm_RE;
			else if(adrs == "Rm,RS") am = ADRS_MODE::Rm_RS;
			else if(adrs == "@Rm+,SR") am = ADRS_MODE::IRmP_SR;
			else if(adrs == "@Rm+,GBR") am = ADRS_MODE::IRmP_GBR;
			else if(adrs == "@Rm+,VBR") am = ADRS_MODE::IRmP_VBR;
			else if(adrs == "@Rm+,MOD") am = ADRS_MODE::IRmP_MOD;
			else if(adrs == "@Rm+,RE") am = ADRS_MODE::IRmP_RE;
			else if(adrs == "@Rm+,RS") am = ADRS_MODE::IRmP_RS;
			else if(adrs == "@(disp,PC)") am = ADRS_MODE::Idisp_PC;
			else if(adrs == "Rm,MACH") am = ADRS_MODE::Rm_MACH;
			else if(adrs == "Rm,MACL") am = ADRS_MODE::Rm_MACL;
			else if(adrs == "Rm,PR") am = ADRS_MODE::Rm_PR;
			else if(adrs == "Rm,DSR") am = ADRS_MODE::Rm_DSR;
			else if(adrs == "Rm,A0") am = ADRS_MODE::Rm_A0;
			else if(adrs == "Rm,X0") am = ADRS_MODE::Rm_X0;
			else if(adrs == "Rm,X1") am = ADRS_MODE::Rm_X1;
			else if(adrs == "Rm,Y0") am = ADRS_MODE::Rm_Y0;
			else if(adrs == "Rm,Y1") am = ADRS_MODE::Rm_Y1;
			else if(adrs == "@Rm+,MACH") am = ADRS_MODE::IRmP_MACH;
			else if(adrs == "@Rm+,MACL") am = ADRS_MODE::IRmP_MACL;
			else if(adrs == "@Rm+,PR") am = ADRS_MODE::IRmP_PR;
			else if(adrs == "@Rm+,DSR") am = ADRS_MODE::IRmP_DSR;
			else if(adrs == "@Rm+,A0") am = ADRS_MODE::IRmP_A0;
			else if(adrs == "@Rm+,X0") am = ADRS_MODE::IRmP_X0;
			else if(adrs == "@Rm+,X1") am = ADRS_MODE::IRmP_X1;
			else if(adrs == "@Rm+,Y0") am = ADRS_MODE::IRmP_Y0;
			else if(adrs == "@Rm+,Y1") am = ADRS_MODE::IRmP_Y1;
			else if(adrs == "#imm") am = ADRS_MODE::Simm;
			else if(adrs == "SR,Rn") am = ADRS_MODE::SR_Rn;
			else if(adrs == "GBR,Rn") am = ADRS_MODE::GBR_Rn;
			else if(adrs == "VBR,Rn") am = ADRS_MODE::VBR_Rn;
			else if(adrs == "MOD,Rn") am = ADRS_MODE::MOD_Rn;
			else if(adrs == "RE,Rn") am = ADRS_MODE::RE_Rn;
			else if(adrs == "RS,Rn") am = ADRS_MODE::RS_Rn;
			else if(adrs == "SR,@-Rn") am = ADRS_MODE::SR_IMRn;
			else if(adrs == "GBR,@-Rn") am = ADRS_MODE::GBR_IMRn;
			else if(adrs == "VBR,@-Rn") am = ADRS_MODE::VBR_IMRn;
			else if(adrs == "MOD,@-Rn") am = ADRS_MODE::NOD_IMRn;
			else if(adrs == "RE,@-Rn") am = ADRS_MODE::RE_IMRn;
			else if(adrs == "RS,@-Rn") am = ADRS_MODE::RS_IMRn;
			else if(adrs == "MACH,Rn") am = ADRS_MODE::MACH_Rn;
			else if(adrs == "MACL,Rn") am = ADRS_MODE::MACL_Rn;
			else if(adrs == "PR,Rn") am = ADRS_MODE::PR_Rn;
			else if(adrs == "DSR,Rn") am = ADRS_MODE::DSR_Rn;
			else if(adrs == "A0,Rn") am = ADRS_MODE::A0_Rn;
			else if(adrs == "X0,Rn") am = ADRS_MODE::X0_Rn;
			else if(adrs == "X1,Rn") am = ADRS_MODE::X1_Rn;
			else if(adrs == "Y0,Rn") am = ADRS_MODE::Y0_Rn;
			else if(adrs == "Y1,Rn") am = ADRS_MODE::Y1_Rn;
			else if(adrs == "MACH,@-Rn") am = ADRS_MODE::MACH_IMRn;
			else if(adrs == "MACL,@-Rn") am = ADRS_MODE::MACL_IMRn;
			else if(adrs == "PR,@-Rn") am = ADRS_MODE::PR_IMRn;
			else if(adrs == "DSR,@-Rn") am = ADRS_MODE::DSR_IMRn;
			else if(adrs == "A0,@-Rn") am = ADRS_MODE::A0_IMRn;
			else if(adrs == "X0,@-Rn") am = ADRS_MODE::X0_IMRn;
			else if(adrs == "X1,@-Rn") am = ADRS_MODE::X1_IMRn;
			else if(adrs == "Y0,@-Rn") am = ADRS_MODE::Y0_IMRn;
			else if(adrs == "Y1,@-Rn") am = ADRS_MODE::Y1_IMRn;
			else {
				std::cerr << std::format("Not decode addressing: '{}'", adrs) << std::endl;
			}
			return am;
		}

		uint32_t access_size_(const std::string& str) noexcept
		{
			if(str == "MOVA") {
				return 4;
			} else if(str == "LDRS") {
				return 2;
			} else if(str == "LDRE") {
				return 2;
			} else if(str == "MOV.W") {
				return 2;
			} else if(str == "MOV.L") {
				return 4;
			}
			return 1;
		}

		bool zero_exp_(const std::string& str) noexcept
		{
			// TST、AND、OR、XOR #imm は zerok 拡張
			const char* p = str.c_str();
			if(strncmp(p, "TST", 3) == 0) return true;
			else if(strncmp(p, "AND", 3) == 0) return true;
			else if(strncmp(p, "OR", 2) == 0) return true;
			else if(strncmp(p, "XOR", 3) == 0) return true;
			return false;
		}

		void build_table_(const char** top) noexcept
		{
			dis_table t;
			const char* p;
			int i = 0;
			while((p = *top++) != nullptr) {
				switch(i) {
				case 0:
					t.opr = p;
					break;
				case 1:
					t.adr = p;
					break;
				case 2:  // 
					break;
				case 3:
					t.code = p;
					break;
				case 4:
					t.cycle = decimal_(p);
					break;
				case 5:
					if(*p == '-') t.tbit = Tbit::none;
					break;
				case 6:
					if(*p == 'x' || *p == '1') t.SH_1 = true;
					else t.SH_1 = false;
					break;
				case 7:
					if(*p == 'x' || *p == '1') t.SH_2 = true;
					else t.SH_2 = false;
					break;
				case 8:
					if(*p == 'x' || *p == '1') t.SH_DSP = true;
					else t.SH_DSP = false;
					t.adrs_mode = scan_addressing_(t.adr);
					t.access_size = access_size_(t.opr);
					t.zero_exp = zero_exp_(t.opr);
					dis_tables_.push_back(t);
					break;
				default:
					break;
				}
				++i;
				if(i > 8) i = 0;
			}
			if(i != 0) {
				std::cout << "Analize fail....." << std::endl;
			}
		}

		void list_table() noexcept
		{
			for(const auto& t : dis_tables_) {
				std::cout << std::format("{}  {}  :  0x{:04X}, 0x{:04X}", t.opr, t.adr, t.code_mask, t.code_bits);
				if(t.n_mask != 0) {
					std::cout << std::format(", Rn: 0x{:04X}, {}", t.n_mask, t.n_ris);
				}
				if(t.m_mask != 0) {
					std::cout << std::format(", Rm: 0x{:04X}, {}", t.m_mask, t.m_ris);
				}
				std::cout << std::endl;
			}
		}

		static uint16_t big16_(const uint8_t* ptr) noexcept
		{
			uint16_t v = 0;
			v = *ptr++;
			v <<= 8;
			v |= *ptr;
			return v;
		}

		static uint32_t big32_(const uint8_t* ptr) noexcept
		{
			uint32_t v = 0;
			v = *ptr++;
			v <<= 8;
			v |= *ptr++;
			v <<= 8;
			v |= *ptr++;
			v <<= 8;
			v |= *ptr;
			return v;
		}

		enum class adrs_mode {
			none,
			imm,
			reg,
			idr,
			disp,
			err,
		};

		int count_str_size_(const std::string& str) const noexcept
		{
			const char* p = str.c_str();
			char ch;
			int i = 0;
			while((ch = *p++) != 0) {
				if(ch == '\t') {
					i |= out_rule_.tab_num - 1;
					++i;
				} else {
					++i;
				}
			}
			return i;
		}

		void build_space_(std::string& spc, int len) const noexcept
		{
			while(count_str_size_(spc) < len) {
				if(out_rule_.tab_space) spc += ' ';
				else spc += '\t';
			}
		}

		void list_pc_relative_(uint32_t a, const dis_table& t, std::string& cmt) const noexcept
		{
			uint32_t ofs = a - prog_ofs_;
			if(ofs >= 0 && (ofs + t.access_size) <= prog_max_) {
				if(t.access_size == 2) {
					cmt += std::format(" 0x{:04X}", big16_(&prog_org_[ofs]));
				} else if(t.access_size == 4) {
					cmt += std::format(" 0x{:08X}", big32_(&prog_org_[ofs]));
				}
			} else {
				if(t.access_size == 2) {
					cmt += " 0x----";
				} else if(t.access_size == 4) {
					cmt += " 0x--------";
				}
			}
		}

		void disp_pc_offset_(uint32_t pc, const dis_table& t, uint32_t& a, uint32_t& d) const noexcept
		{
			d *= t.access_size;
			uint32_t pc_align = 0xffff'fffe;
			if(t.access_size == 4) pc_align &= 0xffff'fffc;
			a = ((pc + 2) & pc_align) + d;
		}

		static std::string conv_ascii_(uint8_t ch) noexcept
		{
			std::string out;
			if(ch >= 0x20 && ch <= 0x7f) {
				if(ch == '"') out = "\\\"";
				else if(ch == '\\') out = "\\\\";
				else out = static_cast<char>(ch);
			} else if(ch < 0x20) {
				switch(ch) {
				case 0x00:
					out = "\\0";  // 0
					break;
				case 0x09:
					out = "\\t";  // TAB
					break;
				case 0x0A:
					out = "\\n";  // LF
					break;
				case 0x0D:
					out = "\\r";  // CR
					break;
				case 0x07:
					out = "\\a";  // BELL
					break;
				case 0x08:
					out = "\\b";  // BS
					break;
				default:
					out = std::format("\\x{:x}", ch);
					break;
				}
			} else {
				out = std::format("\\x{:x}", ch);
			}
			return out;
		}

		static std::string disp_comment_data_(uint32_t pc, uint32_t code, int len = 2) noexcept
		{
			std::string out;
			if(len <= 0) return out;

			if(len == 1) {
				out = std::format("// {:06X}: 0x{:02X} ", pc, code & 0xff);
			} else if(len == 2) {
				out = std::format("// {:06X}: 0x{:04X} ", pc, code & 0xffff);
			} else {
				out = std::format("// {:06X}: 0x{:08X} ", pc, code);
			}
			out += '"';
			if(len == 1) {
				out += conv_ascii_(code & 0xff);
			} else if(len == 2) {
				out += conv_ascii_(code >> 8);
				out += conv_ascii_(code & 0xff);
			} else {
				out += conv_ascii_((code >> 24) & 0xff);
				out += conv_ascii_((code >> 16) & 0xff);
				out += conv_ascii_((code >> 8) & 0xff);
				out += conv_ascii_(code & 0xff);
			}
			out += '"';
			return out;
		}

		std::string addressing_(uint32_t pc, const dis_table& t, uint16_t code) noexcept
		{
			std::string out;
			std::string cmt;

			switch(t.adrs_mode) {
			case ADRS_MODE::NONE:			/// 無し
				break;
			case ADRS_MODE::Simm_Rn:		/// #imm,Rn
				{
					int16_t i = ((code & t.i_mask) >> t.i_ris);
					if(t.zero_exp) {
					} else if(t.i_mask == 0xff && (i & 0x80) != 0) {
						i |= 0xff00;
					}
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("#{},R{:X}", i, rn);
				}
				break;
			case ADRS_MODE::Idisp_PC_Rn:	/// @(disp,PC),Rn
				{
					uint32_t d = ((code & t.d_mask) >> t.d_ris);
					uint32_t a;
					disp_pc_offset_(pc, t, a, d);
					adrs_set_.insert(a);
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("L{:06X},R{:X}", a, rn);
					cmt = std::format("@({},PC),R{:X}", d, rn);
					list_pc_relative_(a, t, cmt);
				}
				break;
			case ADRS_MODE::Rm_Rn:			/// Rm,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},R{:X}", rm, rn);
				}
				break;
			case ADRS_MODE::Rm_IRn:			/// Rm,@Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},@R{:X}", rm, rn);
				}
				break;
			case ADRS_MODE::IRm_Rn:			/// @Rm,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X},R{:X}", rm, rn);
				}
				break;
			case ADRS_MODE::Rm_IMRn:		/// Rm,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},@-R{:X}", rm, rn);
				}
				break;
			case ADRS_MODE::IRmP_Rn:		/// @Rm+,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,R{:X}", rm, rn);
				}
				break;
			case ADRS_MODE::R0_Idisp_Rn:	/// R0,@(disp,Rn)
				{
					uint16_t d = ((code & t.d_mask) >> t.d_ris);
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("R0,@({},R{:X})", d, rn);
				}
				break;
			case ADRS_MODE::Rm_Idisp_Rn:	/// Rm,@(disp,Rn)
				{
					uint16_t d = ((code & t.d_mask) >> t.d_ris);
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},@({},R{:X})", rm, d, rn);
				}
				break;
			case ADRS_MODE::Idisp_Rm_R0:	/// @(disp,Rm),R0
				{
					uint16_t d = ((code & t.d_mask) >> t.d_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@({},R{:X}),R0", d, rm);
				}
				break;
			case ADRS_MODE::Idisp_Rm_Rn:	/// @(disp,Rm),Rn
				{
					uint16_t d = ((code & t.d_mask) >> t.d_ris);
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@({},R{:X}),R{:X}", rm, d, rn);
				}
				break;
			case ADRS_MODE::Rm_IR0_Rn:		/// Rm,@(R0,Rn)
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},@(R0,R{:X})", rm, rn);
				}
				break;
			case ADRS_MODE::IR0_Rm_Rn:		/// @(R0,Rm),Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@(R0,R{:X}),R{:X}", rm, rn);
				}
				break;
			case ADRS_MODE::R0_Idisp_GBR:	/// R0,@(disp,GBR)
				{
					uint16_t d = ((code & t.d_mask) >> t.d_ris);
					out = std::format("R0,@({},GBR)", d);
				}
				break;
			case ADRS_MODE::Idisp_GBR_R0:	/// @(disp,GBR),R0
				{
					uint16_t d = ((code & t.d_mask) >> t.d_ris);
					out = std::format("@({},GBR),R0", d);
				}
				break;
			case ADRS_MODE::Idisp_PC_R0:	/// @(disp,PC),R0
				{
					uint32_t d = ((code & t.d_mask) >> t.d_ris);
					uint32_t a;
					disp_pc_offset_(pc, t, a, d);
					adrs_set_.insert(a);
					int rn = 0;
					out = std::format("L{:06X},R{:X}", a, rn);
					cmt = std::format("@({},PC),R{:X}", d, rn);
					list_pc_relative_(a, t, cmt);
				}
				break;
			case ADRS_MODE::Rn:				/// Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("R{:X}", rn);
				}
				break;
			case ADRS_MODE::Simm_R0:		/// #imm,R0
				{
					int16_t i = ((code & t.i_mask) >> t.i_ris);
					if(t.zero_exp) {
					} else if(t.i_mask == 0xff && (i & 0x80) != 0) {
						i |= 0xff00;
					}
					out = std::format("#{},R0", i);
				}
				break;
			case ADRS_MODE::IRmP_IRnP:		/// @Rm+,@Rn+
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,@R{:X}+", rm, rn);
				}
				break;
			case ADRS_MODE::Simm_IR0_GBR:	/// #imm,@(R0,GBR)
				{
					int16_t i = ((code & t.i_mask) >> t.i_ris);
					if(t.zero_exp) {
					} else if(t.i_mask == 0xff && (i & 0x80) != 0) {
						i |= 0xff00;
					}
					out = std::format("#{},@(R0,GBR)", i);
				}
				break;
			case ADRS_MODE::Rm:			/// Rm
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X}", rm);
				}
				break;
			case ADRS_MODE::IRn:			/// @Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("@R{:X}", rn);
				}
				break;
			case ADRS_MODE::label:			/// label
				{
					int16_t d = ((code & t.d_mask) >> t.d_ris);
					if(t.d_mask == 0xff) {
						if((d & 0x80) != 0) d |= 0xff00;
					} else if(t.d_mask == 0xfff) {
						if((d & 0x800) != 0) d |= 0xf000;
					} else {
						std::cerr << std::format("Illegal label mask: {:04X}", t.d_mask) << std::endl;
					}
					d *= 2;
					auto a = static_cast<uint32_t>(static_cast<int32_t>(pc) + 4 + static_cast<int32_t>(d));
					out = std::format("L{:06X}", a);
					adrs_set_.insert(a);
				}
				break;
			case ADRS_MODE::IRm:			/// @Rm
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}", rm);
				}
				break;
			case ADRS_MODE::Rm_SR:			/// Rm,SR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},SR", rm);
				}
				break;
			case ADRS_MODE::Rm_GBR:			/// Rm,GBR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},GBR", rm);
				}
				break;
			case ADRS_MODE::Rm_VBR:			/// Rm,VBR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},VBR", rm);
				}
				break;
			case ADRS_MODE::Rm_MOD:			/// Rm,MOD
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},MOD", rm);
				}
				break;
			case ADRS_MODE::Rm_RE:			/// Rm,RE
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},RE", rm);
				}
				break;
			case ADRS_MODE::Rm_RS:			/// Rm,RS
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},RS", rm);
				}
				break;
			case ADRS_MODE::IRmP_SR:		/// @Rm+,SR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,SR", rm);
				}
				break;
			case ADRS_MODE::IRmP_GBR:		/// @Rm+,GBR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,GBR", rm);
				}
				break;
			case ADRS_MODE::IRmP_VBR:		/// @Rm+,VBR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,VBR", rm);
				}
				break;
			case ADRS_MODE::IRmP_MOD:		/// @Rm+,MOD
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,MOD", rm);
				}
				break;
			case ADRS_MODE::IRmP_RE:		/// @Rm+,RE
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,RE", rm);
				}
				break;
			case ADRS_MODE::IRmP_RS:		/// @Rm+,RS
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,RS", rm);
				}
				break;
			case ADRS_MODE::Idisp_PC:		/// @(disp,PC)
				{
					uint32_t d = ((code & t.d_mask) >> t.d_ris);
					uint32_t a;
					disp_pc_offset_(pc, t, a, d);
					adrs_set_.insert(a);
					int rn = 0;
					out = std::format("L{:06X}", a);
					cmt = std::format("@({},PC)", d);
					list_pc_relative_(a, t, cmt);
				}
				break;
			case ADRS_MODE::Rm_MACH:		/// Rm,MACH
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},MACH", rm);
				}
				break;
			case ADRS_MODE::Rm_MACL:		/// Rm,MACL
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},MACL", rm);
				}
				break;
			case ADRS_MODE::Rm_PR:			/// Rm,PR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},PR", rm);
				}
				break;
			case ADRS_MODE::Rm_DSR:			/// Rm,DSR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},DSR", rm);
				}
				break;
			case ADRS_MODE::Rm_A0:			/// Rm,A0
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},A0", rm);
				}
				break;
			case ADRS_MODE::Rm_X0:			/// Rm,X0
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},X0", rm);
				}
				break;
			case ADRS_MODE::Rm_X1:			/// Rm,X1
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},X1", rm);
				}
				break;
			case ADRS_MODE::Rm_Y0:			/// Rm,Y0
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},Y0", rm);
				}
				break;
			case ADRS_MODE::Rm_Y1:			/// Rm,Y1
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("R{:X},Y1", rm);
				}
				break;
			case ADRS_MODE::IRmP_MACH:		/// @Rm+,MACH
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,MACH", rm);
				}
				break;
			case ADRS_MODE::IRmP_MACL:		/// @Rm+,MACL
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,MACL", rm);
				}
				break;
			case ADRS_MODE::IRmP_PR:		/// @Rm+,PR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,PR", rm);
				}
				break;
			case ADRS_MODE::IRmP_DSR:		/// @Rm+,DSR
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,DSR", rm);
				}
				break;
			case ADRS_MODE::IRmP_A0:		/// @Rm+,A0
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,A0", rm);
				}
				break;
			case ADRS_MODE::IRmP_X0:		/// @Rm+,X0
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,X0", rm);
				}
				break;
			case ADRS_MODE::IRmP_X1:		/// @Rm+,X1
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,X1", rm);
				}
				break;
			case ADRS_MODE::IRmP_Y0:		/// @Rm+,Y0
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,Y0", rm);
				}
				break;
			case ADRS_MODE::IRmP_Y1:		/// @Rm+,Y1
				{
					int rm = ((code & t.m_mask) >> t.m_ris);
					out = std::format("@R{:X}+,Y1", rm);
				}
				break;
			case ADRS_MODE::Simm:			/// #imm
				{
					uint8_t i = ((code & t.i_mask) >> t.i_ris);
					out = std::format("#{}", i);
				}
				break;
			case ADRS_MODE::SR_Rn:			/// SR,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("SR,R{:X}", rn);
				}
				break;
			case ADRS_MODE::GBR_Rn:			/// GBR,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("GBR,R{:X}", rn);
				}
				break;
			case ADRS_MODE::VBR_Rn:			/// VBR,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("VBR,R{:X}", rn);
				}
				break;
			case ADRS_MODE::MOD_Rn:			/// MOD,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("MOD,R{:X}", rn);
				}
				break;
			case ADRS_MODE::RE_Rn:			/// RE,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("RE,R{:X}", rn);
				}
				break;
			case ADRS_MODE::RS_Rn:			/// RS,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("RS,R{:X}", rn);
				}
				break;
			case ADRS_MODE::SR_IMRn:		/// SR,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("SR,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::GBR_IMRn:		/// GBR,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("GBR,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::VBR_IMRn:		/// VBR,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("VBR,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::NOD_IMRn:		/// MOD,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("MOD,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::RE_IMRn:		/// RE,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("RE,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::RS_IMRn:		/// RS,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("RS,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::MACH_Rn:		/// MACH,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("MACH,R{:X}", rn);
				}
				break;
			case ADRS_MODE::MACL_Rn:		/// MACL,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("MACL,R{:X}", rn);
				}
				break;
			case ADRS_MODE::PR_Rn:			/// PR,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("PR,R{:X}", rn);
				}
				break;
			case ADRS_MODE::DSR_Rn:			/// DSR,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("DSR,R{:X}", rn);
				}
				break;
			case ADRS_MODE::A0_Rn:			/// A0,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("A0,R{:X}", rn);
				}
				break;
			case ADRS_MODE::X0_Rn:			/// X0,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("X0,R{:X}", rn);
				}
				break;
			case ADRS_MODE::X1_Rn:			/// X1,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("X1,R{:X}", rn);
				}
				break;
			case ADRS_MODE::Y0_Rn:			/// Y0,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("Y0,R{:X}", rn);
				}
				break;
			case ADRS_MODE::Y1_Rn:			/// Y1,Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("Y1,R{:X}", rn);
				}
				break;
			case ADRS_MODE::MACH_IMRn:		/// MACH,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("MACH,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::MACL_IMRn:		/// MACL,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("MACL,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::PR_IMRn:		/// PR,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("PR,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::DSR_IMRn:		/// DSR,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("DSR,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::A0_IMRn:		/// A0,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("A0,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::X0_IMRn:		/// X0,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("X0,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::X1_IMRn:		/// X1,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("X1,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::Y0_IMRn:		/// Y0,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("Y0,@-R{:X}", rn);
				}
				break;
			case ADRS_MODE::Y1_IMRn:		/// Y1,@-Rn
				{
					int rn = ((code & t.n_mask) >> t.n_ris);
					out = std::format("Y1,@-R{:X}", rn);
				}
				break;
			default:
				std::cerr << "Illegal addressing mode." << std::endl;
				break;
			}
			if(out_rule_.code_dump) {
				build_space_(out, out_rule_.cmt_pos);
				out += disp_comment_data_(pc, code);
				if(!cmt.empty()) {
					out += "  ";
					out += cmt;
				}
			} else {
				build_space_(out, out_rule_.cmt_pos);
				out += "// ";
				out += cmt;
			}
			
			return out;
		}

		int disp_data_const_(AREA_TYPE at, uint32_t pc, const uint8_t* ptr, int max, std::string& out) const noexcept
		{
			std::string adr;
			uint32_t data;
			int len = 0;
			switch(at) {
			case AREA_TYPE::WORD:
				data = (ptr[0] << 8) | ptr[1];
				out = "DC.W";
				adr = std::format("0x{:04X}", data);
				len = 2;
				break;
			case AREA_TYPE::LONG:
				data = (ptr[0] << 24) | (ptr[1] << 16) | (ptr[2] << 8) | ptr[3];
				out = "DC.L";
				adr = std::format("0x{:08X}", data);
				len = 4;
				break;
			case AREA_TYPE::ASCII:
				if(max != 0) {
					out = "ASCII";
					adr += '"';
					len = 0;
					for(int i = 0; i < max; ++i) {
						if(i == ASCII_MAX_NUM) break;
						adr += conv_ascii_(*ptr);
						++ptr;
						++len;
					}
					adr += '"';
				}
				break;
			case AREA_TYPE::BYTE:
			default:
				data = ptr[0];
				out = "DC.B";
				adr = std::format("0x{:02X}", data);
				len = 1;
				break;
			}

			build_space_(out, out_rule_.adr_pos);
			build_space_(adr, out_rule_.cmt_pos);
			if(at == AREA_TYPE::ASCII) {
				adr += std::format("  // {:06X}:", pc);
			} else {
				adr += disp_comment_data_(pc, data, len); 
			}
			out += adr;
			return len;
		}

		bool pass0_(CPU_TYPE typ, uint32_t pc, uint16_t code, std::string& out) noexcept
		{
			for(const auto& t : mask_map_) {
				auto bits = code & t.first;
				auto& map = t.second;
				auto it = map.find(bits);
				if(it != map.end()) {
					const auto& t = dis_tables_[it->second];
					if(typ == CPU_TYPE::SH_1 && !t.SH_1) continue;
					else if(typ == CPU_TYPE::SH_2 && !t.SH_2) continue;
					else if(typ == CPU_TYPE::SH_DSP && !t.SH_DSP) continue;

					if((code & t.code_mask) != t.code_bits) continue;

					out = std::format("{}", t.opr);

					std::string adr = addressing_(pc, t, code);
					if(!adr.empty()) {
						build_space_(out, out_rule_.adr_pos);
						out += adr;
					}
					return true;
				}
			}
			uint8_t data[2];
			data[0] = code >> 8;
			data[1] = code & 0xff;
			disp_data_const_(AREA_TYPE::WORD, pc, data, 2, out);

			return false;
		}

	public:
		//-----------------------------------------------------------------//
		/*!
			@brief  コンストラクター
		*/
		//-----------------------------------------------------------------//
		disasm() noexcept : out_rule_(), prog_ofs_(0), prog_org_(nullptr), prog_max_(0) { }


		//-----------------------------------------------------------------//
		/*!
			@brief  初期化
		*/
		//-----------------------------------------------------------------//
		void initialize() noexcept
		{
			build_table_(table_MOV);
			build_table_(table_CALC);
			build_table_(table_MOD);
			build_table_(table_SHIFT);
			build_table_(table_BRANCH);
			build_table_(table_SYS1);
			build_table_(table_SYS2);

			for(auto& t : dis_tables_) {
				build_code_(t.code.c_str(), t);
			}

//			list_table();

			// マスクパターンの MAP 作成
			for(auto& t : dis_tables_) {
				CODE_MAP map;
				mask_map_.emplace(t.code_mask, map);
			}

//			for(const auto& t : mask_map_) {
//				std::cout << std::format("Mask: {:04X}", t.first) << std::endl;
//			}

			// マスクパターンにマッチするコードマップを作成
			for(size_t i = 0; i < dis_tables_.size(); ++i) {
				auto& t = dis_tables_[i];
				auto it = mask_map_.find(t.code_mask);
				if(it != mask_map_.end()) {
					auto& map = it->second;
					map.emplace(t.code_bits, i);
				}
			}
		}


		//-----------------------------------------------------------------//
		/*!
			@brief  出力ルール設定
			@param[in]	val		出力ルール
		*/
		//-----------------------------------------------------------------//
		void set_out_rule(const OUT_RULE& val) noexcept
		{
			out_rule_ = val;
		}


		//-----------------------------------------------------------------//
		/*!
			@brief  逆アセンブル
			@param[in]	typ		CPU タイプ
			@param[in]	src		ソース・ポインター
			@param[in]	max		最大サイズ（バイト数）
		*/
		//-----------------------------------------------------------------//
		void analize(CPU_TYPE typ, const void* src, uint32_t max) noexcept
		{
			static constexpr const char* tt[] = { "1", "2", "DSP" };
			std::cout << std::format("//-*- tab-width : {} -*-", out_rule_.tab_num) << std::endl;
			std::cout << std::format("//") << std::endl;
			std::cout << std::format("// SH-{} DisAssembler", tt[static_cast<int>(typ)]) << std::endl;
			std::cout << std::format("// File name: '{}' ({} bytes)", out_rule_.filename, max) << std::endl;
			std::cout << std::format("// Version {}.{:02}{:02}", (out_rule_.ver_y % 100), out_rule_.ver_m, out_rule_.ver_d) << std::endl;
			std::cout << std::format("//") << std::endl;
			{
				std::string tmp;
				build_space_(tmp, out_rule_.opr_pos);
				std::cout << tmp;
				tmp = ".ORG";
				build_space_(tmp, out_rule_.adr_pos);
				tmp += std::format("0x{:06X}", out_rule_.org);
				std::cout << tmp << std::endl;
			}

			auto ptr = static_cast<const uint8_t*>(src);
			prog_ofs_ = out_rule_.org;
			prog_org_ = ptr;
			prog_max_ = max;

			uint32_t pc = out_rule_.org;
			while(pc < (out_rule_.org + max)) {
				bool area = false;
				for(const auto& t : out_rule_.areas) {
					if(t.org <= pc && pc <= t.end) {
						if(t.type == AREA_TYPE::BYTE) {
							pc += 1;
							ptr += 1;
						} else if(t.type == AREA_TYPE::WORD) {
							pc += 2;
							ptr += 2;
						} else if(t.type == AREA_TYPE::LONG) {
							pc += 4;
							ptr += 4;
						} else if(t.type == AREA_TYPE::ASCII) {
							pc += 1;
							ptr += 1;
						} else if(t.type == AREA_TYPE::SKIP) {
							pc += 1;
							ptr += 1;
						}
						area = true;
						break;
					}
				}
				if(area) continue;

				if((pc & 1) != 0) {
					++pc;
					++ptr;
				}
				std::string out;
				auto code = big16_(ptr);
				pass0_(typ, pc, code, out);
				pc += 2;
				ptr += 2;
			}

			ptr = static_cast<const uint8_t*>(src);
			pc = out_rule_.org;
			while(pc < (out_rule_.org + max)) {
				auto it = adrs_set_.find(pc);
				if(it != adrs_set_.end()) {
					std::cout << std::format("L{:06X}:", *it) << std::endl;
				}

				bool area = false;
				for(const auto& t : out_rule_.areas) {
					if(t.org <= pc && pc <= t.end) {
						std::string spc;
						build_space_(spc, out_rule_.opr_pos);
						if(t.type == AREA_TYPE::SKIP) {
							std::cout << std::format("// Skip area: 0x{:06X} to 0x{:06X}", t.org, t.end) << std::endl;
							int len = t.end + 1 - pc;
							pc += len;
							ptr += len;
						} else {
							std::string out;
							int max = t.end + 1 - pc;
							auto len = disp_data_const_(t.type, pc, ptr, max, out);
							pc += len;
							ptr += len;
							std::cout << spc << out << std::endl;
						}
						area = true;
					}
				}
				if(area) continue;

				if((pc & 1) != 0) {
					std::string spc;
					build_space_(spc, out_rule_.opr_pos);
					std::string out;
					disp_data_const_(AREA_TYPE::BYTE, pc, ptr, 1, out);
					++pc;
					++ptr;
					std::cout << spc << out << std::endl;
				}

				std::string spc;
				build_space_(spc, out_rule_.opr_pos);
				std::string out;
				auto code = big16_(ptr);
				pass0_(typ, pc, code, out);
				std::cout << spc << out << std::endl;
				pc += 2;
				ptr += 2;
			}
		}
	};
}

#if 0
						std::string opr;
						std::string data;
						std::string cmt = std::format("// {:06X}", pc);
						if(t.type == AREA_TYPE::BYTE) {
							opr = "DC.B";
							data += std::format("0x{:02X}", *ptr);
							pc += 1;
							ptr += 1;
						} else if(t.type == AREA_TYPE::WORD) {
							opr = "DC.W";
							data += std::format("0x{:04X}", big16_(ptr));
							pc += 2;
							ptr += 2;
						} else if(t.type == AREA_TYPE::LONG) {
							opr = "DC.L";
							data = std::format("0x{:08X}", big32_(ptr));
							pc += 4;
							ptr += 4;
						} else if(t.type == AREA_TYPE::ASCII) {
							opr = "DC.B";
							uint8_t v = *ptr;
							if(v >= 0x20 && v <= 0x7F) {
								data = std::format("'{}'", v);
							} else {
								data = std::format("0x{:02X}", v);
							}
							pc += 1;
							ptr += 1;
						}
						std::string spc;
						build_space_(spc, out_rule_.opr_pos);
						build_space_(opr, out_rule_.adr_pos);
						std::cout << spc << opr;
						build_space_(data, out_rule_.cmt_pos);
						std::cout << data << cmt;
						std::cout << std::endl;
						area = true;
						break;
#endif
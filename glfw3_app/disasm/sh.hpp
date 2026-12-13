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

namespace SH {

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

		enum class CPU_TYPE {
			SH_1,
			SH_2,
			SH_DSP
		};

	private:
		enum class Tbit {
			none,
			carry,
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

			dis_table() : opr(), adr(),
				code(), code_mask(0), code_bits(0),
				i_mask(0), i_ris(0),
				d_mask(0), d_ris(0),
				n_mask(0), n_ris(0),
				m_mask(0), m_ris(0),
				cycle(0),
				tbit(Tbit::none),
				SH_1(false), SH_2(false), SH_DSP(false) { }
		};
		typedef std::vector<dis_table> DIS_TABLES;
		DIS_TABLES	dis_tables_;
		typedef std::unordered_map<uint16_t, uint32_t> CODE_MAP;
		CODE_MAP	mask_map_;
		CODE_MAP	code_map_;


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

		uint16_t big16_(const uint8_t* ptr) noexcept
		{
			uint16_t v = 0;
			v = *ptr++;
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

		void address_(const dis_table& t, uint16_t code, std::string& out) noexcept
		{
			const char* p = t.adr.c_str();
			char ch;
			int cnt = 0;
			adrs_mode am = adrs_mode::none;
			while((ch = *p++) != 0) {
				if(am == adrs_mode::err) break;

				switch(am) {
				case adrs_mode::none:
					if(ch == '#') {
						am = adrs_mode::imm;
						cnt = 0;
						out += ch;
					} else if(ch == 'R') {
						am = adrs_mode::reg;
						out += ch;
					} else if(ch == ',') {
						out += ch;
					} else if(ch == '@') {
						am = adrs_mode::idr;
						cnt = 0;
						out += ch;
					} else if(ch == '+') {
						out += ch;
					} else {
						std::cerr << "First mode error." << std::endl;
						am = adrs_mode::err;
					}
					break;
				case adrs_mode::imm:
					if(cnt == 0 && ch == 'i') {
						++cnt;
					} else if(cnt == 1 && ch == 'm') {
						++cnt;
					} else if(cnt == 2 && ch == 'm') {
						int8_t v = (code & t.i_mask) >> t.i_ris;
						out += std::format("{}", static_cast<int>(v));
						am = adrs_mode::none;
					} else {
						std::cerr << "Immidiate mode error." << std::endl;
						am = adrs_mode::err;
					}
					break;
				case adrs_mode::reg:
					if(ch == 'n') {
						out += std::format("{:X}", (code & t.n_mask) >> t.n_ris);
						am = adrs_mode::none;
					} else if(ch == 'm') {
						out += std::format("{:X}", (code & t.m_mask) >> t.m_ris);
						am = adrs_mode::none;
					} else if(ch == '0') {
						out += ch;
						am = adrs_mode::none;
					} else {
						std::cerr << "Register(n, m) mode error." << std::endl;
						am = adrs_mode::err;
					}
					break;
				case adrs_mode::idr:
					if(cnt == 0) {
						if(ch == '(') {
							++cnt;
							out += ch;
						} else if(ch == 'R') {
							out += ch;
							am = adrs_mode::reg;
						} else if(ch == '-') {
							out += ch;
							am = adrs_mode::none;
						} else {
							std::cerr << "Indirect ('(', 'R') mode error." << std::endl;
							am = adrs_mode::err;
						}
					} else if(cnt == 1 && ch == 'd') {
						++cnt;
					} else if(cnt == 2 && ch == 'i') {
						++cnt;
					} else if(cnt == 3 && ch == 's') {
						++cnt;
					} else if(cnt == 4 && ch == 'p') {
						++cnt;
						int8_t v = (code & t.d_mask) >> t.d_ris;
						out += std::format("{}", v);
					} else if(cnt == 5 && ch == ',') {
						++cnt;
						out += ch;
					} else if(cnt == 6 && ch == 'P') {
						++cnt;
						out += ch;
					} else if(cnt == 7 && ch == 'C') {
						++cnt;
						out += ch;
					} else if(cnt == 8 && ch == ')') {
						am = adrs_mode::none;
						out += ch;
					} else {
						std::cerr << "'@(disp, PC)' mode error." << std::endl;
						am = adrs_mode::err;
					}
					break;
				default:
					std::cerr << "Illegual address mode." << std::endl;
					break;
				}
			}
		}

		int pass0_(uint16_t code, std::string& out) noexcept
		{
			for(const auto& t : dis_tables_) {
				if((code & t.code_mask) == t.code_bits) {
					out = std::format("{}", t.opr);
					out += ' ';
					address_(t, code, out);
					return 2;
				}
			}
			return 0;
		}

	public:
		//-----------------------------------------------------------------//
		/*!
			@brief  コンストラクター
		*/
		//-----------------------------------------------------------------//
		disasm() noexcept { }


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

			uint32_t mask_count = 0;
			for(uint32_t i = 0; i < dis_tables_.size(); ++i) {
				const auto& t = dis_tables_[i];
				auto ret = code_map_.emplace(t.code_mask, i);
				if(ret.second) {
					++mask_count;
				}
			}
			std::cout << "Code Mask: " << mask_count << std::endl;

			for(uint32_t i = 0; i < dis_tables_.size(); ++i) {
				const auto& t = dis_tables_[i]; 
				auto ret = code_map_.emplace(t.code_bits, i);
				if(!ret.second) {
					std::cout << "Fail emplace...: " << i << std::endl;
				}
			}

//			list_table();
		}


		//-----------------------------------------------------------------//
		/*!
			@brief  逆アセンブル
			@param[in]	src		ソース・ポインター
			@param[in]	max		最大サイズ（バイト数）
			@param[out]	out;	出力文字コンテナ
			@return	解析バイト数
		*/
		//-----------------------------------------------------------------//
		int analize(const void* src, uint32_t max, std::string& out) noexcept
		{
			auto ptr = static_cast<const uint8_t*>(src);
			if(max >= 2) {
				auto code = big16_(ptr);
				auto n = pass0_(code, out);
				if(max >= n) {
					return n;
				}
			}
			return 0;
		}
	};
}
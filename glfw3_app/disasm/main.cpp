//=========================================================================//
/*! @file
	@brief  SH-1/2/DSP DisAssembler @n
			2026/12/14: 最初のバージョン @n
			2026/12/15: 基本的機能を実装 @n
			2026/12/16: disp+PC の不具合を修正、機能の見直し @n
			2026/12/17: エリア機能の実装 @n
			2026/12/18: 細かい部分を色々修正 @n
			2026/12/19: disp付きPC相対アドレスの計算を修正 @n
			2026/12/19: レジスタ表記を１０進に変更 @n
			2026/12/19: エリア属性にラベル埋め込みを追加 @n
			2026/12/21: cleanup
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include "sh.hpp"
#include "file_io.hpp"
#include "input.hpp"
#include "string_utils.hpp"

namespace {

	static constexpr int version_y_ = 2026;
	static constexpr int version_m_ = 12;
	static constexpr int version_d_ = 21;

	SH::disasm disasm_;
	SH::disasm::OUT_RULE out_rule_;

	void help_(const char* cmd) noexcept
	{
		std::cout << std::format("SH-1/2/DSP DisAssembler Version {}.{:02}{:02}", (version_y_ % 100), version_m_, version_d_) << std::endl;
		std::cout << std::format("Copyright (C) 2026 Hiramatsu Kunihito (hira@rvf-rc45.net)") << std::endl;
		std::cout << std::format("usage:") << std::endl;
		std::cout << std::format("{} [options] [input-file]", utils::get_file_base(cmd)) << std::endl;
		std::cout << std::endl;
		std::cout << std::format("[options]:") << std::endl;
		std::cout << std::format("    -1                         SH-1 (defalut)") << std::endl;
		std::cout << std::format("    -2                         SH-2") << std::endl;
		std::cout << std::format("    -dsp                       SH-DSP") << std::endl;
		std::cout << std::format("    -t4                        TAB space 4 (default)") << std::endl;
		std::cout << std::format("    -t8                        TAB space 8") << std::endl;
		std::cout << std::format("    -ts                        Convert TAB codes to space codes") << std::endl;
		std::cout << std::format("    -org address               Start address") << std::endl;
		std::cout << std::format("    -area (BWLASl):org[,end]   Area zone (Byte/Word/Long/Ascii/Skip/label)") << std::endl;
		std::cout << std::format("    -af filename               Load area file") << std::endl;
		std::cout << std::format("    --verbose                  Verbose output") << std::endl;
		std::cout << std::endl;
	}

	bool add_area_(const char* str) noexcept
	{
		uint32_t size = 1;
		SH::disasm::AREA area;
		if(str[0] == 'B') area.type = SH::disasm::AREA_TYPE::BYTE;
		else if(str[0] == 'W') { area.type = SH::disasm::AREA_TYPE::WORD; size = 2; }
		else if(str[0] == 'L') { area.type = SH::disasm::AREA_TYPE::LONG; size = 4; }
		else if(str[0] == 'A') area.type = SH::disasm::AREA_TYPE::ASCII;
		else if(str[0] == 'S') { area.type = SH::disasm::AREA_TYPE::SKIP; size = 2; }
		else if(str[0] == 'l') { area.type = SH::disasm::AREA_TYPE::label; size = 4; }
		else return false;

		if(str[1] != ':') return false;

		uint32_t org = 0;
		uint32_t end = 0;
		if(strchr(&str[2], ',') != nullptr) {
			auto n = (utils::input("%x,%x", &str[2]) % org % end).num();
			if(n == 2) {
				end |= (size - 1);
			} else {
				std::cerr << std::format("AREA(,) zone convert error: {}", str) << std::endl;
				return false;
			}
		} else {
			auto n = (utils::input("%x", &str[2]) % org).num();
			if(n == 1) {
				end = org + (size - 1);
			} else {
				std::cerr << std::format("AREA() zone convert error: {}", str) << std::endl;
				return false;
			}
		}
		if(org > end) {
			std::cerr << std::format("Illegal area address: org:{:08X} > end:{:08X}", org, end) << std::endl;
			return false;
		}
		bool moderr = false;
		switch(area.type) {
		case SH::disasm::AREA_TYPE::WORD:
			if((org & 1) != 0) moderr = true;
			break;
		case SH::disasm::AREA_TYPE::LONG:
		case SH::disasm::AREA_TYPE::label:
			if((org & 3) != 0) moderr = true;
			break;
		default:
			break;
		}
		if(moderr) {
			std::cerr << std::format("Illegal area address (mod): org:{:08X}", org) << std::endl;
			return false;
		}
		area.org = org;
		area.end = end;
		out_rule_.areas.push_back(area);
		return true;
	}

	bool load_area_file_(const char* area_file) noexcept
	{
		utils::file_io in;
		if(!in.open(area_file, "rb")) {
			std::cerr << std::format("Can't open area file: '{}'", area_file) << std::endl;
			return false;
		}

		bool ret = true;
		while(!in.eof()) {
			auto l = in.get_line();
			auto ll = utils::strip_char(l, " \t");
			if(!add_area_(ll.c_str())) {
				ret = false;
				break;
			}
		}

		in.close();

		return ret;
	}
}

int main(int argc, char** argv)
{
	const char* filename = nullptr;
	auto cpu_type = SH::disasm::CPU_TYPE::SH_1;
	bool err = false;
	bool verbose = false;
	const char* org_address = nullptr;
	bool org = false;
	bool area = false;
	SH::disasm::AREA area_pads;
	const char* area_file = nullptr;
	bool af = false;
	for(int i = 1; i < argc; ++i) {
		const char* p = argv[i];
		if(*p == '-') {
			std::string opt = p;
			if(opt == "-1") cpu_type = SH::disasm::CPU_TYPE::SH_1;
			else if(opt == "-2") cpu_type = SH::disasm::CPU_TYPE::SH_2;
			else if(opt == "-dsp") cpu_type = SH::disasm::CPU_TYPE::SH_DSP;
			else if(opt == "-t4") out_rule_.tab_num = 4;
			else if(opt == "-t8") out_rule_.tab_num = 8;
			else if(opt == "-ts") out_rule_.tab_space = true;
			else if(opt == "-org") org = true;
			else if(opt == "-area") area = true;
			else if(opt == "-af") af = true;
			else if(opt == "--verbose") verbose = true;
			else {
				err = true;
			}
		} else {
			if(org) {
				org_address = argv[i];
				org = false;
			} else if(area) {
				if(!add_area_(argv[i])) {
					err = true;
				}
				area = false;
			} else if(af) {
				area_file = argv[i];
				af = false;
			} else {
				filename = argv[i];
			}
		}
	}

	uint32_t org_value = 0;
	if(org_address != nullptr) {
		if(!(utils::input("%x", org_address) % org_value).status()) {
			std::cerr << std::format("ORG address convert error: '{}'", org_address);
			err = true;
		} else {
			if((org_value & 1) != 0) {
				std::cerr << std::format("ORG address mod error: '0x{:08X}'", org_value) << std::endl;
				err = true;
			}
		}
	}

	// Load Area file
	if(area_file != nullptr) {
		load_area_file_(area_file);
	}

	if(verbose) {
		switch(cpu_type) {
		case SH::disasm::CPU_TYPE::SH_2:
			std::cout << "DisAssemble: SH-2" << std::endl;
			break;
		case SH::disasm::CPU_TYPE::SH_DSP:
			std::cout << "DisAssemble: SH-DSP" << std::endl;
			break;
		default:
			std::cout << "DisAssemble: SH-1" << std::endl;
			break;
		}

		if(filename != nullptr) {
			std::cout << std::format("Input file name: '{}'", filename) << std::endl;
		} else {
			std::cout << std::format("Input file name: NULL") << std::endl;
		}

		if(area_file != nullptr) {
			std::cout << std::format("Area file name: '{}'", area_file) << std::endl;
		} else {
			std::cout << std::format("Area file name: NULL") << std::endl;
		}

		std::cout << std::format("ORG address: 0x{:08X}", org_value) << std::endl;
		for(const auto t : out_rule_.areas) {
			static constexpr const char* types[] = { "Byte: ", "Word: ", "Long: ", "Ascii:", "Skip:", "label:" };
			std::cout << std::format("AREA: {} 0x{:08X} - 0x{:08X}", types[static_cast<int>(t.type)], t.org, t.end) << std::endl; 
		}
		std::cout << std::format("TAB num: {}", out_rule_.tab_num) << std::endl;
		std::cout << std::format("Convert TAB codes to space codes: {}", out_rule_.tab_space) << std::endl;
		std::cout << std::endl;
	}

	if(argc <= 1 || err || filename == nullptr) {
		help_(argv[0]);
		return 0;
	}

	disasm_.initialize();

	out_rule_.ver_y = version_y_;
	out_rule_.ver_m = version_m_;
	out_rule_.ver_d = version_d_;
	out_rule_.filename = filename;
	out_rule_.org = org_value;

	disasm_.set_out_rule(out_rule_);

	utils::file_io in;
	if(!in.open(filename, "rb")) {
		std::cerr << std::format("Can't open input file: '{}'", filename) << std::endl;
		return -1;
	}

	std::vector<uint8_t> bin;
	bin.resize(in.get_file_size());
	auto rs = in.read(&bin[0], bin.size());
	if(rs != bin.size()) {
		std::cerr << std::format("file read error: {}, {} -> {}", filename, bin.size(), rs);
		return -1;
	}
	in.close();

	if(verbose) {
		std::cout << std::format("Input file size: {}", rs) << std::endl;
	}

	const uint8_t* ptr = &bin[0];
	disasm_.analize(cpu_type, ptr, rs);
}

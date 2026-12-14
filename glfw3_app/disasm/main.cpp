//=========================================================================//
/*! @file
	@brief  SH-1/2/DSP DisAssembler
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include "sh.hpp"
#include "utils/file_io.hpp"

namespace {

	static constexpr int version_y_ = 2026;
	static constexpr int version_m_ = 12;
	static constexpr int version_d_ = 14;

	SH::disasm disasm_;

	void help_(const char* cmd) noexcept
	{
		std::cout << std::format("SH-1/2/DSP DisAssembler Version {}.{:02}{:02}", (version_y_ % 100), version_m_, version_d_) << std::endl;
		std::cout << std::format("Copyright (C) 2026 Hiramatsu Kunihito (hira@rvf-rc45.net)") << std::endl;
		std::cout << std::format("usage:") << std::endl;
		auto p = strrchr(cmd, '\\');
		if(p == nullptr) p = cmd; else ++p;
		char tmp[16];
		strncpy(tmp, p, sizeof(tmp));
		auto q = strrchr(tmp, '.');
		if(q != nullptr) { *q = 0; }
		std::cout << std::format("{} [options] [input-file]", tmp) << std::endl;
		std::cout << std::endl;
		std::cout << std::format("[options]:") << std::endl;
		std::cout << std::format("    -1         SH-1 (defalut)") << std::endl;
		std::cout << std::format("    -2         SH-2") << std::endl;
		std::cout << std::format("    -dsp       SH-DSP") << std::endl;
		std::cout << std::format("    -t4        TAB space 4 (default)") << std::endl;
		std::cout << std::format("    -t8        TAB space 8") << std::endl;
		std::cout << std::format("    -ts        Convert TAB codes to space codes") << std::endl;
		std::cout << std::format("    --verbose  Verbose output") << std::endl;
		std::cout << std::endl;
	}
}

int main(int argc, char** argv)
{
	const char* filename = nullptr;
	auto cpu_type = SH::disasm::CPU_TYPE::SH_1;
	bool err = false;
	SH::disasm::OUT_RULE out_rule;
	bool verbose = false;
	for(int i = 1; i < argc; ++i) {
		const char* p = argv[i];
		if(*p == '-') {
			std::string opt = p;
			if(opt == "-1") cpu_type = SH::disasm::CPU_TYPE::SH_1;
			else if(opt == "-2") cpu_type = SH::disasm::CPU_TYPE::SH_2;
			else if(opt == "-dsp") cpu_type = SH::disasm::CPU_TYPE::SH_DSP;
			else if(opt == "-t4") out_rule.tab_num = 4;
			else if(opt == "-t8") out_rule.tab_num = 8;
			else if(opt == "-ts") out_rule.tab_space = true;
			else if(opt == "--verbose") verbose = true;
			else {
				err = true;
			}
		} else {
			filename = argv[i];
		}
	}
	if(argc <= 1 || err || filename == nullptr) {
		help_(argv[0]);
		return 0;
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

		std::cout << std::format("Input file name: '{}'", filename) << std::endl;

		std::cout << std::format("TAB num: {}", out_rule.tab_num) << std::endl;
		std::cout << std::format("Convert TAB codes to space codes: {}", out_rule.tab_space) << std::endl;
	}

	disasm_.initialize();

	out_rule.filename = filename;
	disasm_.set_out_rule(out_rule);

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

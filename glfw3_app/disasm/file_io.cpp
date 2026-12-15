//=========================================================================//
/*!	@file
	@brief	file_io 環境依存ファイル @n
			「windows.h」をインクルードする弊害が色々とあるので、このソースに集約している。
    @author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2017, 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include <sys/stat.h>
#include "file_io.hpp"
#include <string>
#include <format>

#ifdef WIN32
#include <windows.h>
#endif

namespace utils {

	std::string system_path(const std::string& path)
	{
#ifdef WIN32
		auto ws = utils::utf8_to_utf16(path);
		auto l = WideCharToMultiByte(CP_ACP, 0, (LPCWSTR)ws.c_str(), ws.size(), NULL, 0, NULL, NULL);
		if(l <= 0) {
			return std::string();
		}
		char buff[l + 1];
		WideCharToMultiByte(CP_ACP, 0, (LPCWSTR)ws.c_str(), ws.size(), buff, l, NULL, NULL);
		buff[l] = 0;
		return std::string(buff);
#else
		return path;
#endif
	}


	std::FILE* wfopen(const std::u32string& fn, const std::string& md)
	{
		std::FILE* fp = 0;
#ifdef WIN32
		wchar_t* wsm = new wchar_t[md.size() + 1];
		for(uint32_t i = 0; i < md.size(); ++i) {
			wsm[i] = md[i];
		}
		wsm[md.size()] = 0;
		wchar_t* wfn = new wchar_t[fn.size() + 1];
		for(uint32_t i = 0; i < fn.size(); ++i) {
			wfn[i] = fn[i];
		}
		wfn[fn.size()] = 0;
		fp = _wfopen(wfn, wsm);
		delete[] wfn;
		delete[] wsm;
#else
		std::string s;
		utils::utf32_to_utf8(fn, s);
		fp = fopen(s.c_str(), md.c_str());
#endif
#ifndef NDEBUG
		if(fp == 0) {
			std::string s;
			utils::utf32_to_utf8(fn, s);
			std::string tt;
			if(strchr(md.c_str(), 'w')) tt = "output";
			else tt = "input";
			std::cerr << std::format("Can't open {} file (file_io::wfopen): '{}'", tt, s) << std::endl;
		}
#endif
		return fp;
	}


	bool create_directory(const std::string& dir)
	{
		bool ret = true;
#ifdef WIN32
		std::wstring ws;
		utf8_to_utf16(dir, ws);
		if(_wmkdir((const wchar_t*)ws.c_str()) != 0) ret = false;
#else
		mode_t t = S_IRWXU | (S_IRGRP | S_IXGRP) | (S_IROTH | S_IXOTH);
		if(mkdir(dir.c_str(), t) != 0) ret = false;
#endif
		return ret;
	}


	bool is_directory(const std::string& fn)
	{
#ifdef WIN32
		struct _stat st;
		wchar_t* wfn = new wchar_t[fn.size() + 1];
		for(uint32_t i = 0; i < fn.size(); ++i) {
			wfn[i] = fn[i];
		}
		wfn[fn.size()] = 0;
		int ret = _wstat(wfn, &st);
		delete[] wfn;
		if(ret == 0) {
			return S_ISDIR(st.st_mode) != 0;
		}
#else
		struct stat st;
		if(stat(fn.c_str(), &st) == 0) {
			return S_ISDIR(st.st_mode) != 0;
		}
#endif
		return false;
	}


	bool probe_file(const std::u32string& fn, bool dir)
	{
#ifdef WIN32
		struct _stat st;
		wchar_t* wfn = new wchar_t[fn.size() + 1];
		for(uint32_t i = 0; i < fn.size(); ++i) {
			wfn[i] = fn[i];
		}
		wfn[fn.size()] = 0;
		int ret = _wstat(wfn, &st);
		delete[] wfn;
		if(ret == 0) {
#else
		std::string s;
		utf32_to_utf8(fn, s);
		struct stat st;
		if(stat(s.c_str(), &st) == 0) {
#endif
			if(dir) {
				bool d = S_ISDIR(st.st_mode);
				if(d) return true;
			} else {
				return true;
			}
		}
		return false;
	}


	bool remove_file(const std::string& fn)
	{
#ifdef WIN32
		auto fname = utf8_to_sjis(fn);
		return remove(fname.c_str()) == 0;
#else
		return remove(fn.c_str()) == 0;
#endif
	}
}
#pragma once

#ifdef CCOMMFUNDLL_EXPORTS
	#define CCOMMFUN_API __declspec(dllexport)
#else
	#define CCOMMFUN_API __declspec(dllimport)
#endif

#include <string>

class CCOMMFUN_API CCommfun
{
public:
	CCommfun() = default;
	~CCommfun() = default;
public:
	static std::string GetDefaultPath();
	static void ReplaceStr(std::string& sStr, const std::string sFrom,const std::string sTo);
};


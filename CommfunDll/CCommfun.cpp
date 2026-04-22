#include "pch.h"
#include "CCommfun.h"



CCommfun::CCommfun()
{

}

CCommfun::~CCommfun()
{

}

std::string CCommfun::GetDefaultPath()
{
	char buffer[MAX_PATH];
	// 获取模块句柄，NULL 表示当前进程
	GetModuleFileNameA(NULL, buffer, MAX_PATH);
	std::string sPath(buffer);
	size_t pos = sPath.rfind("\\");
	if (pos != std::string::npos)
	{
		sPath = sPath.substr(0, pos);
	}
	return sPath;
}

void CCommfun::ReplaceStr(std::string& sStr, const std::string sFrom, const std::string sTo)
{
	size_t pos = 0;
	while ((pos = sStr.find(sFrom, pos)) != std::string::npos) {
		sStr.replace(pos, sFrom.length(), sTo);
		pos += sTo.length(); // 移动到替换后字符串的末尾，避免死循环或漏匹配
	}
}

#pragma once
#include "../CommfunDll/CCommfun.h"
#include "../CommfunDll/CSpdlog.h"

#ifdef _WIN32
	#ifdef _DEBUG
		#pragma comment(lib,"..\\Debug\\CommfunDll.lib")
	#else
		#pragma comment(lib,"..\\Release\\CommfunDll.lib")
	#endif
#else
	#ifdef _DEBUG
		#pragma comment(lib,"..\\x64\\Debug\\CommfunDll.lib")
	#else
		#pragma comment(lib,"..\\x64\\Release\\CommfunDll.lib")
	#endif
#endif


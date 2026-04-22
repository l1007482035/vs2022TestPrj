#pragma once
#define SPDLOG_WCHAR_TO_UTF8_SUPPORT
enum class EN_LOG_LEVEL:int
{
	enLogLevel_Trace = 0,
	enLogLevel_Debug,
	enLogLevel_Info,
	enLogLevel_Warn,
	enLogLevel_Error,
	enLogLevel_Critical,
	enLogLevel_Off,
};



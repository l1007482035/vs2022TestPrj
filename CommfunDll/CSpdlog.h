#pragma once
#include "../Public/Global.h"
#include <memory>
#include <format>

#ifdef CCOMMFUNDLL_EXPORTS
#define CSPDLPG_API __declspec(dllexport)
#else
#define CSPDLPG_API __declspec(dllimport)
#endif

class CSPDLPG_API CSpdlog
{
public:
	CSpdlog();
	~CSpdlog();
	//禁止构造
	CSpdlog(const CSpdlog&) = delete;
	CSpdlog& operator=(const CSpdlog&) = delete;
	//支持移动语义
	CSpdlog(const CSpdlog&&) noexcept;
	CSpdlog& operator=(const CSpdlog&&) noexcept;
public:
	void Init(const std::string sLogDir, const std::string sLogName, const EN_LOG_LEVEL eLevel, const int nSaveDays = 7);
	void SetLevel(const EN_LOG_LEVEL eLevel);
	void Enable(bool bEnable);
	static void Release();

	template<typename T, typename... Args>
	std::basic_string<T> FormatV(const T* fmt, Args&&... args)
	{
		if constexpr (std::is_same_v<T, char>)
		{
			return std::vformat(fmt, std::make_format_args(std::forward<Args>(args)...));
		}
		else if constexpr (std::is_same_v<T, wchar_t>)
		{
			return std::vformat(fmt, std::make_wformat_args(std::forward<Args>(args)...));
		}
		else
		{
			static_assert(sizeof(T) == 0, "Unsupported character type");
		}
	}

	template<typename T, typename... Args>
	void Trace(const T* fmt, Args&&... args)
	{
		auto formatted = FormatV(fmt, std::forward<Args>(args)...);
		// 这里你可以继续调用实际日志输出
		TraceUnity(formatted);
	}

	template<typename T, typename... Args>
	void Debug(const T* fmt, Args&&... args)
	{
		auto formatted = FormatV(fmt, std::forward<Args>(args)...);
		// 这里你可以继续调用实际日志输出
		DebugUnity(formatted);
	}

	template<typename T, typename... Args>
	void Info(const T* fmt, Args&&... args)
	{
		auto formatted = FormatV(fmt, std::forward<Args>(args)...);
		// 这里你可以继续调用实际日志输出
		InfoUnity(formatted);
	}

	template<typename T, typename... Args>
	void Warn(const T* fmt, Args&&... args)
	{
		auto formatted = FormatV(fmt, std::forward<Args>(args)...);
		// 这里你可以继续调用实际日志输出
		WarnUnity(formatted);
	}

	template<typename T, typename... Args>
	void Error(const T* fmt, Args&&... args)
	{
		auto formatted = FormatV(fmt, std::forward<Args>(args)...);
		// 这里你可以继续调用实际日志输出
		ErrorUnity(formatted);
	}

	template<typename T, typename... Args>
	void Critical(const T* fmt, Args&&... args)
	{
		auto formatted = FormatV(fmt, std::forward<Args>(args)...);
		// 这里你可以继续调用实际日志输出
		CriticalUnity(formatted);
	}
protected:

	void TraceUnity(const std::string sLog);
	void TraceUnity(const std::wstring sLog);

	void DebugUnity(const std::string sLog);
	void DebugUnity(const std::wstring sLog);

	void InfoUnity(const std::string sLog);
	void InfoUnity(const std::wstring sLog);

	void WarnUnity(const std::string sLog);
	void WarnUnity(const std::wstring sLog);
	
	void ErrorUnity(const std::string sLog);
	void ErrorUnity(const std::wstring sLog);

	void CriticalUnity(const std::string sLog);
	void CriticalUnity(const std::wstring sLog);
protected:
	class Impl;
	std::unique_ptr<Impl> m_pImpl;
};


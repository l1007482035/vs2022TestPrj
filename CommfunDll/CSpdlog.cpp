#include "pch.h"
#include "CSpdlog.h"
#include <iostream>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/daily_file_sink.h>
#include <filesystem>

class CSpdlog::Impl
{
public:
	Impl() {}
	~Impl() {}
public:
	void InitImpl(const std::string sLogDir, const std::string sLogName, const EN_LOG_LEVEL eLevel, const int nSaveDays)
	{
		try
		{
			std::string sLogDestDir;
			std::string sLogFilePath;
			if (sLogDir.find('/') != std::string::npos)
			{
				sLogDestDir = sLogDir + "/xlog";
				sLogFilePath = sLogDestDir + "/" + sLogName + ".log";
			}
			else
			{
				sLogDestDir = sLogDir + "\\xlog";
				sLogFilePath = sLogDestDir + "\\" + sLogName + ".log";;
			}

			printf("CSpdlog::Init,sLogDestDir=%s\n", sLogDestDir.c_str());
			if (!std::filesystem::exists(sLogDestDir))
			{
				std::filesystem::create_directories(sLogDestDir);
			}

			// 1. 创建每日轮转日志文件（每天00:00）;
			m_pLogger = spdlog::daily_logger_mt("daily_logger", sLogFilePath, 0, 0,false,nSaveDays);

			spdlog::level::level_enum log_level = ConvertToSpdLogLevel(eLevel);
			// 2. 设置日志级别
			m_pLogger->set_level(log_level);

			// 3. 自定义日志格式：时间 + 线程ID + 消息
			// %Y-%m-%d %H:%M:%S 表示时间
			// %t 表示线程ID
			m_pLogger->set_pattern("%Y-%m-%d %H:%M:%S [%l][pid:%P][tid:%t]\t%v");
			m_pLogger->flush_on(spdlog::level::trace);
		}
		catch (spdlog::spdlog_ex& ex)
		{
			std::cerr << "日志初始化失败: " << ex.what() << std::endl;
		}
	}
	void SetLevelImpl(const EN_LOG_LEVEL eLevel)
	{
		if (m_pLogger)
		{
			spdlog::level::level_enum log_level = ConvertToSpdLogLevel(eLevel);
			m_pLogger->set_level(log_level);
		}
	}

	void EnableImpl(bool bEnable)
	{
		m_bEnable = bEnable;
	}

	static void ReleaseImpl()
	{
		spdlog::shutdown();
	}

	template<typename T>
	void TraceImpl(T sLog)
	{
		if (m_pLogger && m_bEnable)
		{
			m_pLogger->trace(sLog);
		}
	}

	template<typename T>
	void DebugImpl(T sLog)
	{
		if (m_pLogger && m_bEnable)
		{
			m_pLogger->debug(sLog);
		}
	}
	
	template<typename T>
	void InfoImpl(T sLog)
	{
		if (m_pLogger && m_bEnable)
		{
			m_pLogger->info(sLog);
		}
	}

	template<typename T>
	void WarnImpl(T sLog)
	{
		if (m_pLogger && m_bEnable)
		{
			m_pLogger->warn(sLog);
		}
	}

	template<typename T>
	void ErrorImpl(T sLog)
	{
		if (m_pLogger && m_bEnable)
		{
			m_pLogger->error(sLog);
		}
	}

	template<typename T>
	void CriticalImpl(T sLog)
	{
		if (m_pLogger && m_bEnable)
		{
			m_pLogger->critical(sLog);
		}
	}
protected:
	spdlog::level::level_enum ConvertToSpdLogLevel(const EN_LOG_LEVEL eLevel)
	{
		spdlog::level::level_enum log_level = spdlog::level::info;
		switch (eLevel)
		{
		case EN_LOG_LEVEL::enLogLevel_Trace:
			log_level = spdlog::level::trace;
			break;
		case EN_LOG_LEVEL::enLogLevel_Debug:
			log_level = spdlog::level::debug;
			break;
		case EN_LOG_LEVEL::enLogLevel_Info:
			log_level = spdlog::level::info;
			break;
		case EN_LOG_LEVEL::enLogLevel_Warn:
			log_level = spdlog::level::warn;
			break;
		case EN_LOG_LEVEL::enLogLevel_Error:
			log_level = spdlog::level::err;
			break;
		case EN_LOG_LEVEL::enLogLevel_Critical:
			log_level = spdlog::level::critical;
			break;
		case EN_LOG_LEVEL::enLogLevel_Off:
			log_level = spdlog::level::off;
			break;
		default:
			break;
		}
	
	return log_level;
}

protected:
	std::shared_ptr<spdlog::logger> m_pLogger;
	bool m_bEnable = true;
};

#define  LOG_TRACE(pImpl,sLog) if (pImpl) (pImpl)->TraceImpl(sLog)
#define  LOG_DEBUG(pImpl,sLog) if (pImpl) (pImpl)->DebugImpl(sLog)
#define  LOG_INFO(pImpl,sLog) if (pImpl) (pImpl)->InfoImpl(sLog)
#define  LOG_WARN(pImpl,sLog) if (pImpl) (pImpl)->WarnImpl(sLog)
#define  LOG_ERROR(pImpl,sLog) if (pImpl) (pImpl)->ErrorImpl(sLog)
#define  LOG_CRITICAL(pImpl,sLog) if (pImpl) (pImpl)->CriticalImpl(sLog)

CSpdlog::CSpdlog():m_pImpl(std::make_unique<Impl>())
{

}

CSpdlog::~CSpdlog()
{

}

void CSpdlog::Init(const std::string sLogDir, const std::string sLogName, const EN_LOG_LEVEL eLevel, const int nSaveDays)
{
	if (m_pImpl)
	{
		m_pImpl->InitImpl(sLogDir,sLogName,eLevel,nSaveDays);
	}
}

void CSpdlog::SetLevel(const EN_LOG_LEVEL eLevel)
{
	if (m_pImpl)
	{
		m_pImpl->SetLevelImpl(eLevel);
	}
}

void CSpdlog::Enable(bool bEnable)
{
	if (m_pImpl)
	{
		m_pImpl->EnableImpl(bEnable);
	}
}

void CSpdlog::Release()
{
	 Impl::ReleaseImpl();	
}

void CSpdlog::TraceUnity(const std::string sLog)
{
	LOG_TRACE(m_pImpl, sLog);
}

void CSpdlog::TraceUnity(const std::wstring sLog)
{
	LOG_TRACE(m_pImpl, sLog);
}

void CSpdlog::DebugUnity(const std::string sLog)
{
	LOG_DEBUG(m_pImpl,sLog);
}

void CSpdlog::DebugUnity(const std::wstring sLog)
{
	LOG_DEBUG(m_pImpl, sLog);
}

void CSpdlog::InfoUnity(const std::string sLog)
{
	LOG_INFO(m_pImpl, sLog);
}

void CSpdlog::InfoUnity(const std::wstring sLog)
{
	LOG_INFO(m_pImpl, sLog);
}

void CSpdlog::WarnUnity(const std::string sLog)
{
	LOG_WARN(m_pImpl, sLog);
}

void CSpdlog::WarnUnity(const std::wstring sLog)
{
	LOG_WARN(m_pImpl, sLog);
}

void CSpdlog::ErrorUnity(const std::string sLog)
{
	LOG_ERROR(m_pImpl, sLog);
}

void CSpdlog::ErrorUnity(const std::wstring sLog)
{
	LOG_ERROR(m_pImpl, sLog);
}

void CSpdlog::CriticalUnity(const std::string sLog)
{
	LOG_CRITICAL(m_pImpl, sLog);
}

void CSpdlog::CriticalUnity(const std::wstring sLog)
{
	LOG_CRITICAL(m_pImpl, sLog);
}

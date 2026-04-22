// testspdlog.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
// 
// 
//

/*
* spdlog::level::trace
spdlog::level::debug
spdlog::level::info
spdlog::level::warn
spdlog::level::err
spdlog::level::critical
spdlog::level::off
*/

#include "pch.h"
#include <iostream>

#define SPDLOG_WCHAR_TO_UTF8_SUPPORT


#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

int main()
{
	
	// 设置日志级别
	spdlog::set_level(spdlog::level::debug);
	spdlog::debug("This debug message will be shown");

	// 格式化输出
	spdlog::info(u8"Hello, {}!", "World");
	spdlog::warn("Easy padding in numbers like {:08d}", 12);
	
	// 创建多个日志logger
	auto console_logger = spdlog::stdout_color_mt("console_logger");
	auto file_logger = spdlog::basic_logger_mt("file_logger", "xlog/log.txt");
	file_logger->flush_on(spdlog::level::trace);
	console_logger->info("console log");
	file_logger->info("file log");
	file_logger->info("你好");
	//file_logger->info(L"你好");
	file_logger->info("你好{}你好{}",1234,"小明",63);

	auto file_logger4 = spdlog::basic_logger_mt("file_logger","xlog/log.txt");
	file_logger->flush_on(spdlog::level::trace);

	//获取已经创建的logger
	auto logger1 = spdlog::get("file_logger");
	printf("=========logger1=0x%x\n",logger1.get());
	if (logger1)
	{
		logger1->info("get file_logger");
	}
	spdlog::drop("file_logger");
	auto logger2 = spdlog::get("file_logger");
	if (!logger2)
	{
		printf("logger2 is null\n");
	}



	spdlog::shutdown();//刷新日志，清理资源
	
	

	
#if 0
	// 1. 创建每日轮转日志文件（每天00:00）
	auto logger = spdlog::daily_logger_mt("daily_logger", "xlog/testspdlog.log", 0, 0,7);//默认7个文件，也就是7天

	// 2. 设置日志级别
	logger->set_level(spdlog::level::info);

	// 3. 自定义日志格式：时间 + 线程ID + 消息
	// %Y-%m-%d %H:%M:%S 表示时间
	// %t 表示线程ID
	logger->set_pattern("%Y-%m-%d %H:%M:%S [pid:%P][tid:%t]\t%v");
	logger->flush_on(spdlog::level::debug);


	while (true)
	{

		// 5. 测试日志
		logger->info("这是一个测试日志");
		logger->warn("这是一个警告日志");
		Sleep(1000);
	}


#endif

}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件

#pragma once
//pimpl的标准写法 指向实现的指针
#include <memory>
class CMyClass2
{
public:
	CMyClass2();
	~CMyClass2();
	//禁止拷贝
	CMyClass2(const CMyClass2&) = delete;
	CMyClass2& operator=(const CMyClass2&) = delete;
	//支持移动语义
	CMyClass2(CMyClass2&&) noexcept;
	CMyClass2& operator=(const CMyClass2&&) noexcept;
public:
	int GetValue();
protected:
	class Impl;
	std::unique_ptr<Impl> m_pImpl;
};


#pragma once
class CMyClass;
class CMyClassPrivate
{
public:
	CMyClassPrivate(CMyClass* ptr);
public:
	int GetValue();
private:
	void func();
protected:
	CMyClass* q_ptr = nullptr;
	int m_nValue = 5;
};


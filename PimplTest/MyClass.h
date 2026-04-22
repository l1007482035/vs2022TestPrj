#pragma once
class CMyClassPrivate;
class CMyClass
{
public: 
	CMyClass();
	~CMyClass();
	int GetValue();
protected:
	CMyClassPrivate* d_ptr = nullptr;
};


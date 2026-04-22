#include "MyClass2.h"
#include <stdio.h>

class CMyClass2::Impl
{
public:
	Impl(){}
	~Impl(){ printf("Impl::~Impl\n"); }
	int GetValueImpl()
	{
		return m_nValue;
	}
private:
	int m_nValue = 6;
};

CMyClass2::CMyClass2():m_pImpl(std::make_unique<Impl>())
{

}

CMyClass2::~CMyClass2()
{
	printf("CMyClass2::~CMyClass2\n");
}

int CMyClass2::GetValue()
{
	return m_pImpl->GetValueImpl();
}
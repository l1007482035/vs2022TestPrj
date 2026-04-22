#include "MyClassPrivate.h"
#include <stdio.h>

CMyClassPrivate::CMyClassPrivate(CMyClass* ptr):q_ptr(ptr)
{

}

int CMyClassPrivate::GetValue()
{
	func();
	return m_nValue;
}

void CMyClassPrivate::func()
{
	printf("CMyClassPrivate::func\n");
}

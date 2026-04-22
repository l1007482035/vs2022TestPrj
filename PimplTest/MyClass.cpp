#include "MyClass.h"
#include "MyClassPrivate.h"

CMyClass::CMyClass():d_ptr(new CMyClassPrivate(this))
{

}

CMyClass::~CMyClass()
{
	delete d_ptr;
	d_ptr = nullptr;
}

int CMyClass::GetValue()
{
	if (d_ptr)
	{
		return d_ptr->GetValue();
	}
}
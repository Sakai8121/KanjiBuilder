#pragma once
#include "Core/Handle.h"

// private継承してRegisterDestroyへのアクセスを制限するためのインターフェース
class IDestroyQueue
{
public:
	virtual void RegisterDestroy(const Handle& handle) = 0;
};
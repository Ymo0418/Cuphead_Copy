#pragma once
#include "Effect.h"

class CEffect_Const : public CEffect
{
public:
	CEffect_Const(const TCHAR* _tcName, const INFO& _tInfo) : CEffect(_tcName, _tInfo) {};
	virtual ~CEffect_Const() {};

	virtual void	Render(HDC hDC) override;
};
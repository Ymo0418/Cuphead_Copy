#pragma once
#include "UI.h"

#define UI_SHOP_SIZEX		250
#define UI_SHOP_SIZEY		300

class CUI_Shop : public CUI
{
public:
	CUI_Shop(const TCHAR* _tcName);
	virtual ~CUI_Shop();

public:
	virtual void Initiate() {};
	virtual void Interact();
	virtual int	 Update();
};
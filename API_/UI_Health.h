#pragma once
#include "Define.h"
#include "UI.h"

class CUI_Health : public CUI
{
public:
	CUI_Health();
	virtual ~CUI_Health();

	virtual int Update();

	void Render(HDC hDC);
	int m_iHp;
};


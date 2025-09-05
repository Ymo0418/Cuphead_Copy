#pragma once
#include "Define.h"
#include "UI.h"

class CUI_Ex : public CUI
{
public:
	CUI_Ex();
	virtual ~CUI_Ex();

	virtual int Update();

	void Render(HDC hDC);
	int m_iEx;
};


#include "stdafx.h"
#include "UI_Ex.h"
#include "ObjMgr.h"

CUI_Ex::CUI_Ex() : CUI(L"UI_ExCard")
{
	
}

CUI_Ex::~CUI_Ex()
{
}

int CUI_Ex::Update()
{
	CObj* pPlayer = ObjMgr->Get_Player();
	if (pPlayer)
	{
		m_iEx = static_cast<CPlayer*>(pPlayer)->Get_Ex();
	}

	return OBJ_NOEVENT;
}

void CUI_Ex::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(m_tcImageTag);
	int i;
	int iFullEx = (int)(m_iEx / 100);

	for (i = 0; i < iFullEx; i++)
	{
		GdiTransparentBlt(hDC,
			85 + (25 * i), 520,
			20, 30,
			hMemDC,
			0, 0,
			66, 80,
			(int)RGB(3, 3, 3));
	}

	if (i > 5) return;

	float fPercent = ( (100 - (m_iEx % 100)) / 100.f);

	GdiTransparentBlt(hDC,
		85 + (25 * i), 520 + int(30 * fPercent),
		20, 30 - int(30 * fPercent),
		hMemDC,
		0, 0,
		66, 80 - int(80 * fPercent),
		(int)RGB(3, 3, 3));
}

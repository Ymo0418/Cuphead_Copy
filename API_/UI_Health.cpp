#include "stdafx.h"
#include "UI_Health.h"
#include "ObjMgr.h"

CUI_Health::CUI_Health() : CUI(L"UI_Health")
{
}

CUI_Health::~CUI_Health()
{
}

int CUI_Health::Update()
{
	CObj* pPlayer = ObjMgr->Get_Player();
	if (pPlayer)
	{
		m_iHp = static_cast<CPlayer*>(pPlayer)->Get_Health();
	}
	return OBJ_NOEVENT;
}

void CUI_Health::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(m_tcImageTag);

	GdiTransparentBlt(hDC,
		10, 520,
		70, 30,
		hMemDC,
		0, (m_iHp <= 0 ? 0 : m_iHp) * 33,
		79, 33,
		(int)RGB(255, 255, 255));
}
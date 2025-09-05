#include "stdafx.h"
#include "UI_Child.h"

CUI_Child::CUI_Child(const IINFO& _tParentIInfo, const TCHAR* _tcImageTag, const IINFO& _tIInfo, const IINFO& _tImageInfo)
	: m_tParentIInfo(_tParentIInfo), m_tcImageTag(_tcImageTag), m_tIInfo(_tIInfo), m_tImageInfo(_tImageInfo)
{
}

CUI_Child::~CUI_Child()
{
	Release();
}

void CUI_Child::Initiate()
{
}

int CUI_Child::Update()
{
	Update_Rect();
	return OBJ_NOEVENT;
	//todo :: 이미지 작업, 인벤토리 장비창 연동, 장비장착해제 구현
}

void CUI_Child::Update_Rect()
{
	m_tRect = { m_tParentIInfo.iX + m_tIInfo.iX - LONG(m_tIInfo.iCX >> 1),
				m_tParentIInfo.iY + m_tIInfo.iY - LONG(m_tIInfo.iCY >> 1),
				m_tParentIInfo.iX + m_tIInfo.iX + LONG(m_tIInfo.iCX >> 1),
				m_tParentIInfo.iY + m_tIInfo.iY + LONG(m_tIInfo.iCY >> 1) };
}

void CUI_Child::Render(HDC hDC)
{
	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);

	if (!m_tcImageTag)
		return;
	HDC hMemDC = BmpMgr->Find_Img(m_tcImageTag);

	GdiTransparentBlt(hDC,
		m_tRect.left, m_tRect.top,
		m_tIInfo.iCX, m_tIInfo.iCY,
		hMemDC,
		m_tImageInfo.iX, m_tImageInfo.iY,
		m_tImageInfo.iCX, m_tImageInfo.iCY,
		(int)RGB(3, 3, 3));
}

void CUI_Child::Release()
{
}

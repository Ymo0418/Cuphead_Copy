#include "stdafx.h"
#include "UI.h"

CUI::CUI(const TCHAR* _tcImageTag)	//For StaticUI
	: m_tcImageTag(_tcImageTag)
{
	ZeroMemory(&m_tIInfo, sizeof(IINFO));
	ZeroMemory(&m_tImageInfo, sizeof(IINFO));
	ZeroMemory(&m_tRect, sizeof(RECT));
	ZeroMemory(&m_tHandleRect, sizeof(RECT));
}

CUI::CUI(const TCHAR* _tcImageTag, const IINFO& _tIInfo, const IINFO& _tImageInfo)
	: m_tcImageTag(_tcImageTag), m_tIInfo(_tIInfo), m_tImageInfo(_tImageInfo)
{	
	ZeroMemory(&m_tRect, sizeof(RECT));
	ZeroMemory(&m_tHandleRect, sizeof(RECT));
}

CUI::~CUI()
{
	Release();
}

void CUI::Initiate()
{
}

int CUI::Update()
{
	for (auto pChild : m_vecChild)
	{
		pChild->Update();
	}
	Update_Rect();
	return OBJ_NOEVENT;
}

void CUI::Interact()
{
	RECT rc{};
	for (auto pChild : m_vecChild)
	{
		pChild->Interact();

		if (m_vecChild.empty())
			break;
	}

}

void CUI::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(m_tcImageTag);
	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		m_tRect.left, m_tRect.top,
		m_tIInfo.iCX, m_tIInfo.iCY,
		hMemDC,
		m_tImageInfo.iX, m_tImageInfo.iY,
		m_tImageInfo.iCX, m_tImageInfo.iCY,
		(int)RGB(3, 3, 3));

	for (auto pChild : m_vecChild)
	{
		pChild->Render(hDC);
	}
}

void CUI::Release()
{
	for (auto pChild : m_vecChild)
	{
		Safe_Delete<CUI_Child*>(pChild);
	}
	m_vecChild.clear();
}

void CUI::Update_Rect()
{
	m_tRect.left	= m_tIInfo.iX - (m_tIInfo.iCX >> 1);
	m_tRect.top		= m_tIInfo.iY - (m_tIInfo.iCY >> 1);
	m_tRect.right	= m_tIInfo.iX + (m_tIInfo.iCX >> 1);
	m_tRect.bottom	= m_tIInfo.iY + (m_tIInfo.iCY >> 1);

	m_tHandleRect.left		= m_tRect.left;
	m_tHandleRect.top		= m_tRect.top;
	m_tHandleRect.right		= m_tRect.right;
	m_tHandleRect.bottom	= m_tRect.top + UI_HANDLE_HEIGHT;
}

void CUI::Add_Child(CUI_Child* _pChild)
{
	m_vecChild.push_back(_pChild);
}

#include "stdafx.h"
#include "ScrollMgr.h"

CScrollMgr* CScrollMgr::m_pInstance = nullptr;

CScrollMgr::CScrollMgr()
{
	m_fScrollX = 0.f;
	m_fScrollY = 0.f;
	m_fLockX = 0.f;
	m_fLockY = 0.f;
}

CScrollMgr::~CScrollMgr()
{
}

void CScrollMgr::Scroll_Lock()
{
	if (0.f < m_fScrollX)
		m_fScrollX = 0.f;

	if (0.f < m_fScrollY)
		m_fScrollY = 0.f;

	if (WINCX - m_fLockX > m_fScrollX)
		m_fScrollX = WINCX - m_fLockX;

	if (WINCY - m_fLockY > m_fScrollY)
		m_fScrollY = WINCY - m_fLockY;
}

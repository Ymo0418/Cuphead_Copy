#include "stdafx.h"
#include "Effect.h"

CEffect::CEffect(const TCHAR* _tcName, const INFO& _tInfo)
{
	m_tcName = _tcName;
	m_tInfo = _tInfo;
	ZeroMemory(&m_tFrame, sizeof(FRAME));
	m_pEffectInfo = BmpMgr->Find_EftInfo(m_tcName);

	if (m_pEffectInfo)
	{
		m_tFrame.sFrameEnd = m_pEffectInfo->sFrameEnd;
		m_tFrame.dwSpeed = m_pEffectInfo->dwFrameSpeed;
	}
	m_tFrame.dwTime = GetTickCount();
	m_bDead = false;
}

CEffect::~CEffect()
{
}

int CEffect::Update()
{
	if (m_bDead)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void CEffect::Late_Update()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed > GetTickCount())
		return;

	++m_tFrame.sFrameStart;

	if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		m_bDead = true;

	m_tFrame.dwTime = GetTickCount();
}



void CEffect::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Eft(m_tcName);
		GdiTransparentBlt(hDC,
		int(m_tInfo.fX - m_tInfo.fCX * 0.5f + ScrollMgr->Get_ScrollX()),
		int(m_tInfo.fY - m_tInfo.fCY * 0.5f + ScrollMgr->Get_ScrollY()),
		int(m_tInfo.fCX),
		int(m_tInfo.fCY),
		hMemDC,
		m_tFrame.sFrameStart * (m_pEffectInfo->FrameW),
		m_tFrame.sMotion * (m_pEffectInfo->FrameH),
		m_pEffectInfo->FrameW,
		m_pEffectInfo->FrameH,
		(int)m_pEffectInfo->dwBackColor);
}

void CEffect::Release()
{
}

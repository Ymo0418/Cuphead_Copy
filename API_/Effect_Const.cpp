#include "stdafx.h"
#include "Effect_Const.h"

void CEffect_Const::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Eft(m_tcName);
	GdiTransparentBlt(hDC,
		int(m_tInfo.fX - m_tInfo.fCX * 0.5f),
		int(m_tInfo.fY - m_tInfo.fCY * 0.5f),
		int(m_tInfo.fCX), 
		int(m_tInfo.fCY),
		hMemDC,
		m_tFrame.sFrameStart * (m_pEffectInfo->FrameW),
		m_tFrame.sMotion * (m_pEffectInfo->FrameH),
		m_pEffectInfo->FrameW,
		m_pEffectInfo->FrameH,
		(int)m_pEffectInfo->dwBackColor);
}
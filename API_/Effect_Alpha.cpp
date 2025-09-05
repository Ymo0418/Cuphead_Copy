#include "stdafx.h"
#include "Effect_Alpha.h"

CEffect_Alpha::CEffect_Alpha(const TCHAR* _tcName, const INFO& _tInfo)
	: CEffect(_tcName, _tInfo)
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

CEffect_Alpha::~CEffect_Alpha()
{
}

int CEffect_Alpha::Update()
{
	if (m_bDead)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void CEffect_Alpha::Late_Update()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed > GetTickCount())
		return;

	++m_tFrame.sFrameStart;

	if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		m_bDead = true;

	m_tFrame.dwTime = GetTickCount();
}



void CEffect_Alpha::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Eft(m_tcName);	
	BLENDFUNCTION _bf = {};
	_bf.BlendOp = AC_SRC_OVER;
	_bf.BlendFlags = 0;
	_bf.AlphaFormat = AC_SRC_ALPHA;
	_bf.SourceConstantAlpha = 200;
	
	GdiAlphaBlend(hDC,
		int(m_tInfo.fX - m_tInfo.fCX * 0.5f + ScrollMgr->Get_ScrollX()),
		int(m_tInfo.fY - m_tInfo.fCY * 0.5f + ScrollMgr->Get_ScrollY()),
		int(m_tInfo.fCX),
		int(m_tInfo.fCY),
		hMemDC,
		m_tFrame.sFrameStart * (m_pEffectInfo->FrameW),
		m_tFrame.sMotion * (m_pEffectInfo->FrameH),
		m_pEffectInfo->FrameW,
		m_pEffectInfo->FrameH,
		_bf);

		//Gdm_pEffectInfo->FrameH,iTransparentBlt(hDC,
	//	int(m_tInfo.fX - m_tInfo.fCX * 0.5f + ScrollMgr->Get_ScrollX()),
	//	int(m_tInfo.fY - m_tInfo.fCY * 0.5f + ScrollMgr->Get_ScrollY()),
	//	int(m_tInfo.fCX),
	//	int(m_tInfo.fCY),
	//	hMemDC,
	//	m_tFrame.sFrameStart * (m_pEffectInfo->FrameW),
	//	m_tFrame.sMotion * (m_pEffectInfo->FrameH),
	//	m_pEffectInfo->FrameW,
	//	m_pEffectInfo->FrameH,
	//	(int)m_pEffectInfo->dwBackColor);

}

void CEffect_Alpha::Release()
{
}

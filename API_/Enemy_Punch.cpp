#include "stdafx.h"
#include "Enemy_Punch.h"


CEnemy_Punch::CEnemy_Punch()
{
	m_tInfo = { 3550, 225, 30, 30 };
	m_ePreState = ANIM_END;
	m_eCurState = ANIM_IDLE;
}

CEnemy_Punch::~CEnemy_Punch()
{
}

void CEnemy_Punch::Initialize()
{
}

int CEnemy_Punch::Update()
{
	if (m_tInfo.fY >= 415)
		m_bDonwing = false;
	else if (m_tInfo.fY <= 245)
		m_bDonwing = true;

	m_tInfo.fY += 2 * (m_bDonwing ? 1.f : -1.f);
	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Punch::Late_Update()
{
	Move_ImageFrame();
	Change_FrameInfo();
}

void CEnemy_Punch::Render(HDC hDC)
{
	if (m_tRect.right + (int)ScrollMgr->Get_ScrollX() < -100 ||
		m_tRect.left + (int)ScrollMgr->Get_ScrollX() > 900)
		return;

	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage1_Punch");

	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	
	GdiTransparentBlt(hDC,
		int(m_tInfo.fX - 40) + (int)ScrollMgr->Get_ScrollX(),
		int(m_tRect.top + 0) + (int)ScrollMgr->Get_ScrollY(),
		50,
		50,
		hMemDC,
		int(m_tFrame.sMotion * 127 + m_tFrame.sFrameStart * 127),
		0,
		127,
		140,
		(int)RGB(3, 3, 3));
	
}

void CEnemy_Punch::Release()
{
}


void CEnemy_Punch::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.sMotion = (short)m_eCurState;
		m_tFrame.dwTime = GetTickCount();
		
		switch (m_eCurState)
		{
		case CEnemy_Punch::ANIM_IDLE:
			m_tFrame.sFrameStart = 0;
			m_tFrame.sFrameEnd = 0;
			m_tFrame.dwSpeed = 500;
			break;
		case CEnemy_Punch::ANIM_TOUCHED:
			m_tFrame.sFrameStart = 0;
			m_tFrame.sFrameEnd = 5;
			m_tFrame.dwSpeed = 70;
			break;
		case ANIM_END:
			break;
		default:
			break;
		}

		m_ePreState = m_eCurState;
	}
}

void CEnemy_Punch::Move_ImageFrame()
{
	if (m_eCurState == ANIM_IDLE)
		return;

	if (m_tFrame.dwTime + m_tFrame.dwSpeed < (DWORD)GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;
			m_eCurState = ANIM_IDLE;
		}
	}

	m_tFrame.dwTime = (DWORD)GetTickCount();
}

void CEnemy_Punch::Get_Damaged()
{
	m_tFrame.sFrameStart = 0;
 	m_eCurState = ANIM_TOUCHED;
}

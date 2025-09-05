#include "stdafx.h"
#include "Obj.h"

CObj::CObj()
{
	m_bDead = false;
	m_bDestroyable = true;
	m_iDamage = 1;
	m_iHp = 1;
	m_fRadian = 0.f;
	m_bLookDir = LOOK_RIGHT;
	ZeroMemory(&m_tInfo, sizeof(INFO));
	ZeroMemory(&m_tRect, sizeof(RECT));
	ZeroMemory(&m_tFrame, sizeof(FRAME));
}

CObj::~CObj()
{
}

void CObj::Get_Damaged(const int& _iDamage)
{
	if (!m_bDestroyable)
		return;

	m_iHp -= _iDamage; 
	if (m_iHp <= 0) 
	{ 
		Release(); 
		m_bDead = true;
	}
}

void CObj::Update_Rect()
{
	m_tRect.left	= long(m_tInfo.fX - m_tInfo.fCX * 0.5f);
	m_tRect.top		= long(m_tInfo.fY - m_tInfo.fCY * 0.5f);
	m_tRect.right	= long(m_tInfo.fX + m_tInfo.fCX * 0.5f);
	m_tRect.bottom	= long(m_tInfo.fY + m_tInfo.fCY * 0.5f);
}

void CObj::Move_ImageFrame()
{
	if (m_tFrame.sFrameEnd == 0) 
		return;

	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;
		}

		m_tFrame.dwTime = GetTickCount();
	}
}

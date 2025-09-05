#include "stdafx.h"
#include "Bullet.h"

CBullet::CBullet()
{
	m_tInfo.fCX = PLAYER_BULLET_SIZE;
	m_tInfo.fCY = PLAYER_BULLET_SIZE;
}

CBullet::~CBullet()
{
}

void CBullet::Initialize()
{
}

int CBullet::Update()
{
	if (m_bDead)
	{
		//Effect
		return OBJ_DEAD;
	}

	m_tInfo.fX += cos(m_fRadian) * PLAYER_BULLET_SPEED;
	m_tInfo.fY += sin(m_fRadian) * PLAYER_BULLET_SPEED;

	if (m_tInfo.fX + ScrollMgr->Get_ScrollX() < -100 ||
		m_tInfo.fX + ScrollMgr->Get_ScrollX() > WINCX + 100 || 
		m_tInfo.fY + ScrollMgr->Get_ScrollY() < -100 || 
		m_tInfo.fY + ScrollMgr->Get_ScrollY() > WINCY + 100)
	{
		return OBJ_DEAD;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CBullet::Late_Update()
{
}

void CBullet::Render(HDC hDC)
{
	Rectangle(hDC, m_tRect.left + (int)ScrollMgr->Get_ScrollX()
				, m_tRect.top, 
				m_tRect.right + (int)ScrollMgr->Get_ScrollX(),
				m_tRect.bottom);
}

void CBullet::Release()
{
}

void CBullet::Move_ImageFrame()
{
}

void CBullet::Change_FrameInfo()
{
}

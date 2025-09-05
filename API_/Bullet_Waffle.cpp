#include "stdafx.h"
#include "Bullet_Waffle.h"

CBullet_Waffle::CBullet_Waffle()
{
	m_tInfo.fCX = 30;
	m_tInfo.fCY = 30;
}

CBullet_Waffle::~CBullet_Waffle()
{
}

void CBullet_Waffle::Initialize()
{
	m_dwLastTime = GetTickCount();
}

int CBullet_Waffle::Update()
{
	m_fRadian = m_eBulletDir * -0.25f * PI;
	if (m_dwLastTime + STAGE3_WAFFLEBULLET_TOTALTIME <= GetTickCount())
	{
		return OBJ_DEAD;
	}
	else if (m_dwLastTime + STAGE3_WAFFLEBULLET_TOTALTIME * 0.5f <= GetTickCount())
	{
		m_tInfo.fX += cos(m_fRadian + PI) * STAGE3_WAFFLEBULLET_SPEED;
		m_tInfo.fY += sin(m_fRadian + PI) * STAGE3_WAFFLEBULLET_SPEED;
	}
	else
	{
		m_tInfo.fX += cos(m_fRadian) * STAGE3_WAFFLEBULLET_SPEED;
		m_tInfo.fY += sin(m_fRadian) * STAGE3_WAFFLEBULLET_SPEED;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CBullet_Waffle::Late_Update()
{
}

void CBullet_Waffle::Render(HDC hDC)
{
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_WaffleBullet");

	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		m_tRect.left - 15,
		m_tRect.top - 15,
		50,
		50,
		hMemDC,
		0, (int)m_eBulletDir * 110,
		110,
		110,
		(int)RGB(3, 3, 3));
}

void CBullet_Waffle::Release()
{
}

void CBullet_Waffle::Move_ImageFrame()
{
}

void CBullet_Waffle::Change_FrameInfo()
{
}

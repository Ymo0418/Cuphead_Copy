#include "stdafx.h"
#include "Bullet_SpreadEx.h"

CBullet_SpreadEx::CBullet_SpreadEx()
{
}

CBullet_SpreadEx::~CBullet_SpreadEx()
{
}

void CBullet_SpreadEx::Initialize()
{
	m_iHp = 3;
	m_iDamage = 15;
	Set_Size(40, 40);
	m_tFrame.dwSpeed = 80;
	m_tFrame.sFrameEnd = 3;
}

int CBullet_SpreadEx::Update()
{
	if (m_bDead)
	{
		return OBJ_DEAD;
	}

	m_tInfo.fX += cos(m_fRadian) * PLAYER_BULLET_SPEED * 0.3f ;
	m_tInfo.fY += sin(m_fRadian) * PLAYER_BULLET_SPEED * 0.3f;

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

void CBullet_SpreadEx::Late_Update()
{
	Move_ImageFrame();
}

void CBullet_SpreadEx::Render(HDC hDC)
{
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Weapon_Spread_ExBullet");
	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);

	
	if(m_fRadian < 0.25f * PI)
		m_eBulletDir = DIR_R;
	else if(m_fRadian < 0.5f * PI)
		m_eBulletDir = DIR_RD;
	else if (m_fRadian < 0.75f * PI)
		m_eBulletDir = DIR_D;
	else if (m_fRadian < 1.f * PI)
		m_eBulletDir = DIR_LD;
	else if (m_fRadian < 1.25f * PI)
		m_eBulletDir = DIR_L;
	else if (m_fRadian < 1.5f * PI)
		m_eBulletDir = DIR_LU;
	else if (m_fRadian < 1.75f * PI)
		m_eBulletDir = DIR_U;
	else
		m_eBulletDir = DIR_RU;


	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 40) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 40),// + (int)ScrollMgr->Get_ScrollY(),
		80,
		80,
		hMemDC,
		m_tFrame.sFrameStart * 150,
		m_eBulletDir * 150,
		150,
		150,
		(int)RGB(3, 3, 3));
}

void CBullet_SpreadEx::Release()
{
	EffectMgr->Add_Effect(new CEffect((L"Eft_Weapon_Spread_ExDead"), { m_tInfo.fX, m_tInfo.fY, 160, 160 }));
}

void CBullet_SpreadEx::Move_ImageFrame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < (DWORD)GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;
		}
		m_tFrame.dwTime = (DWORD)GetTickCount();
	}
}

void CBullet_SpreadEx::Change_FrameInfo()
{
}

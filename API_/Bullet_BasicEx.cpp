#include "stdafx.h"
#include "Bullet_BasicEx.h"

CBullet_BasicEx::CBullet_BasicEx()
{
}

CBullet_BasicEx::~CBullet_BasicEx()
{
}

void CBullet_BasicEx::Initialize()
{
	m_iHp = 3;
	m_iDamage = 8;
	Set_Size(40, 40);
}

int CBullet_BasicEx::Update()
{
	if (m_bDead)
	{
		return OBJ_DEAD;
	}

	m_tInfo.fX += (m_fRadian > 0 ? -.8f : .8f) * PLAYER_BULLET_SPEED;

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

void CBullet_BasicEx::Late_Update()
{
	Move_ImageFrame();
}

void CBullet_BasicEx::Render(HDC hDC)
{
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Weapon_Basic_ExBullet");
	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 60) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 40),// + (int)ScrollMgr->Get_ScrollY(),
		120,
		80,
		hMemDC,
		0,
		(m_fRadian > 0 ? 200 : 0),
		500,
		200,
		(int)RGB(3, 3, 3));
}

void CBullet_BasicEx::Release()
{
	EffectMgr->Add_Effect(new CEffect((L"Eft_Weapon_Basic_ExDead"), { m_tInfo.fX, m_tInfo.fY, 100, 100 }));
}

void CBullet_BasicEx::Move_ImageFrame()
{
}

void CBullet_BasicEx::Change_FrameInfo()
{
}

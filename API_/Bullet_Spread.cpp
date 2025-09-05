#include "stdafx.h"
#include "Bullet_Spread.h"
#include "ObjMgr.h"

CBullet_Spread::CBullet_Spread()
{
}

CBullet_Spread::~CBullet_Spread()
{
	Release();
}

void CBullet_Spread::Initialize()
{
	m_iHp = 1;
	m_iDamage = 4;
	m_tInfo.fCX = 10;
	m_tInfo.fCY = 10;
	m_eBulletDir = DIR_R;
	dwShotTime = GetTickCount();
}

int CBullet_Spread::Update()
{
	if (m_bDead)
	{
		//Effect
		return OBJ_DEAD;
	}

	m_tInfo.fX += cos(m_fRadian) * PLAYER_BULLET_SPEED;
	m_tInfo.fY += sin(m_fRadian) * PLAYER_BULLET_SPEED;

	if (SPREAD_BULLET_DURATION + dwShotTime <= GetTickCount())
	{
		return OBJ_DEAD;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
	return 0;
}

void CBullet_Spread::Late_Update()
{
}

void CBullet_Spread::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Weapon_Spread_Bullet");

	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - m_tInfo.fCX * 2.5f) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - m_tInfo.fCY * 2.5f),
		(int)(m_tInfo.fCX * 5),
		(int)(m_tInfo.fCY * 5),
		hMemDC,
		0,
		(int)m_eBulletDir * 100,
		100,
		100,
		(int)RGB(3, 3, 3));
}

void CBullet_Spread::Release()
{
	EffectMgr->Add_Effect(new CEffect((L"Eft_Weapon_Spread_Dead"), { m_tInfo.fX, m_tInfo.fY, 100, 100 }));
}

void CBullet_Spread::Move_ImageFrame()
{
}

void CBullet_Spread::Change_FrameInfo()
{
}

void CBullet_Spread::Get_Damaged(const int & _iDamage)
{
	static_cast<CPlayer*>(ObjMgr->Get_Player())->Add_Ex(1);
	m_iHp -= _iDamage;
	if (m_iHp <= 0)
	{
		Release();
		m_bDead = true;
	}
}

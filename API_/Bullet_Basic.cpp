#include "stdafx.h"
#include "Bullet_Basic.h"
#include "ObjMgr.h"

CBullet_Basic::CBullet_Basic()
{
}

CBullet_Basic::~CBullet_Basic()
{
	Release();
}

void CBullet_Basic::Initialize()
{
	m_iHp = 1;
	m_iDamage = 4;
	m_tInfo.fCX = 10;
	m_tInfo.fCY = 10;
	m_eBulletDir = DIR_R;
}

int CBullet_Basic::Update()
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
	return 0;
}

void CBullet_Basic::Late_Update()
{
}

void CBullet_Basic::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Weapon_Basic_Bullet");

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

void CBullet_Basic::Release()
{
	EffectMgr->Add_Effect(new CEffect((L"Eft_Weapon_Basic_Dead"), { m_tInfo.fX, m_tInfo.fY, 100, 100 }));
}

void CBullet_Basic::Move_ImageFrame()
{
}

void CBullet_Basic::Change_FrameInfo()
{
}

void CBullet_Basic::Get_Damaged(const int & _iDamage)
{
	static_cast<CPlayer*>(ObjMgr->Get_Player())->Add_Ex(3);
	m_iHp -= _iDamage; 
	if (m_iHp <= 0) 
	{ 
		Release(); 
		m_bDead = true; 
	}
}

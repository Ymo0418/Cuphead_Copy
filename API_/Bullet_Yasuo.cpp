#include "stdafx.h"
#include "Bullet_Yasuo.h"
#include "ObjMgr.h"
#include "Effect_Alpha.h"

CBullet_Yasuo::CBullet_Yasuo()
{
}

CBullet_Yasuo::~CBullet_Yasuo()
{
	Release();
}

void CBullet_Yasuo::Initialize()
{
	m_iHp = 1;
	m_iDamage = 4;
	m_tInfo.fCX = 110;
	m_tInfo.fCY = 10;
	m_eBulletDir = DIR_R;
	dwShotTime = GetTickCount();
}

int CBullet_Yasuo::Update()
{
	if (m_bDead)
	{
		//Effect
		return OBJ_DEAD;
	}

	if (YASUO_BULLET_DURATION + dwShotTime <= GetTickCount())
	{
		return OBJ_DEAD;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
	return 0;
}

void CBullet_Yasuo::Late_Update()
{
}

void CBullet_Yasuo::Render(HDC hDC)
{
	Rectangle(hDC, ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

}

void CBullet_Yasuo::Release()
{
	if (m_bDead)
	{
		int iEx = static_cast<CPlayer*>(ObjMgr->Get_Player())->Get_Ex();
		if ((iEx % 100) >= 60)
		{
			SoundMgr->PlaySound(L"Yasuo3Hit.mp3", SOUND_WEAPON, 1.f);
			static_cast<CPlayer*>(ObjMgr->Get_Player())->Add_Ex(40);
		}
		else
		{
			SoundMgr->PlaySound(L"YasuoHit.mp3", SOUND_WEAPON, 1.f);
			static_cast<CPlayer*>(ObjMgr->Get_Player())->Add_Ex(30);
		}
		CEffect* pEft = new CEffect_Alpha((L"Eft_Weapon_Yasuo_Dead"), { m_tInfo.fX, m_tInfo.fY, 300, 300 });
		EffectMgr->Add_Effect(pEft);
	}
	else
		SoundMgr->PlaySound(L"YasuoMiss.mp3", SOUND_WEAPON, 1.f);
}

void CBullet_Yasuo::Move_ImageFrame()
{
}

void CBullet_Yasuo::Change_FrameInfo()
{
}

void CBullet_Yasuo::Get_Damaged(const int & _iDamage)
{
	m_iHp -= _iDamage;
	m_bDead = true;
}

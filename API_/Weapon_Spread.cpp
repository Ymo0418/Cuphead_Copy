#include "stdafx.h"
#include "Weapon_Spread.h"

void CWeapon_Spread::Initialize()
{
}

void CWeapon_Spread::Shot(const float& _fMove, const bool& _bDir, const bool& _bUp)
{
	if (m_dwLastShotTime + SHOT_COOLDOWN > GetTickCount())
		return;

	SoundMgr->PlaySound(L"Spread_fire.wav", SOUND_EFFECT, 1.f);
	CObj* pBullet = nullptr;
	float fX = m_tPlayerInfo.fX, fY = m_tPlayerInfo.fY;
	float fRad;

	if (_fMove != 0)
	{
		m_eDir = (_fMove > 0 ? (_bUp ? DIR_RU : DIR_R) : (_bUp ? DIR_LU : DIR_L));
	}
	else
	{
		m_eDir = (_bUp ? DIR_U : (_bDir ? DIR_R : DIR_L));
	}

	switch (m_eDir)
	{
	case DIR_L:
		fX -= m_tPlayerInfo.fCX;
		fRad = PI;
		break;
	case DIR_LU:
		fX -= m_tPlayerInfo.fCX * 1.1f;
		fY -= m_tPlayerInfo.fCY * 0.8f;
		fRad = PI * 1.25f;
		break;
	case DIR_U:
		fX += m_tPlayerInfo.fCX * 0.25f * (_bDir ? 1.f : -1.f);
		fY -= m_tPlayerInfo.fCY * 0.8f;
		fRad = PI * 1.5f;
		break;
	case DIR_RU:
		fX += m_tPlayerInfo.fCX * 1.1f;
		fY -= m_tPlayerInfo.fCY * 0.8f;
		fRad = PI * 1.75f;
		break;
	case DIR_R:
		fX += m_tPlayerInfo.fCX;
		fRad = 0.f;
		break;
	default:
		break;
	}

	for (int i = -1; i < 2; ++i)
	{
		pBullet = CAbstractFactory<CBullet_Spread>::Create();
		pBullet->Set_Pos(fX, fY);
		pBullet->Set_Radian(fRad + i * 0.2f * PI);
		Bullet_Dir dir = Bullet_Dir((m_eDir - i < 0) ? 7 : m_eDir - i);
		static_cast<CBullet_Spread*>(pBullet)->Set_Bullet_Dir(dir);
		ObjMgr->Add_Object(OBJ_BULLET_PLAYER, pBullet);
	}
	EffectMgr->Add_Effect(new CEffect(L"Eft_Weapon_Spread_Shot", { fX, fY, 50, 50 }));
	m_dwLastShotTime = GetTickCount();
}

void CWeapon_Spread::Ex(const bool & _fDir)
{
	SoundMgr->PlaySound(L"PlayerEx.wav", SOUND_EFFECT, 1.f);
	CObj* pBullet;
	
	for (int i = 0; i < 8; ++i)
	{
		pBullet = CAbstractFactory<CBullet_SpreadEx>::Create();
		pBullet->Set_Pos(m_tPlayerInfo.fX, m_tPlayerInfo.fY);
		pBullet->Set_Radian(i * 0.25f * PI);
		ObjMgr->Add_Object(OBJ_BULLET_PLAYER, pBullet);
	}
}

#include "stdafx.h"
#include "Weapon_Basic.h"

void CWeapon_Basic::Initialize()
{
}

void CWeapon_Basic::Shot(const float& _fMove, const bool& _bDir, const bool& _bUp)
{
	if (m_dwLastShotTime + SHOT_COOLDOWN > GetTickCount())
		return;

	SoundMgr->PlaySound(L"Basic_fire.mp3", SOUND_WEAPON, .2f);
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

	pBullet = CAbstractFactory<CBullet_Basic>::Create();
	pBullet->Set_Pos(fX, fY);
	pBullet->Set_Radian(fRad);
	static_cast<CBullet_Basic*>(pBullet)->Set_Bullet_Dir(m_eDir);	
	ObjMgr->Add_Object(OBJ_BULLET_PLAYER, pBullet);
	EffectMgr->Add_Effect(new CEffect(L"Eft_Weapon_Basic_Shot", { fX, fY, 50, 50 }));

	m_dwLastShotTime = GetTickCount();
}

void CWeapon_Basic::Ex(const bool& _bDir)
{
	SoundMgr->PlaySound(L"PlayerEx.wav", SOUND_EFFECT, 1.f);
	CObj* pBullet = CAbstractFactory<CBullet_BasicEx>::Create();
	pBullet->Set_Pos(m_tPlayerInfo.fX, m_tPlayerInfo.fY);
	pBullet->Set_Radian((_bDir ? 0.f : PI));
	ObjMgr->Add_Object(OBJ_BULLET_PLAYER, pBullet);
}

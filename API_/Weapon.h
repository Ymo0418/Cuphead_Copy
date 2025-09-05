#pragma once
#include "Define.h"
#include "ObjMgr.h"
#include "SoundMgr.h"
#include "AbstractFactory.h"
#include "Bullet_Basic.h"
#include "Bullet_BasicEx.h"

#define SHOT_COOLDOWN 140

class CWeapon
{
public:
	CWeapon(INFO& _tInfo) : m_tPlayerInfo(_tInfo)
	{
		m_dwLastShotTime = 0;
		ZeroMemory(&m_tPoint, sizeof(FPOINT));
		m_fDegree = 0.f;
	}
	virtual ~CWeapon() {};

public:
	virtual void	Initialize() PURE;
	virtual void	Shot(const float& _fMove, const bool& _bDir, const bool& _bUp ) PURE;
	virtual void	Ex(const bool& _bDir) PURE;

protected:
	const INFO& m_tPlayerInfo;
	Bullet_Dir	m_eDir;
	DWORD		m_dwLastShotTime;
	
	FPOINT		m_tPoint;
	float		m_fDegree;
};


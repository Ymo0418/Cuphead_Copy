#pragma once
#include "Define.h"
#include "Weapon.h"
#include "Effect_Alpha.h"
#include "Bullet_Yasuo.h"
#include "Bullet_YasuoEx.h"

#define WEAPON_YASUO_SHOT_COOLDOWN 1000

class CWeapon_Yasuo : public CWeapon
{
public:
	CWeapon_Yasuo(INFO& _tInfo) : CWeapon(_tInfo) {}
	virtual ~CWeapon_Yasuo() {};

public:
	virtual void	Initialize();
	virtual void	Shot(const float& _fMove, const bool& _bDir, const bool& _bUp);
	virtual void	Ex(const bool& _bDir);

private:
	int m_iNum = 1;
};


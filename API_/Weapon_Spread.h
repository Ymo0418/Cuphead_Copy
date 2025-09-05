#pragma once
#include "Define.h"
#include "Weapon.h"
#include "Bullet_Spread.h"
#include "Bullet_SpreadEx.h"

class CWeapon_Spread : public CWeapon
{
public:
	CWeapon_Spread(INFO& _tInfo) : CWeapon(_tInfo) {}
	virtual ~CWeapon_Spread() {};

public:
	virtual void	Initialize();
	virtual void	Shot(const float& _fMove, const bool& _bDir, const bool& _bUp);
	virtual void	Ex(const bool& _fDir);
};


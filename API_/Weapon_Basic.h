#pragma once
#include "Define.h"
#include "Weapon.h"
#include "Bullet_Basic.h"
#include "Bullet_BasicEx.h"

class CWeapon_Basic : public CWeapon
{
public:
	CWeapon_Basic(INFO& _tInfo) : CWeapon(_tInfo) {}
	virtual ~CWeapon_Basic() {};

public:
	virtual void	Initialize();
	virtual void	Shot(const float& _fMove, const bool& _bDir, const bool& _bUp);
	virtual void	Ex(const bool& _bDir);
};


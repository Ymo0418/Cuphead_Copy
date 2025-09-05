#pragma once
#include "Enemy.h"
#include "EffectMgr.h"

class CEnemy_CannonBall : public CEnemy
{
public:
	CEnemy_CannonBall();
	virtual ~CEnemy_CannonBall();
	virtual int		Update()		override;	//Update_Rect()	
	virtual void	Late_Update()	override;
	virtual void	Render(HDC hDC) override;
	virtual void	Release();
};

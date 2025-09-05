#pragma once
#include "Enemy.h"
#include "ScrollMgr.h"
#include "EffectMgr.h"

class CEnemy_Balloon : public CEnemy
{
public:
	CEnemy_Balloon();
	virtual ~CEnemy_Balloon();

public:
	virtual void	Initialize()	override;
	virtual int		Update()		override;	//Update_Rect()	
	virtual void	Late_Update()	override;	//Move_Frame()
	virtual void	Render(HDC hDC) override;
	virtual void	Release()		override;

private:
	bool m_bGround = false;
};

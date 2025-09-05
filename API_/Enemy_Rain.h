#pragma once
#include "Enemy.h"
#include "EffectMgr.h"

class CEnemy_Rain : public CEnemy
{
public:
	CEnemy_Rain();
	virtual ~CEnemy_Rain();

	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;

	virtual void Get_Damaged() { m_bDead = true; }
};


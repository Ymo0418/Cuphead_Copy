#pragma once
#include "Enemy.h"
#include "EffectMgr.h"

class CEnemy_Boomerang : public CEnemy
{
public:
	CEnemy_Boomerang();
	virtual ~CEnemy_Boomerang();

	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;

private:
	bool m_bUp;
	bool m_bCome;
};


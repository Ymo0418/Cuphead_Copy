#pragma once
#include "Enemy.h"
class CEnemy_Petal : public CEnemy
{
public:
	CEnemy_Petal(const bool& _bFirst);
	virtual ~CEnemy_Petal();

public:
	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;

	virtual void Get_Damaged() { m_bDead = true; }

private:
	bool m_bFirst;
};


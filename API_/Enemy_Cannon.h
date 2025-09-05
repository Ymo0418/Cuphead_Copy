#pragma once
#include "Enemy.h"
#include "ScrollMgr.h"
#include "EffectMgr.h"
#include "ObjMgr.h"
#include "Enemy_CannonBall.h"

#define STAGE2_CANNON_COOLDOWN 10000

class CEnemy_Cannon : public CEnemy
{
	enum AnimState { ANIM_IDLE, ANIM_SHOT, ANIM_END };

public:
	CEnemy_Cannon();
	virtual ~CEnemy_Cannon();

public:
	virtual void	Initialize()	override;
	virtual int		Update()		override;	//Update_Rect()	
	virtual void	Late_Update()	override;	//Move_Frame()
	virtual void	Render(HDC hDC) override;
	virtual void	Release()		override;
	void			Change_AnimState();
	virtual void	Move_ImageFrame() override;

	static bool  m_bUpPos;
private:
	DWORD		m_dwLastShotTime;
	bool		m_bUp;
	AnimState	m_ePreState;
	AnimState	m_eCurState;
};

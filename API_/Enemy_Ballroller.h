#pragma once
#include "Enemy.h"
#include "ScrollMgr.h"
#include "EffectMgr.h"

class CEnemy_Ballroller : public CEnemy
{
	enum AnimState { ANIM_ROLLING, ANIM_BALL, ANIM_END };

public:
	CEnemy_Ballroller();
	virtual ~CEnemy_Ballroller();

public:
	virtual void	Initialize()	override;
	virtual int		Update()		override;	//Update_Rect()	
	virtual void	Late_Update()	override;	//Move_Frame()
	virtual void	Render(HDC hDC) override;
	virtual void	Release()		override;
	virtual void	Change_FrameInfo() override;
	virtual void	Get_Damaged(const int& _iDamage = 1);

private:
	AnimState	m_ePreState;
	AnimState	m_eCurState;
	float		m_fSpeed;
};
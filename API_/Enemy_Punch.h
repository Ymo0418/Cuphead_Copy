#pragma once
#include "Enemy.h"
#include "ScrollMgr.h"

class CEnemy_Punch : public CEnemy
{
public:
	enum AnimState { ANIM_IDLE, ANIM_TOUCHED, ANIM_END };
public:
	CEnemy_Punch();
	virtual ~CEnemy_Punch();

public:
	virtual void	Initialize()	override;
	virtual int		Update()		override;	//Update_Rect()
	virtual void	Late_Update()	override;	//Move_Frame()
	virtual void	Render(HDC hDC) override;
	virtual void	Release()		override;
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo() override;
	virtual void	Get_Damaged();

private:
	bool m_bDonwing;
	AnimState			m_ePreState;
	AnimState			m_eCurState;
};


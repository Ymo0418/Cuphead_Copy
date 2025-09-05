#pragma once
#include "Bullet.h"
#include "EffectMgr.h"

class CBullet_BasicEx : public CBullet
{
public:
	CBullet_BasicEx();
	virtual ~CBullet_BasicEx();

	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();
};


#pragma once
#include "Bullet.h"
#include "EffectMgr.h"
class CBullet_Basic : public CBullet
{
public:
	CBullet_Basic();
	virtual ~CBullet_Basic();

	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();
	virtual void	Get_Damaged(const int& _iDamage = 1);
};


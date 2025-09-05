#pragma once
#include "Bullet.h"
#include "EffectMgr.h"

#define SPREAD_BULLET_DURATION 250

class CBullet_Spread : public CBullet
{
public:
	CBullet_Spread();
	virtual ~CBullet_Spread();

	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();
	virtual void	Get_Damaged(const int& _iDamage = 1);

private:
	DWORD			dwShotTime;
};


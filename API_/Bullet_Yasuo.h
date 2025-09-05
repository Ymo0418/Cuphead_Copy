#pragma once
#include "Bullet.h"
#include "EffectMgr.h"

#define YASUO_BULLET_DURATION 60

class CBullet_Yasuo : public CBullet
{
public:
	CBullet_Yasuo();
	virtual ~CBullet_Yasuo();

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


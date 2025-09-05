#pragma once
#include "Bullet.h"

#define STAGE3_WAFFLEBULLET_TOTALTIME 1500
#define STAGE3_WAFFLEBULLET_SPEED 3

class CBullet_Waffle : public CBullet
{
public:
	CBullet_Waffle();
	virtual ~CBullet_Waffle();

public:
	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();

private:
	DWORD			m_dwLastTime;
};
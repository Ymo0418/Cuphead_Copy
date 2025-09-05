#pragma once
#include "Obj.h"
#include "ScrollMgr.h"

#define PLAYER_BULLET_SIZE  10
#define PLAYER_BULLET_SPEED 20

class CBullet : public CObj
{
public:
	CBullet();
	virtual ~CBullet();

	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();

public:
	void Set_Bullet_Dir(const Bullet_Dir& _eDir) { m_eBulletDir = _eDir; }
protected:
	Bullet_Dir m_eBulletDir;
};


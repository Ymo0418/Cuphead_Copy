#pragma once
#include "Bullet.h"
#include "ObjMgr.h"

#define STAGE3_BARONESSBULLET_SPEED 5

class CBullet_Baroness : public CBullet
{
public:
	CBullet_Baroness();
	virtual ~CBullet_Baroness();

public:
	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Get_Damaged(const int& _iDamage);

private:
	float x, y;
};
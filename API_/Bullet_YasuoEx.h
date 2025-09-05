#pragma once
#include "Bullet.h"
#include "EffectMgr.h"
#include "Effect_Alpha.h"

class CBullet_YasuoEx : public CBullet
{
public:
	CBullet_YasuoEx();
	virtual ~CBullet_YasuoEx();

	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();
};


#pragma once
#include "Enemy.h"

#define STAGE2_VINE_START_X 550
class CEnemy_Vine :	public CEnemy
{
public:
	CEnemy_Vine();
	virtual ~CEnemy_Vine();

public:
	virtual void	Initialize();
	virtual int		Update();		//Update_Rect()
	virtual void	Late_Update();	//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();
};


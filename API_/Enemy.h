#pragma once
#include "Obj.h"
class CEnemy : public CObj
{
public:
	CEnemy();
	virtual ~CEnemy();

public:
	virtual void	Initialize()	;
	virtual int		Update()		;	//Update_Rect()
	virtual void	Late_Update()	;	//Move_Frame()
	virtual void	Render(HDC hDC) ;
	virtual void	Release()		;
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();
};


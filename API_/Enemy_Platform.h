#pragma once
#include "Enemy.h"
#include "ScrollMgr.h"
#include "LineMgr.h"
#include "EffectMgr.h"

#define STAGE1_PLATFORM_LENGTH 130

class CEnemy_Platform : public CEnemy
{
public:
	CEnemy_Platform();
	virtual ~CEnemy_Platform();

public:
	virtual void	Initialize()	override;
	virtual int		Update()		override;	//Update_Rect()	
	virtual void	Late_Update()	override;	//Move_Frame()
	virtual void	Render(HDC hDC) override;
	virtual void	Release()		override;
	virtual void	Move_ImageFrame() override;
	virtual void	Get_Damaged(const int& _iDamage = 1);

private:
	bool	m_bTriggered = false;
	LINE*	m_pLine = nullptr;
};
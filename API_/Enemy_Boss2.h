#pragma once
#include "Enemy.h"
#include "ScrollMgr.h"
#include "BmpMgr.h"
#include "ObjMgr.h"
#include "Enemy_Vine.h"
#include "Enemy_PlatformVine.h"
#include "Enemy_Boomerang.h"
#include "Enemy_Rain.h"
#include "Enemy_Petal.h"

#define STAGE2_BOSS_VINE_COOLDOWN	5000
#define STAGE2_BOSS_RAIN_COOLDOWN	900
#define STAGE2_BOSS_PETAL_COOLDOWN	3000
#define STAGE2_BOSS_EX_COOLDOWN		20000

class CEnemy_Boss2 : public CEnemy
{
	enum AnimState {ANIM_IDLE, ANIM_FIRESTART, ANIM_FIREEND, 
					ANIM_RAINSTART, ANIM_RAIN, ANIM_RAINEND,
					ANIM_NEXT, ANIM_NEXTIDLE, ANIM_DEAD, ANIM_END};

	enum ActState {ACT_IDLE, ACT_FIRE, ACT_RAIN };

public:
	CEnemy_Boss2();
	virtual ~CEnemy_Boss2();

public:
	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;

	virtual	void	Move_ImageFrame()	override;
	void			Change_AnimState();
	virtual void	Change_FrameInfo() override;

private:
	void			Select_Act();
	void			Empowered_Act();

protected:
	AnimState			m_ePreState;
	AnimState			m_eCurState;

	bool				m_bEndTrigger = false;
	bool				m_bDamaged = false;
	bool				m_bEmpowered = false;

	int		m_iActCount;
	DWORD	m_dwVineTime;
	DWORD	m_dwRainTime;
	DWORD	m_dwPetalTime;
	DWORD	m_dwExTime;
};


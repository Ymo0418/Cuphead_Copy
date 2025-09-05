#pragma once
#include "Enemy.h"
#include "EffectMgr.h"
#include "SoundMgr.h"

#define STAGE3_WAFFLE_ROT_RADIUS 100.f
#define STAGE3_WAFFLE_ROT_SPEED  0.01f
#define STAGE3_WAFFLE_SPEED  3.3f
#define STAGE3_WAFFLE_SPLIT_COOLDOWN 10000
#define STAGE3_WAFFLE_SIZEX 80
#define STAGE3_WAFFLE_SIZEY 90

class CEnemy_Waffle : public CEnemy
{
	enum AnimState { ANIM_LEFT, ANIM_RIGHT, ANIM_SPLIT, ANIM_MERGE, ANIM_DEAD, ANIM_END };

public:
	CEnemy_Waffle();
	virtual ~CEnemy_Waffle();

public:
	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;
	virtual void Move_ImageFrame()	override;
	virtual void Change_FrameInfo() override;
			void Change_AnimState();

private:
	FPOINT		m_tCenterPoint;
	bool		m_bIntroDone;
	DWORD		m_dwLastSplitTime;
	bool		m_bSpliting;
	AnimState	m_ePreState;
	AnimState	m_eCurState;
};
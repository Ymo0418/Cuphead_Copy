#pragma once
#include "Enemy.h"
#include "SoundMgr.h"
#include "Bullet_Baroness.h"
#include "Bullet_BaronessHead.h"

#define STAGE3_BARONESS_SHOT_COOLDOWN 6000
#define STAGE3_BARONESS_HEAD_COOLDOWN 4000

class CEnemy_Baroness : public CEnemy
{
	enum AnimState { ANIM_SHOTREADY, ANIM_SHOT, ANIM_COMEUP, ANIM_INTRO, ANIM_IDLE, ANIM_THROW, ANIM_DEAD, ANIM_END };
public:
	CEnemy_Baroness();
	virtual ~CEnemy_Baroness();

	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;
	virtual void Move_ImageFrame()	override;
	virtual void Change_FrameInfo() override;
	void		 Change_AnimState();

	void		 Set_RideOnCake() { m_bRideOnCake = true; }

private:
	bool  m_bActing = false;
	bool  m_bRideOnCake = false;
	DWORD m_dwLastShotTime;
	AnimState m_eCurState = ANIM_END;
	AnimState m_ePreState = ANIM_END;
};

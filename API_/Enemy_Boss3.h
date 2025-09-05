#pragma once
#include "Enemy.h"
#include "EffectMgr.h"
#include "Enemy_Baroness.h"
#include "Enemy_Waffle.h"
#include "SoundMgr.h"
#include "ObjMgr.h"

#define STAGE3_BOSS_HP	1000

class CEnemy_Boss3 : public CEnemy
{
	enum AnimState { ANIM_INTRO, ANIM_IDLE, ANIM_THROW, ANIM_GUN, ANIM_END };
	enum MiniBossType { MINI_WAFFLE, MINI_SPITER, MINI_END };

public:
	CEnemy_Boss3(CObj* _pBaroness);
	virtual ~CEnemy_Boss3();

public:
	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;
	virtual void Move_ImageFrame()	override;
	const bool	 Get_IntroDone() { return (m_tFrame.sMotion != 0); }
	virtual	void Get_Damaged(const int& _iDamage);

protected:
	CObj*		m_pBaroness;
	bool		m_bBaronessTrigger = false;
	bool		m_bWaffleTrigger = false;
	FRAME		m_tHandFrame;
	short		m_sHand2FrameStart;
	AnimState	m_ePreState;
	AnimState	m_eCurState;
	DWORD		m_dwCandyTime;
	DWORD		m_dwBeanTime;
};
#pragma once
#include "Obj.h"
#include "KeyMgr.h"
#include "ScrollMgr.h"
#include "EffectMgr.h"
#include "TileMgr.h"

#define PLAYER_BASE_WORLD_SIZEX 30
#define PLAYER_BASE_WORLD_SIZEY 30
#define PLAYER_BASE_WORLD_SPEED 3

class CPlayer_World : public CObj
{
	enum AnimState {
		ANIM_U, ANIM_RU, ANIM_R, ANIM_RD, ANIM_D,
		ANIM_LU, ANIM_L, ANIM_LD, ANIM_END
	};
public:
	CPlayer_World();
	virtual ~CPlayer_World();

public:
	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;

public:
	void			Get_Key();
	void			Move();
	void			Offset();
	void			Parry() {};
	virtual	void	Get_Damaged() {};

	virtual	void	Move_ImageFrame()	override;
	void			Change_AnimState();
	virtual void	Change_FrameInfo() override;

private:
	IPOINT			m_tMovement;
	AnimState		m_ePreState;
	AnimState		m_eCurState;
	short			m_eCurFrame = 0;
};


#pragma once
#include "Obj.h"
#include "KeyMgr.h"
#include "LineMgr.h"
#include "ScrollMgr.h"
#include "EffectMgr.h"
#include "Weapon.h"

#define PLAYER_WIDTH  40
#define PLAYER_HEIGHT 60
#define PLAYER_HEIGHT_SNEAK 30
#define PLAYER_IMAGE_WIDTH   150
#define PLAYER_IMAGE_HEIGHT  100
#define PLAYER_BASE_DASH_COOLDOWN 100
#define PLAYER_BASE_IMUNE_TIME	  2000

class CWeapon;

class CPlayer : public CObj
{
public:
	enum AnimState		 { ANIM_STAND, ANIM_SHOT, ANIM_UPSHOT, ANIM_EX, ANIM_RUN, ANIM_RUNSHOT, ANIM_RUNUPSHOT, 
						   ANIM_DASH, ANIM_JUMP, ANIM_PARRY, ANIM_SNEAKSTART, ANIM_SNEAKIDLE, ANIM_SNEAKSHOT, ANIM_DAMAGE, ANIM_DEAD, ANIM_END };
	enum VerticalState   { VERT_STAND, VERT_JUMP, VERT_FALL, VERT_END };
	enum HorizontalState { HORI_STAND, HORI_RUN, HORI_DASH, HORI_END };

public:
	CPlayer();
	virtual ~CPlayer();

public:
	virtual void Initialize()		override;
	virtual int	 Update()			override;
	virtual void Late_Update()		override;
	virtual void Render(HDC hDC)	override;
	virtual void Release()			override;

public:
	bool			Get_IsParrying() { return m_bParrying; }

	void			Get_Key();
	void			Move();
	void			Offset();
	void			Parry();
	virtual	void	Get_Damaged(const int& _iDamage = 1);
	void			Add_Ex(const int& _iAmount = 5) { m_iEx = min(m_iEx + _iAmount, 500); }
	const int&		Get_Ex() { return m_iEx; }
	
	virtual	void	Move_ImageFrame()	override;
	void			Change_AnimState();
	virtual void	Change_FrameInfo() override;
	GHOST			Get_GhostInfo();

private:
	int					m_iEx = 0;
	bool				m_bCanParry	= true;
	bool				m_bParrying = false;
	bool				m_bCanDash = true;
	bool				m_bDashing = false;
	DWORD				m_dwLastDashTime;
	bool				m_bDamaging = false;
	DWORD				m_dwDamagedTime;

	bool				m_bExDoing = false;

	bool				m_bShoot;
	bool				m_bSneak	= false;
	bool				m_bLookUp	= false;


	float				m_fPower;
	float				m_fTime;

	FPOINT				m_tMovement;

	VerticalState		m_eVertState = VERT_FALL;
	HorizontalState		m_eHoriState = HORI_STAND;
	float				m_fJumpPower = 0.f;		// 점프시 최초 이동량
	float				m_fCurJumpTime = 0.f;		// 현재 점프 진행도
	float				m_fJumpTopTime = 0.f;		// 점프시 최고점도달 시간 = 힘 * sin0 / g
	float				m_fJumpTotalTick = 0.f;	// 제자리 점프시 걸리는 프레임
	float				m_fJumpCurveLean = 0.f;	// 제자리 점프 포물선의 기울기

	AnimState			m_ePreState;
	AnimState			m_eCurState;

	list<CWeapon*>		m_Weapons;
public: 
	void Set_Weapon(CWeapon* _pFstWeapon, CWeapon* _pSecWeapon = nullptr);
};


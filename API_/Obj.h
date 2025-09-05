#pragma once
#include "Define.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"

class CObj
{
public:
	CObj();
	virtual ~CObj();

public:
	virtual void	Initialize()	PURE;
	virtual int		Update()		PURE;	//Update_Rect()
	virtual void	Late_Update()	PURE;	//Move_Frame()
	virtual void	Render(HDC hDC) PURE;
	virtual void	Release()		PURE;

public:
	void			Set_Pos(const float& _fX, const float& _fY) { m_tInfo.fX = _fX; m_tInfo.fY = _fY; };
	void			Add_Pos(const float& _fX, const float& _fY) { m_tInfo.fX +=_fX;	m_tInfo.fY +=_fY; };
	void			Set_Size(const float& _fX, const float& _fY) { m_tInfo.fCX = _fX; m_tInfo.fCY = _fY; };

	bool&			Get_IsDead()								{ return m_bDead; }
	void			Set_IsDead(const bool& _bDead = true)		{ m_bDead = _bDead; }
	void			Set_Destroyable(const bool& _bCanDestoy)	{ m_bDestroyable = _bCanDestoy; }

	void			Set_Radian(const float& _fRad)				{ m_fRadian = _fRad; }

	virtual void	Get_Damaged(const int& _iDamage = 1);
	int				Get_Damage() { return m_iDamage; }
	
	const int&		Get_Health() { return m_iHp; }
	void			Set_Health(const int& _iHp) { m_iHp = _iHp; }

	RECT&			Get_Rect()									{ return m_tRect; }
	INFO&			Get_Info()									{ return m_tInfo; }


protected:
	void			Update_Rect();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo() PURE;

protected:
	bool			m_bDead;
	bool			m_bDestroyable;
	bool			m_bLookDir;
	int				m_iDamage;
	int				m_iHp;
	float			m_fRadian;

	INFO			m_tInfo;
	RECT			m_tRect;
	FRAME			m_tFrame;
};


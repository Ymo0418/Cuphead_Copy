#pragma once
#include "Define.h"

#define ScrollMgr CScrollMgr::Get_Instance()

class CScrollMgr 
{
private:
	CScrollMgr();
	~CScrollMgr();

public:
	static CScrollMgr*	Get_Instance() { if (!m_pInstance) { m_pInstance = new CScrollMgr; } return m_pInstance; }
	static void			Destroy_Instance() { if (m_pInstance) { delete m_pInstance; m_pInstance = nullptr; } }

public:
	void		Set_ScrollX(const float& _fX)	{ m_fScrollX = _fX; }
	void		Set_ScrollY(const float& _fY)	{ m_fScrollY = _fY; }
	const float Get_ScrollX()					{ return m_fScrollX; }
	const float Get_ScrollY()					{ return m_fScrollY; }
	void		Add_ScrollX(const float& _fX)	{ m_fScrollX += _fX; }
	void		Add_ScrollY(const float& _fY)	{ m_fScrollY += _fY; }

	void		Set_ScrollLock(const float& _fX, const float& _fY) { m_fLockX = _fX; m_fLockY = _fY; }
	void		Scroll_Lock();

private:
	static CScrollMgr*	m_pInstance;

	float			  	m_fScrollX;
	float			  	m_fScrollY;
	float				m_fLockX;
	float				m_fLockY;
};
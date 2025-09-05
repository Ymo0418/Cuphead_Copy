#pragma once
#include "Define.h"

#define	MouseMgr CMouseMgr::Get_Instance()
#define MOUSE_RECT_SIZE 1

class CMouseMgr
{
private:
	CMouseMgr();
	virtual ~CMouseMgr();

public:
	static CMouseMgr*	Get_Instance() { if (!m_pInstance) { m_pInstance = new CMouseMgr; } return m_pInstance; }
	static void			Destroy_Instance() { if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void			Update();
	const RECT&		Get_MouseRect()			{ return m_tMouseRect; }
	const POINT&	Get_MouseMovement()		{ return m_tMouseMovement; }
	const POINT&	Get_MousePoint() { return m_tCurPoint; }

private:
	POINT				m_tPrePoint;
	POINT				m_tCurPoint;

	RECT				m_tMouseRect;
	POINT				m_tMouseMovement;
	static CMouseMgr*	m_pInstance;
};


#pragma once
#include "Line.h"
#include "ScrollMgr.h"

#define LineMgr CLineMgr::Get_Instance()

class CLineMgr 
{
private:
	CLineMgr();
	~CLineMgr();

public:
	static CLineMgr*	Get_Instance()		{ if (!m_pInstance) { m_pInstance = new CLineMgr; } return m_pInstance; }
	static void			Destroy_Instance()	{ if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void	Initialize();
	void	Update();
	void	Late_Update();
	void	Render(HDC hDC);
	void	Release();

public:
	void	Add_Line(LINE* pLine);
	void	Clear_Line() { m_LineList.clear(); }

public:
	bool	Exist_Under_Line(const INFO& _tInfo);
	bool	Collision_Line_Vertical(INFO& _tInfo, const float& _fMoveY);
	bool	Collision_Line_Dash(INFO& _tInfo);
	bool    Collision_Line_Wall(INFO& _tInfo, const float& _fMoveX);

private:
	list<LINE*>			m_LineList;
	list<LINE*>			m_WallList;
	static CLineMgr*	m_pInstance;
};
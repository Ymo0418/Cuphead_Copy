#pragma once
#include "Player.h"
#include "CollisionMgr.h"

#define ObjMgr CObjMgr::Get_Instance()

class CObjMgr
{
private:
	CObjMgr();
	~CObjMgr();

public:
	static CObjMgr* Get_Instance()		{ if (!m_pInstance) { m_pInstance = new CObjMgr; } return m_pInstance; }
	static void		Destroy_Instance()	{ if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void	Update();
	void	Late_Update();
	void	Render(HDC hDC);
	void	Render_Else(HDC hDC);
	void	Render_OverGhost(HDC hDC);
	void	Release();

public:
	CObj*	Get_Player() { if (m_ObjList[OBJ_PLAYER].front()) { return m_ObjList[OBJ_PLAYER].front(); } else return nullptr; }

	void	Add_Object(const Obj_Id& _eId, CObj* _pObj);
	void	Delete_Object(const Obj_Id& _eId);

private:
	list<CObj*>		m_ObjList[OBJ_END];
	static CObjMgr* m_pInstance;
};


#include "stdafx.h"
#include "ObjMgr.h"
#include "SceneMgr.h"

CObjMgr* CObjMgr::m_pInstance = nullptr;

CObjMgr::CObjMgr()
{
}

CObjMgr::~CObjMgr()
{
	Release();
}

void CObjMgr::Update()
{
	for (int i = 0; i < OBJ_END; ++i) 
	{
		for (auto iter = m_ObjList[i].begin(); iter != m_ObjList[i].end();) 
		{
			int iResult = (*iter)->Update();

			if (iResult == OBJ_DEAD) 
			{
				Safe_Delete((*iter));
				iter = m_ObjList[i].erase(iter);
			}
			else 
			{ 
				++iter;
			}
		}
	}
}

void CObjMgr::Late_Update()
{
	for (int i = 0; i < OBJ_END; ++i) 
	{
		for (auto pObj : m_ObjList[i]) 
		{
			pObj->Late_Update();

			if (m_ObjList[i].empty())
				break;
		}
	}

	if (!m_ObjList[OBJ_PLAYER].empty())
	{
		CCollisionMgr::Collision_Rect(m_ObjList[OBJ_PLAYER], m_ObjList[OBJ_ENEMY_CANTHIT]);
		CCollisionMgr::Collision_Rect(m_ObjList[OBJ_PLAYER], m_ObjList[OBJ_ENEMY]);
		CCollisionMgr::Collision_Parry(m_ObjList[OBJ_PLAYER], m_ObjList[OBJ_ENEMY_PARRY]);
	}
	CCollisionMgr::Collision_Rect(m_ObjList[OBJ_BULLET_PLAYER], m_ObjList[OBJ_ENEMY]);
}

void CObjMgr::Render(HDC hDC)
{
	for (int i = 0; i < OBJ_END; ++i) 
	{
		for (auto pObj : m_ObjList[i])
		{
			pObj->Render(hDC);
		}
	}
}

void CObjMgr::Render_Else(HDC hDC)
{
	for (int i = 0; i < OBJ_END; ++i)
	{
		if (i == OBJ_PLAYER)
			continue;

		for (auto pObj : m_ObjList[i])
		{
			pObj->Render(hDC);
		}
	}
}

void CObjMgr::Render_OverGhost(HDC hDC)
{
	for (auto pObj : m_ObjList[OBJ_PLAYER])
	{
		pObj->Render(hDC);
	}
}

void CObjMgr::Release()
{
	for (int i = 0; i < OBJ_END; ++i) 
	{
		for_each(m_ObjList[i].begin(), m_ObjList[i].end(), Safe_Delete<CObj*>);
		m_ObjList[i].clear();
	}
}

void CObjMgr::Add_Object(const Obj_Id& _eId, CObj* _pObj)
{
	if (_eId <= OBJ_START || _eId >= OBJ_END || _pObj == nullptr)
	{ 
		return; 
	}

	m_ObjList[_eId].push_back(_pObj);
}

void CObjMgr::Delete_Object(const Obj_Id& _eId)
{
	if (_eId <= OBJ_START || _eId >= OBJ_END) { return; }

	for_each(m_ObjList[_eId].begin(), m_ObjList[_eId].end(), Safe_Delete<CObj*>);
	m_ObjList[_eId].clear();
}

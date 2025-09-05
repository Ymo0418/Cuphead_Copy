#pragma once
#include "Define.h"
#include "Scene.h"
#include "Scene_Logo.h"
#include "Scene_Stage1.h"
#include "Scene_World.h"
#include "Scene_Stage2.h"
#include "Scene_Stage3.h"
#include "Scene_Tuto.h"
#include "Scene_Shop.h"
#include "Scene_End.h"

#define SceneMgr CSceneMgr::Get_Instance()

class CSceneMgr
{
private:
	CSceneMgr();
	~CSceneMgr();

public:
	static CSceneMgr*	Get_Instance()		{ if (!m_pInstance) { m_pInstance = new CSceneMgr; } return m_pInstance; }
	static void			Destroy_Instance()	{ if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void				Update();
	void				Late_Update();
	void				Render(HDC hDC);
	void				Release();

public:
	void				Scene_Change(Scene_Id _eId);

private:
	static CSceneMgr*	m_pInstance;
	CScene*				m_pScene;
	Scene_Id			m_ePreScene;
	Scene_Id			m_eCurScene;
};


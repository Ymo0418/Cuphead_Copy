#include "stdafx.h"
#include "SceneMgr.h"

CSceneMgr* CSceneMgr::m_pInstance = nullptr;

CSceneMgr::CSceneMgr()
{
	m_pScene = nullptr;
	m_ePreScene = SCENE_END;
	m_eCurScene = SCENE_LOGO;
}

CSceneMgr::~CSceneMgr()
{
	Release();
}

void CSceneMgr::Update()
{
	m_pScene->Update();
}

void CSceneMgr::Late_Update()
{
	m_pScene->Late_Update();
}

void CSceneMgr::Render(HDC hDC)
{
	m_pScene->Render(hDC);
}

void CSceneMgr::Release()
{
	Safe_Delete<CScene*>(m_pScene);
}

void CSceneMgr::Scene_Change(Scene_Id _eId)
{
	m_eCurScene = _eId;

	if (m_ePreScene != m_eCurScene)
	{
		Safe_Delete(m_pScene);
		
		switch (m_eCurScene)
		{
		case SCENE_LOGO:
			m_pScene = new CScene_Logo;
			break;
		case SCENE_TUTO:
			m_pScene = new CScene_Tuto;
			break;
		case SCENE_WORLD:
			m_pScene = new CScene_World;
			break;
		case SCENE_STAGE1:
			m_pScene = new CScene_Stage1;
			break;
		case SCENE_STAGE2:
			m_pScene = new CScene_Stage2;
			break;
		case SCENE_STAGE3:
			m_pScene = new CScene_Stage3;
			break;
		case SCENE_SHOP:
			m_pScene = new CScene_Shop;
			break;
		case SCENE_ENDING:
			m_pScene = new CScene_End;
			break;
		}
		m_pScene->Initialize();

		m_ePreScene = m_eCurScene;
	}
}

